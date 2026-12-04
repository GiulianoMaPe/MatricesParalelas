#!/usr/bin/env python3
"""Valida producto2 y compara el piloto local y distribuido."""

import argparse
import csv
import math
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


def run(mode, binary, *arguments, timeout=120):
    result = subprocess.run(
        ["bash", str(CLUSTER / "run_linux.sh"), mode, str(binary), *arguments],
        check=True,
        stdout=subprocess.PIPE,
        text=True,
        timeout=timeout,
    )
    reader = csv.DictReader(result.stdout.splitlines())
    rows = list(reader)
    if len(rows) != 1 or len(reader.fieldnames or []) != 20:
        raise ValueError(f"{mode}: se esperaba una observación CSV de 20 columnas")
    row = rows[0]
    expected = {"processes": "2", "threads": "2", "observed_threads": "2",
                "validation_status": "OK"}
    if any(row.get(field) != value for field, value in expected.items()):
        raise ValueError(f"{mode}: ejecución inesperada: {row}")
    kernel = float(row["kernel_s"])
    total = float(row["total_s"])
    if not math.isfinite(kernel) or not math.isfinite(total) or not 0 <= kernel <= total:
        raise ValueError(f"{mode}: tiempos inválidos")
    return row


def validate_fixture(binary):
    expected = (FIXTURES / "producto2.expected.txt").read_text(encoding="utf-8")
    with tempfile.TemporaryDirectory(prefix="matrices-producto2-") as directory:
        for mode in MODES:
            output = Path(directory) / f"{mode}.txt"
            row = run(mode, binary, "--input", str(FIXTURES / "producto2.input.txt"),
                      "--output", str(output))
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
    args = parser.parse_args()
    if not 1 <= args.size <= 46340:
        parser.error("--size debe estar entre 1 y 46340")
    if args.timeout < 1:
        parser.error("--timeout debe ser positivo")
    binary = args.binary.resolve(strict=True)
    validate_fixture(binary)

    measurements = []
    for repetition in range(args.repetitions + 1):
        order = MODES if repetition % 2 == 0 else MODES[::-1]
        for mode in order:
            started = time.monotonic()
            row = run(mode, binary, "--n", str(args.size), "--seed", str(SEED),
                      "--repetition", str(repetition), timeout=args.timeout)
            expected = (str(args.size), str(SEED), str(repetition),
                        "true" if repetition == 0 else "false")
            if tuple(row[field] for field in ("n", "seed", "repetition", "is_warmup")) != expected:
                raise ValueError(f"{mode}: N, semilla o repetición inesperados")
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
