#!/usr/bin/env bash
set -euo pipefail

usage() {
    printf 'Uso: %s DIRECTORIO_DE_SALIDA COMMIT\n' "$0" >&2
    exit 2
}

[[ $# -eq 2 && -n $1 && $2 =~ ^[[:xdigit:]]{7,40}$ ]] || usage
script_dir=$(cd -- "$(dirname -- "$0")" && pwd -P)
source_dir="$script_dir/../c_paralelo"
mkdir -p -- "$1"
output_dir=$(cd -- "$1" && pwd -P)
stage=$(mktemp -d "$output_dir/.c_paralelo.XXXXXXXX")
trap 'rm -rf -- "$stage"' EXIT

patch --batch --forward --fuzz=0 --reject-file=- --output "$stage/main.c" \
    "$source_dir/src/main.c" "$script_dir/c_paralelo-linux.patch"
printf '#define PROJECT_COMMIT "%s"\n#define PROJECT_CONFIGURATION "Release"\n' \
    "$2" > "$stage/build_info.h"

mpicc -std=c11 -O3 -DNDEBUG -fopenmp -Wall -Wextra -Wpedantic \
    -I "$stage" -I "$source_dir/include" \
    "$stage/main.c" "$source_dir/src/input.c" "$source_dir/src/matrix.c" \
    "$source_dir/src/partition.c" -lm -o "$stage/c_paralelo"
mv -f -- "$stage/c_paralelo" "$output_dir/c_paralelo"
printf '%s\n' "$output_dir/c_paralelo"
