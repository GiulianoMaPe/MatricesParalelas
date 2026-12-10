#!/usr/bin/env python3
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
import math
from pathlib import Path
from queue import Queue
import shlex
import struct
import subprocess
import sys
import tempfile
import time


CLUSTER = Path(__file__).resolve().parent
CUDA_ENV = 'source "$HOME/.config/matrices-cuda/entorno.sh"'
SSH_OPTIONS = [
    "-o", "BatchMode=yes", "-o", "StrictHostKeyChecking=yes",
    "-o", "ConnectTimeout=15", "-o", "ServerAliveInterval=15", "-o", "ServerAliveCountMax=3",
]


def compile_command(source, binary):
    return (
        f'{CUDA_ENV} && g++ -O3 -std=c++17 -Wall -Wextra -Wpedantic '
        f'-I"$CUDA_HOME/include" {shlex.quote(str(source))} '
        f'-L"$CUDA_HOME/lib64" -Wl,-rpath,"$CUDA_HOME/lib64" -lcublas -lcudart '
        f'-o {shlex.quote(str(binary))}'
    )


def worker_command(binary, n, seed, first, rows, output):
    command = shlex.join(map(str, (binary, n, seed, first, rows, output, "--esperar")))
    return f"{CUDA_ENV} && exec {command}"


def record_worker(name, process, log_path, events):
    try:
        with log_path.open("w", encoding="utf-8") as log:
            for line in process.stdout:
                log.write(line)
                log.flush()
                if line.rstrip() == "LISTO":
                    events.put((name, "ready", None))
        events.put((name, "exit", process.wait()))
    except Exception as error:
        events.put((name, "error", error))


def run_workers(commands, folder):
    events = Queue()
    processes = {}
    with ThreadPoolExecutor(max_workers=len(commands)) as readers:
        try:
            started = time.perf_counter()
            for name, command in commands.items():
                process = subprocess.Popen(
                    command, stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                    stderr=subprocess.STDOUT, text=True, encoding="utf-8", errors="replace",
                )
                processes[name] = process
                readers.submit(record_worker, name, process, folder / f"{name}.log", events)

            for _ in commands:
                name, event, status = events.get()
                if event != "ready":
                    raise RuntimeError(f"{name} no llegó a la barrera ({status}). Revisa {name}.log.")

            released = time.perf_counter()
            for process in processes.values():
                process.stdin.write("INICIAR\n")
                process.stdin.close()
            for _ in commands:
                name, event, status = events.get()
                if event != "exit" or status != 0:
                    raise RuntimeError(f"{name} falló ({status}). Revisa {name}.log.")
            finished = time.perf_counter()
        finally:
            for process in processes.values():
                if process.poll() is None:
                    process.terminate()
            for process in processes.values():
                process.wait()
                process.stdin.close()
                process.stdout.close()
    return finished - started, finished - released


def receive_block(ssh, source, destination, length):
    for attempt in range(3):
        offset = destination.stat().st_size if destination.exists() else 0
        with destination.open("ab") as target:
            command = f"tail -c +{offset + 1} -- {shlex.quote(source)}"
            status = subprocess.run([*ssh, command], stdout=target).returncode
        if status == 0 and destination.stat().st_size == length:
            return
        if destination.stat().st_size > length:
            break
        if attempt < 2:
            time.sleep(2)
    raise RuntimeError(f"La copia remota quedó incompleta en {destination}")


def join_blocks(blocks, target):
    digest = hashlib.sha256()
    block_hashes = {}
    with target.open("wb") as output:
        for name, path, expected_size in blocks:
            if path.stat().st_size != expected_size:
                raise RuntimeError(f"Tamaño inesperado en {path}")
            block_digest = hashlib.sha256()
            with path.open("rb") as source:
                while data := source.read(8 * 1024 * 1024):
                    block_digest.update(data)
                    digest.update(data)
                    output.write(data)
            block_hashes[name] = block_digest.hexdigest()
    return digest.hexdigest(), block_hashes


