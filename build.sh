#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
build_dir="$project_dir/build-demo"

cmake -S "$project_dir" -B "$build_dir" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build "$build_dir" --target server_sample client_sample --parallel
