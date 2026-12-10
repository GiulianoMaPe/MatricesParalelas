#include <cublas_v2.h>
#include <cuda_runtime.h>

#include <algorithm>
#include <array>
#include <charconv>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace {
constexpr std::uint32_t multiplier = 1664525u;
constexpr std::uint32_t increment = 1013904223u;
constexpr int tile_rows = 256;
constexpr std::size_t projection_count = 2;
using Projections = std::array<double, projection_count>;
using Clock = std::chrono::steady_clock;

void check(cudaError_t status, const char* operation) {
    if (status != cudaSuccess) {
        throw std::runtime_error(std::string(operation) + ": " + cudaGetErrorString(status));
    }
}

void check(cublasStatus_t status, const char* operation) {
    if (status != CUBLAS_STATUS_SUCCESS) {
        throw std::runtime_error(std::string(operation) + ": " + cublasGetStatusString(status));
    }
}

struct Gpu {
    cublasHandle_t blas = nullptr;
    cudaEvent_t start = nullptr;
    cudaEvent_t end = nullptr;

    ~Gpu() {
        if (end) cudaEventDestroy(end);
        if (start) cudaEventDestroy(start);
        if (blas) cublasDestroy(blas);
    }
};

auto device_buffer(std::size_t count) {
    void* ptr = nullptr;
    check(cudaMalloc(&ptr, count * sizeof(double)), "cudaMalloc");
    return std::unique_ptr<double, decltype(&cudaFree)>(static_cast<double*>(ptr), cudaFree);
}

template <typename Integer>
Integer parse(std::string_view text, const char* name) {
    Integer value{};
    const auto result = std::from_chars(text.data(), text.data() + text.size(), value);
    if (result.ec != std::errc{} || result.ptr != text.data() + text.size()) {
        throw std::runtime_error(std::string("Valor invalido para ") + name);
    }
    return value;
}

// Aplica el mismo generador del proyecto, saltando al comienzo de B o del bloque de A.
std::uint32_t advance(std::uint32_t state, std::size_t steps) {
    auto factor = multiplier;
    auto offset = increment;
    while (steps != 0) {
        if (steps & 1u) state = factor * state + offset;
        offset = (factor + 1u) * offset;
        factor *= factor;
        steps >>= 1;
    }
    return state;
}

double next_value(std::uint32_t& state) {
    state = multiplier * state + increment;
    return (static_cast<int>(state % 2001u) - 1000) / 1000.0;
}

// Proyecta con dos vectores de signos para comprobar cada fila en O(n^2).
std::vector<Projections> make_signs(int n) {
    std::vector<Projections> signs(n);
    std::uint32_t state = 0x89ABCDEFu;
    for (auto& column : signs) {
        for (double& sign : column) {
            state ^= state << 13;
            state ^= state >> 17;
            state ^= state << 5;
            sign = (state & 1u) ? 1.0 : -1.0;
        }
    }
    return signs;
}

Projections project(const double* row, const std::vector<Projections>& weights) {
    Projections sums{};
    for (std::size_t k = 0; k < weights.size(); ++k) {
        for (std::size_t p = 0; p < sums.size(); ++p) {
            sums[p] += row[k] * weights[k][p];
        }
    }
    return sums;
}