def check_cpu_samples(path, n, seed, split):
    multiplier, increment, modulus = 1664525, 1013904223, 1 << 32

    def coefficients(steps):
        power = pow(multiplier, steps, modulus * (multiplier - 1))
        return power % modulus, increment * ((power - 1) // (multiplier - 1)) % modulus

    def values(first, stride):
        factor, shift = coefficients(first + 1)
        state = (seed * factor + shift) % modulus
        factor, shift = coefficients(stride)
        for _ in range(n):
            yield (state % 2001 - 1000) / 1000.0
            state = (state * factor + shift) % modulus

    columns = {col: list(values(n * n + col, n)) for col in sorted({0, n // 2, n - 1})}
    rows = sorted({0, split - 1, split, n - 1})
    max_error = 0.0
    with path.open("rb") as result:
        for row in rows:
            a = list(values(row * n, 1))
            for col, b in columns.items():
                expected = math.fsum(x * y for x, y in zip(a, b))
                result.seek((row * n + col) * 8)
                actual, = struct.unpack("<d", result.read(8))
                if not math.isclose(expected, actual, rel_tol=1e-11, abs_tol=1e-11):
                    raise RuntimeError(f"La referencia CPU no coincide en la fila {row}, columna {col}")
                max_error = max(max_error, abs(expected - actual))
    return {"muestras": len(rows) * len(columns), "error_absoluto_maximo": max_error}


def read_metrics(path):
    line = next(line for line in path.read_text(encoding="utf-8").splitlines() if line.startswith("gpu="))
    values = dict(field.split("=", 1) for field in shlex.split(line))
    for field in ("n", "seed", "first_row", "rows"):
        values[field] = int(values[field])
    for field in ("gpu_s", "wall_s", "max_projection_error"):
        values[field] = float(values[field])
    return values


def run(args):
    n, seed = args.dimension, args.semilla
    first_rows = n // 2
    second_rows = n - first_rows
    args.salida.mkdir(parents=True, exist_ok=True)
    folder = Path(tempfile.mkdtemp(prefix=f"n{n}-", dir=args.salida)).resolve()
    remote = f"matrices-cuda/cluster-runs/{folder.name}"
    ssh = ["ssh", "-T", "-p", str(args.puerto), *SSH_OPTIONS, "--", args.equipo]
    source = CLUSTER / "multiplicar_cuda.cpp"
    local_binary = CLUSTER / "build" / "multiplicar_cuda"
    local_binary.parent.mkdir(parents=True, exist_ok=True)
    local_block = folder / "bloque_sistema.f64"
    remote_block = f"{remote}/bloque_giuli.f64"
    received_block = folder / "bloque_giuli.f64"
    print(f"Salida: {folder}", flush=True)

    with tempfile.TemporaryDirectory(dir=local_binary.parent) as temporary:
        binary = Path(temporary) / local_binary.name
        subprocess.run(["bash", "-c", compile_command(source, binary)], check=True)
        binary.replace(local_binary)
    subprocess.run([*ssh, f"mkdir -p {shlex.quote(remote)}"], check=True)
    subprocess.run(
        ["scp", "-P", str(args.puerto), *SSH_OPTIONS, "--", str(source), f"{args.equipo}:{remote}/"],
        check=True,
    )
    remote_binary = f"{remote}/multiplicar_cuda"
    subprocess.run([*ssh, compile_command(f"{remote}/{source.name}", remote_binary)], check=True)

    processes_s, parallel_s = run_workers({
        "giuli": [*ssh, worker_command(remote_binary, n, seed, first_rows, second_rows, remote_block)],
        "sistema": ["bash", "-c", worker_command(local_binary, n, seed, 0, first_rows, local_block)],
    }, folder)
    print("Los dos equipos terminaron. Copiando y validando la matriz.", flush=True)

    started_copy = time.perf_counter()
    remote_hash = subprocess.check_output(
        [*ssh, f"sha256sum -- {shlex.quote(remote_block)}"], text=True,
    ).split()[0]
    receive_block(ssh, remote_block, received_block, second_rows * n * 8)
    copy_s = time.perf_counter() - started_copy

    target = folder / f"C_{n}x{n}_distribuida.f64"
    partial = target.with_suffix(".f64.partial")
    digest, block_hashes = join_blocks([
        ("sistema", local_block, first_rows * n * 8),
        ("giuli", received_block, second_rows * n * 8),
    ], partial)
    if block_hashes["giuli"] != remote_hash:
        raise RuntimeError("El SHA-256 del bloque recibido de Giuli no coincide")
    verification = check_cpu_samples(partial, n, seed, first_rows)
    partial.replace(target)

    report = {
        "dimension": n, "semilla": seed, "archivo": target.name, "bytes": target.stat().st_size,
        "sha256": digest, "sha256_bloques": block_hashes,
        "procesos_s": processes_s, "desde_barrera_s": parallel_s, "copia_s": copy_s,
        "equipos": {name: read_metrics(folder / f"{name}.log") for name in ("sistema", "giuli")},
        "referencia_cpu": verification,
    }
    summary = json.dumps(report, ensure_ascii=False, indent=2)
    (folder / "resultado.json").write_text(summary + "\n", encoding="utf-8")
    print(summary)


def main():
    parser = argparse.ArgumentParser(description="Multiplica matrices con cuBLAS en dos equipos WSL.")
    parser.add_argument("dimension", nargs="?", default=20248, type=int)
    parser.add_argument("--semilla", default=42, type=int)
    parser.add_argument("--equipo", default="giuli@26.156.102.200")
    parser.add_argument("--puerto", default=2222, type=int)
    parser.add_argument("--salida", default=CLUSTER / "salidas_cuda", type=Path)
    args = parser.parse_args()
    if args.dimension < 2 or not 0 <= args.semilla < 2**32:
        parser.error("Se requieren al menos dos filas y una semilla de 32 bits sin signo.")
    try:
        run(args)
    except (OSError, subprocess.SubprocessError, RuntimeError, ValueError) as error:
        print(error, file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
