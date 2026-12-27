#!/bin/zsh
# WWE SmackDown vs. Raw 2009 recomp: macOS Apple Silicon setup.
#
#   tools/macos/setup.sh --iso "$HOME/Downloads/your-svr2009.iso"
#
# Without --iso this prepares the third-party sources and ReXGlue SDK only.
# The game code and shader cache are generated locally from your own disc image;
# neither is included in this repository or in the prepared Mac source bundle.
set -euo pipefail

ROOT="${0:A:h:h:h}"
cd "$ROOT"

ISO=""
SKIP_BUILD=0
while (( $# )); do
  case "$1" in
    --iso)
      [[ $# -ge 2 ]] || { echo "--iso needs a path" >&2; exit 2; }
      ISO="$2"; shift 2 ;;
    --skip-build)
      SKIP_BUILD=1; shift ;;
    -h|--help)
      echo "Usage: tools/macos/setup.sh [--iso /path/to/game.iso] [--skip-build]"
      exit 0 ;;
    *)
      echo "Unknown argument: $1" >&2; exit 2 ;;
  esac
done

step() { print -P "\n%F{cyan}=== $1%f"; }
die() { print -P "%F{red}error:%f $1" >&2; exit 1; }

[[ "$(uname -s)" == "Darwin" ]] || die "this setup is for macOS"
[[ "$(uname -m)" == "arm64" ]] || die "this prepared build targets Apple Silicon (arm64)"

for tool in git cmake ninja python3 clang clang++; do
  command -v "$tool" >/dev/null || die "$tool is missing; install Xcode Command Line Tools and run: brew install cmake ninja python"
done

free_gb="$(df -Pk "$ROOT" | awk 'NR==2 {printf "%.0f", $4/1048576}')"
if (( free_gb < 35 )); then
  print -P "%F{yellow}warning:%f only about ${free_gb}GB is free. The ISO, extracted assets, generated C++, SDK and two game builds can need substantially more; free space before building if possible."
fi

fetch() {
  local url="$1" dir="$2" commit="$3" patch="$4"
  if [[ ! -e "$dir/CMakeLists.txt" ]]; then
    step "Fetching $url ($commit)"
    mkdir -p "${dir:h}"
    git clone "$url" "$dir"
  fi

  if [[ "$(git -C "$dir" rev-parse --short HEAD)" != "$commit" ]]; then
    step "Checking out $commit in $dir"
    git -C "$dir" checkout "$commit"
  fi

  step "Updating submodules in $dir"
  git -C "$dir" submodule update --init --recursive --depth 1 --jobs 8

  if [[ -n "$patch" ]]; then
    if git -C "$dir" apply --reverse --check "$patch" >/dev/null 2>&1; then
      echo "Patch already applied: $patch"
    elif git -C "$dir" apply --check "$patch" >/dev/null 2>&1; then
      step "Applying $patch"
      git -C "$dir" apply "$patch"
    else
      die "patch does not apply cleanly: $patch (check for local changes in $dir)"
    fi
  fi
}

fetch "https://github.com/rexglue/rexglue-sdk.git" \
  "$ROOT/third_party/rexglue-sdk" "c94f5eb" "$ROOT/patches/rexglue-sdk.patch"
fetch "https://github.com/zolaware/plume.git" \
  "$ROOT/third_party/plume" "e0c8871" "$ROOT/patches/plume.patch"
fetch "https://github.com/zolaware/reblue-XenosRecomp.git" \
  "$ROOT/third_party/XenosRecomp" "339af41" "$ROOT/patches/xenosrecomp.patch"

# The bundled macOS DXC is used to compile the native renderer's host shaders.
# It looks for libdxcompiler.dylib under bin/lib, but the arm64 library ships
# in lib/arm64, so link the expected location to the real one.
dxc_bin="$ROOT/third_party/XenosRecomp/thirdparty/dxc-bin/bin"
if [[ -d "$dxc_bin/../lib/arm64" && ! -e "$dxc_bin/lib" ]]; then
  ln -s ../lib/arm64 "$dxc_bin/lib"
fi
dxc="$dxc_bin/arm64/dxc-macos"
if [[ -f "$dxc" ]]; then
  chmod +x "$dxc"
  if ! "$dxc" --version >/dev/null 2>&1; then
    print -P "%F{yellow}warning:%f bundled dxc-macos did not run. It may be an Intel binary needing Rosetta, or may need quarantine removal."
  fi
else
  print -P "%F{yellow}warning:%f dxc-macos was not found at $dxc"
fi

if [[ ! -x "$ROOT/sdk/bin/rexglue" ]]; then
  step "Building ReXGlue SDK (mac-arm64 Release) -> sdk/"
  (
    cd "$ROOT/third_party/rexglue-sdk"
    cmake --preset mac-arm64 \
      -DREXGLUE_USE_VULKAN=ON \
      -DCMAKE_INSTALL_PREFIX="$ROOT/sdk"
    cmake --build out/build/mac-arm64 --config Release --target install \
      --parallel "${JOBS:-4}"
  )
else
  echo "ReXGlue SDK already installed in sdk/"
fi

if [[ -z "$ISO" && ! -f "$ROOT/assets/default.xex" ]]; then
  cat <<'EOF'

Third-party sources and the SDK are ready.

Next, rerun with your own USA/Europe SvR 2009 disc image:
  tools/macos/setup.sh --iso "/path/to/your-svr2009.iso"
EOF
  exit 0
fi

if [[ ! -f "$ROOT/assets/default.xex" ]]; then
  [[ -f "$ISO" ]] || die "ISO not found: $ISO"
  step "Extracting your disc image -> assets/"
  python3 "$ROOT/tools/xiso_extract.py" "$ISO" "$ROOT/assets"
fi

if [[ ! -f "$ROOT/generated/default/sources.cmake" ]]; then
  step "Recompiling default.xex -> generated/default"
  mkdir -p "$ROOT/logs"
  "$ROOT/sdk/bin/rexglue" --log-file "$ROOT/logs/codegen.log" \
    codegen "$ROOT/svr2009_manifest.toml"
fi

if (( SKIP_BUILD )); then
  echo "Setup complete; game build skipped."
  exit 0
fi

if [[ -f "$ROOT/generated/native/shader_cache.cpp" ]]; then
  step "Building native-renderer game"
  "$ROOT/tools/macos/build.sh" --native
  echo "Done. Run with: tools/macos/run.sh"
else
  step "Building shader-dump game (emulated GPU)"
  "$ROOT/tools/macos/build.sh" --census
  cat <<'EOF'

The native renderer needs shaders collected from your own copy once:

  1. Run the shader-dump build and play through menus and a match:
       SVR_DUMP_SHADERS="$PWD/logs/shaders" tools/macos/run.sh --census

  2. Build the native shader cache:
       tools/macos/build_shader_cache.sh

  3. Build and run the native renderer:
       tools/macos/build.sh --native
       tools/macos/run.sh
EOF
fi