void multiply(int n, std::uint32_t seed, int first_row, int rows,
              const std::filesystem::path& output_path, bool wait_for_start) {
    const auto started = Clock::now();
    const auto width = static_cast<std::size_t>(n);
    const auto matrix_count = width * width;
    const auto matrix_bytes = matrix_count * sizeof(double);
    const int block_rows = std::min(rows, tile_rows);
    const auto block_count = static_cast<std::size_t>(block_rows) * width;

    int device;
    cudaDeviceProp properties{};
    check(cudaGetDevice(&device), "cudaGetDevice");
    check(cudaGetDeviceProperties(&properties, device), "cudaGetDeviceProperties");
    Gpu gpu;
    check(cublasCreate(&gpu.blas), "cublasCreate");
    check(cudaEventCreate(&gpu.start), "cudaEventCreate(start)");
    check(cudaEventCreate(&gpu.end), "cudaEventCreate(end)");
    auto gpu_b = device_buffer(matrix_count);
    auto gpu_a = device_buffer(block_count);
    auto gpu_c = device_buffer(block_count);

    const auto signs = make_signs(n);
    std::vector<Projections> projected_b(n);
    {
        std::vector<double> b(matrix_count);
        auto state = advance(seed, matrix_count);
        for (int row = 0; row < n; ++row) {
            auto* values = b.data() + static_cast<std::size_t>(row) * width;
            std::generate_n(values, width, [&state] { return next_value(state); });
            projected_b[row] = project(values, signs);
        }
        check(cudaMemcpy(gpu_b.get(), b.data(), matrix_bytes, cudaMemcpyHostToDevice),
              "Transferencia de B");
    }

    auto partial_path = output_path;
    partial_path += ".partial";
    std::ofstream output(partial_path, std::ios::binary | std::ios::trunc);
    output.exceptions(std::ios::failbit | std::ios::badbit);
    std::vector<double> a(block_count), c(block_count);
    auto state = advance(seed, static_cast<std::size_t>(first_row) * width);
    const double alpha = 1.0;
    const double beta = 0.0;
    double gpu_seconds = 0.0;
    double max_error = 0.0;

    const auto before_gate = Clock::now();
    if (wait_for_start) {
        std::cout << "LISTO" << std::endl;
        std::string signal;
        if (!std::getline(std::cin, signal) || signal != "INICIAR") {
            throw std::runtime_error("El coordinador no inicio el calculo");
        }
    }
    const auto after_gate = Clock::now();

    for (int offset = 0; offset < rows;) {
        const int batch = std::min(block_rows, rows - offset);
        const auto count = static_cast<std::size_t>(batch) * width;
        const auto bytes = count * sizeof(double);
        std::generate_n(a.data(), count, [&state] { return next_value(state); });
        check(cudaMemcpy(gpu_a.get(), a.data(), bytes, cudaMemcpyHostToDevice),
              "Transferencia de A");
        check(cudaEventRecord(gpu.start), "cudaEventRecord(start)");
        // cuBLAS interpreta los buffers por columnas y calcula C^T = B^T * A^T.
        check(cublasDgemm(gpu.blas, CUBLAS_OP_N, CUBLAS_OP_N, n, batch, n,
                          &alpha, gpu_b.get(), n, gpu_a.get(), n, &beta, gpu_c.get(), n),
              "cublasDgemm");
        check(cudaEventRecord(gpu.end), "cudaEventRecord(end)");
        check(cudaEventSynchronize(gpu.end), "cudaEventSynchronize(end)");
        float milliseconds;
        check(cudaEventElapsedTime(&milliseconds, gpu.start, gpu.end), "cudaEventElapsedTime");
        gpu_seconds += milliseconds / 1000.0;
        check(cudaMemcpy(c.data(), gpu_c.get(), bytes, cudaMemcpyDeviceToHost),
              "Transferencia de C");

        for (int row = 0; row < batch; ++row) {
            const auto index = static_cast<std::size_t>(row) * width;
            const auto expected = project(a.data() + index, projected_b);
            const auto actual = project(c.data() + index, signs);
            for (std::size_t p = 0; p < expected.size(); ++p) {
                const auto error = std::abs(actual[p] - expected[p]);
                if (!(error <= 1e-7 * std::max(1.0, std::abs(expected[p])))) {
                    throw std::runtime_error("Validacion fallida en fila " +
                                             std::to_string(first_row + offset + row));
                }
                max_error = std::max(max_error, error);
            }
        }
        output.write(reinterpret_cast<const char*>(c.data()), static_cast<std::streamsize>(bytes));
        offset += batch;
    }
    output.close();
    std::filesystem::rename(partial_path, output_path);
    const auto wall_seconds =
        std::chrono::duration<double>(Clock::now() - started - (after_gate - before_gate)).count();
    std::cout << "gpu=\"" << properties.name << "\" n=" << n << " seed=" << seed
              << " first_row=" << first_row << " rows=" << rows << " gpu_s=" << gpu_seconds
              << " wall_s=" << wall_seconds << " max_projection_error=" << max_error << '\n';
}
}  // namespace

int main(int argc, char** argv) {
    try {
        if (argc != 6 && (argc != 7 || std::string_view(argv[6]) != "--esperar")) {
            throw std::runtime_error(
                "Uso: multiplicar_cuda N SEMILLA PRIMERA_FILA NUM_FILAS SALIDA.f64 [--esperar]");
        }
        const auto n = parse<int>(argv[1], "N");
        const auto seed = parse<std::uint32_t>(argv[2], "semilla");
        const auto first = parse<int>(argv[3], "primera fila");
        const auto rows = parse<int>(argv[4], "numero de filas");
        const auto max_elements = static_cast<std::size_t>(
            std::numeric_limits<std::ptrdiff_t>::max()) / sizeof(double);
        if (n < 1 || first < 0 || first >= n || rows < 1 || rows > n - first ||
            static_cast<std::size_t>(n) > max_elements / static_cast<std::size_t>(n)) {
            throw std::runtime_error("Dimension o rango de filas invalido");
        }
        multiply(n, seed, first, rows, argv[5], argc == 7);
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
