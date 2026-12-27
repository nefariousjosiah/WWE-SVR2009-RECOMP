#!/bin/zsh
# Convert dumped SvR 2009 shaders into generated/native/shader_cache.cpp.
set -euo pipefail

ROOT="${0:A:h:h:h}"
cd "$ROOT"
SHADERS="${1:-$ROOT/logs/shaders}"

[[ -d "$SHADERS" ]] || { echo "Shader dump folder not found: $SHADERS" >&2; exit 1; }
if [[ -z "$(find "$SHADERS" -type f -print -quit)" ]]; then
  echo "No dumped shaders in $SHADERS" >&2
  echo "Run: SVR_DUMP_SHADERS=\"$ROOT/logs/shaders\" tools/macos/run.sh --census" >&2
  exit 1
fi

SRC="$ROOT/third_party/XenosRecomp"
OUT="$ROOT/out/xenosrecomp"
[[ -d "$SRC" ]] || { echo "XenosRecomp is missing; run tools/macos/setup.sh" >&2; exit 1; }

cmake -S "$SRC" -B "$OUT" -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=arm64 \
  -DCMAKE_CXX_FLAGS=-DREBLUE_RECOMP
cmake --build "$OUT" --target XenosRecomp --parallel "${JOBS:-4}"

tool=""
for candidate in "$OUT/XenosRecomp/XenosRecomp" "$OUT/XenosRecomp" "$OUT/Release/XenosRecomp"; do
  if [[ -x "$candidate" ]]; then tool="$candidate"; break; fi
done
[[ -n "$tool" ]] || { echo "XenosRecomp executable was not found under $OUT" >&2; exit 1; }

mkdir -p "$ROOT/generated/native" "$ROOT/logs/shader_hlsl"
"$tool" "$SHADERS" "$ROOT/generated/native/shader_cache.cpp" \
  "$SRC/XenosRecomp/shader_common.h" "$ROOT/logs/shader_hlsl"

echo "Wrote generated/native/shader_cache.cpp"
echo "Next: tools/macos/build.sh --native"
