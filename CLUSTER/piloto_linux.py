#!/usr/bin/env python3
"""Valida producto2 y compara el piloto local y distribuido."""

import argparse
import csv
import math
import os
import statistics
import subprocess
import tempfile
import time
from pathlib import Path


CLUSTER = Path(__file__).resolve().parent
FIXTURES = CLUSTER.parent / "tests" / "fixtures"
MODES = ("local", "cluster")
DEFAULT_SIZE = 1024
SEED = 42
REPETITIONS = 5


def run(mode, binary, *arguments, threads=2, local_processes=2,
        remote_processes=1, timeout=120):
    environment = os.environ.copy()
    environment["OMP_NUM_THREADS"] = str(threads)
    environment["CLUSTER_LOCAL_PROCESSES"] = str(local_processes)
    environment["CLUSTER_REMOTE_PROCESSES"] = str(remote_processes)
    result = subprocess.run(
        ["bash", str(CLUSTER / "run_linux.sh"), mode, str(binary), *arguments],
        check=True,
        stdout=subprocess.PIPE,
        text=True,
        timeout=timeout,
        env=environment,
    )
    reader = csv.DictReader(result.stdout.splitlines())
    rows = list(reader)
    if len(rows) != 1 or len(reader.fieldnames or []) != 21:
        raise ValueError(f"{mode}: se esperaba una observación CSV de 21 columnas")
    row = rows[0]
    expected_processes = (local_processes if mode == "local" else
                          local_processes + remote_processes)
    expected = {"processes": str(expected_processes),
                "threads": str(threads), "observed_threads": str(threads),
                "validation_status": "OK"}
    if any(row.get(field) != value for field, value in expected.items()):
        raise ValueError(f"{mode}: ejecución inesperada: {row}")
    kernel = float(row["kernel_s"])
    total = float(row["total_s"])
    if not math.isfinite(kernel) or not math.isfinite(total) or not 0 <= kernel <= total:
        raise ValueError(f"{mode}: tiempos inválidos")
    return row


def validate_fixture(binary, *, threads, local_processes, remote_processes, timeout):
    expected = (FIXTURES / "producto2.expected.txt").read_text(encoding="utf-8")
    with tempfile.TemporaryDirectory(prefix="matrices-producto2-") as directory:
        for mode in MODES:
            output = Path(directory) / f"{mode}.txt"
            row = run(mode, binary, "--input", str(FIXTURES / "producto2.input.txt"),
                      "--output", str(output), threads=threads,
                      local_processes=local_processes,
                      remote_processes=remote_processes, timeout=timeout)
            if row["n"] != "2" or output.read_text(encoding="utf-8") != expected:
                raise ValueError(f"{mode}: el resultado de producto2 difiere del esperado")
            print(f"producto2 {mode}: OK", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("binary", type=Path)
    parser.add_argument("csv_output", type=Path)
    parser.add_argument("--size", type=int, default=DEFAULT_SIZE,
                        help=f"dimensión de las matrices (por defecto {DEFAULT_SIZE})")
    parser.add_argument("--repetitions", type=int, choices=range(1, REPETITIONS + 1),
                        default=REPETITIONS, help=f"mediciones por modo (por defecto {REPETITIONS})")
    parser.add_argument("--timeout", type=int, default=120,
                        help="límite en segundos por corrida completa (por defecto 120)")
    parser.add_argument("--threads", type=int, default=2,
                        help="hilos OpenMP por proceso (por defecto 2)")
    parser.add_argument("--local-processes", type=int, default=2,
                        help="procesos MPI en la PC (por defecto 2)")
    parser.add_argument("--remote-processes", type=int, default=1,
                        help="procesos MPI en la laptop en modo cluster (por defecto 1)")
    args = parser.parse_args()
    if not 1 <= args.size <= 46340:
        parser.error("--size debe estar entre 1 y 46340")
    if args.timeout < 1:
        parser.error("--timeout debe ser positivo")
    if args.threads < 1 or args.local_processes < 1 or args.remote_processes < 1:
        parser.error("--threads y la cantidad de procesos deben ser positivos")
    binary = args.binary.resolve(strict=True)
    validate_fixture(binary, threads=args.threads,
                     local_processes=args.local_processes,
                     remote_processes=args.remote_processes, timeout=args.timeout)

    measurements = []
    for repetition in range(args.repetitions + 1):
        order = MODES if repetition % 2 == 0 else MODES[::-1]
        for mode in order:
            started = time.monotonic()
            row = run(mode, binary, "--n", str(args.size), "--seed", str(SEED),
                      "--repetition", str(repetition), threads=args.threads,
                      local_processes=args.local_processes,
                      remote_processes=args.remote_processes, timeout=args.timeout)
            expected_processes = (args.local_processes if mode == "local" else
                                  args.local_processes + args.remote_processes)
            expected = (str(args.size), str(SEED), str(repetition),
                        "true" if repetition == 0 else "false")
            if tuple(row[field] for field in ("n", "seed", "repetition", "is_warmup")) != expected:
                raise ValueError(f"{mode}: N, semilla o repetición inesperados")
            if row["processes"] != str(expected_processes) or row["threads"] != str(args.threads):
                raise ValueError(f"{mode}: distribución inesperada de procesos o hilos")
            if measurements and row["commit"] != measurements[0]["commit"]:
                raise ValueError(f"{mode}: los binarios no corresponden a la misma revisión")
            measurements.append({"modo": mode, **row})
            print(f"{mode} repetición {repetition}: "
                  f"{row['kernel_s']} s de cálculo, {row['total_s']} s totales "
                  f"({time.monotonic() - started:.1f} s de ejecución completa)", flush=True)

    with args.csv_output.open("w", newline="", encoding="utf-8") as stream:
        writer = csv.DictWriter(stream, fieldnames=list(measurements[0]), lineterminator="\n")
        writer.writeheader()
        writer.writerows(measurements)

    for mode in MODES:
        measured = [row for row in measurements if row["modo"] == mode
                    and row["is_warmup"] == "false"]
        kernel_times = [float(row["kernel_s"]) for row in measured]
        total_times = [float(row["total_s"]) for row in measured]
        print(f"{mode}: mediana de cálculo {statistics.median(kernel_times):.6f} s, "
              f"mediana total {statistics.median(total_times):.6f} s")


if __name__ == "__main__":
    main()
