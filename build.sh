#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
BUILD="$ROOT/build"
mkdir -p "$BUILD"

if [[ -n "${LLVM_MINGW:-}" ]]; then
    CC="${CC:-$LLVM_MINGW/bin/x86_64-w64-mingw32-clang}"
    CXX="${CXX:-$LLVM_MINGW/bin/x86_64-w64-mingw32-clang++}"
else
    CC="${CC:-x86_64-w64-mingw32-clang}"
    CXX="${CXX:-x86_64-w64-mingw32-clang++}"
fi

command -v "$CC" >/dev/null 2>&1 || { echo "C compiler not found: $CC" >&2; exit 1; }
command -v "$CXX" >/dev/null 2>&1 || { echo "C++ compiler not found: $CXX" >&2; exit 1; }

INCLUDES=(
    "-I$ROOT/third_party/minhook/include"
    "-I$ROOT/third_party/minhook/src"
    "-I$ROOT/third_party/minhook/src/hde"
)
CFLAGS=(-O2 -Wall -Wextra -Werror "${INCLUDES[@]}")

"$CC" "${CFLAGS[@]}" -c "$ROOT/third_party/minhook/src/buffer.c" -o "$BUILD/buffer_13b.o"
"$CC" "${CFLAGS[@]}" -c "$ROOT/third_party/minhook/src/hook.c" -o "$BUILD/hook_13b.o"
"$CC" "${CFLAGS[@]}" -c "$ROOT/third_party/minhook/src/trampoline.c" -o "$BUILD/trampoline_13b.o"
"$CC" "${CFLAGS[@]}" -c "$ROOT/third_party/minhook/src/hde/hde64.c" -o "$BUILD/hde64_13b.o"
"$CXX" "${CFLAGS[@]}" -std=c++17 -c "$ROOT/src/stage13b.cpp" -o "$BUILD/stage13b.o"

"$CXX" -shared -static -o "$BUILD/zlib1_stage13B.dll" \
    "$BUILD/stage13b.o" \
    "$BUILD/buffer_13b.o" \
    "$BUILD/hook_13b.o" \
    "$BUILD/trampoline_13b.o" \
    "$BUILD/hde64_13b.o" \
    "$ROOT/src/zlib1.def" \
    -lopengl32

echo "Built: $BUILD/zlib1_stage13B.dll"
if command -v sha256sum >/dev/null 2>&1; then
    sha256sum "$BUILD/zlib1_stage13B.dll"
fi
