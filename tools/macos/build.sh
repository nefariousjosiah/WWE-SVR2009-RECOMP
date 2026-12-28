#!/bin/zsh
# Build SvR 2009 for macOS Apple Silicon.
#   tools/macos/build.sh --census   # emulated GPU + shader dumping
#   tools/macos/build.sh --native   # native Vulkan/MoltenVK renderer
set -euo pipefail

ROOT="${0:A:h:h:h}"
cd "$ROOT"
MODE="native"
PRESET="${PRESET:-mac-arm64-release}"
EXTRA=()

while (( $# )); do
  case "$1" in
    --native) MODE="native"; shift ;;
    --census|--shader-dump) MODE="census"; shift ;;
    --preset)
      [[ $# -ge 2 ]] || { echo "--preset needs a name" >&2; exit 2; }
      PRESET="$2"; shift 2 ;;
    --) shift; EXTRA+=("$@"); break ;;
    -h|--help)
      echo "Usage: tools/macos/build.sh [--native|--census] [--preset mac-arm64-release] [-- extra cmake --build args]"
      exit 0 ;;
    *) echo "Unknown argument: $1" >&2; exit 2 ;;
  esac
done

[[ -x "$ROOT/sdk/bin/rexglue" ]] || {
  echo "ReXGlue SDK is not built yet. Run tools/macos/setup.sh first." >&2
  exit 1
}
[[ -f "$ROOT/assets/default.xex" ]] || {
  echo "assets/default.xex is missing. Run tools/macos/setup.sh --iso /path/to/game.iso" >&2
  exit 1
}

if [[ "$MODE" == "native" ]]; then
  [[ -f "$ROOT/generated/native/shader_cache.cpp" ]] || {
    echo "generated/native/shader_cache.cpp is missing." >&2
    echo "Build --census, dump shaders, then run tools/macos/build_shader_cache.sh" >&2
    exit 1
  }
  NATIVE=ON
  CENSUS=OFF
else
  NATIVE=OFF
  CENSUS=ON
fi

BUILD_DIR="$ROOT/out/build/$PRESET-$MODE"
cmake --preset "$PRESET" -B "$BUILD_DIR" \
  -DCMAKE_PREFIX_PATH="$ROOT/sdk" \
  -DSVR_NATIVE_RENDERER="$NATIVE" \
  -DSVR_D3D_CENSUS="$CENSUS" \
  -DSVR_D3D12=OFF

cmake --build "$BUILD_DIR" --parallel "${JOBS:-4}" "${EXTRA[@]}"

# Multi-config generators put the executable in Release/; single-config in the
# build root. Record the result for run.sh/package_app.sh.
exe=""
for candidate in \
  "$BUILD_DIR/Release/svr2009" \
  "$BUILD_DIR/svr2009" \
  "$BUILD_DIR/RelWithDebInfo/svr2009" \
  "$BUILD_DIR/Debug/svr2009"; do
  if [[ -x "$candidate" ]]; then exe="$candidate"; break; fi
done
[[ -n "$exe" ]] || { echo "Build finished but svr2009 executable was not found under $BUILD_DIR" >&2; exit 1; }

mkdir -p "$ROOT/out/macos"
print -r -- "$exe" > "$ROOT/out/macos/$MODE-executable.txt"
echo "Built: $exe"
file "$exe"
