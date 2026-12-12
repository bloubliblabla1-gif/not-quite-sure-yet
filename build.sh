#!/bin/bash
set -e

mapfile -d '' sources < <(find . -type f -name '*.cpp' -not -path './.git/*' -print0)

if ((${#sources[@]} == 0)); then
    echo "No C++ source files found." >&2
    exit 1
fi

g++ -fdiagnostics-color=always -g "${sources[@]}" -I. -Iprocessing -o program
echo "Build finished!"