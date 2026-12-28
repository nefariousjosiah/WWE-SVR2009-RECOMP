#!/bin/zsh
# Run the macOS SvR 2009 build.
#   tools/macos/run.sh                 # native renderer
#   tools/macos/run.sh --census        # shader-dump / emulated GPU build
# Extra --name=value settings are passed through. Defaults are only added when
# the caller has not supplied that setting, because duplicate settings are rejected.
set -euo pipefail

ROOT="${0:A:h:h:h}"
cd "$ROOT"
MODE="native"
EXTRA=()

while (( $# )); do
  case "$1" in
    --native) MODE="native"; shift ;;
    --census|--shader-dump) MODE="census"; shift ;;
    *) EXTRA+=("$1"); shift ;;
  esac
done

record="$ROOT/out/macos/$MODE-executable.txt"
[[ -f "$record" ]] || {
  echo "No $MODE build recorded. Run tools/macos/build.sh --$MODE first." >&2
  exit 1
}
exe="$(<"$record")"
[[ -x "$exe" ]] || { echo "Recorded executable is missing: $exe" >&2; exit 1; }

mkdir -p "$ROOT/logs" "$ROOT/userdata"
log="$ROOT/logs/game.log"
[[ -f "$log" ]] && mv -f "$log" "$ROOT/logs/game.prev.log"

typeset -A given
for arg in "${EXTRA[@]}"; do
  if [[ "$arg" =~ '^--([^=]+)' ]]; then given[$match[1]]=1; fi
done

defaults=(
  "--mnk_mode=true"
  "--texture_cache_memory_limit_soft=1536"
  "--texture_cache_memory_limit_hard=2048"
  "--fullscreen=true"
  "--window_width=1600"
  "--window_height=900"
  "--gpu_backend=vulkan"
  "--svr_60fps=true"
  "--anisotropic_override=4"
)

args=(
  "--game_data_root=$ROOT/assets"
  "--user_data_root=$ROOT/userdata"
  "--log_file=$log"
)
for arg in "${defaults[@]}"; do
  name="${arg#--}"; name="${name%%=*}"
  [[ -n "${given[$name]:-}" ]] || args+=("$arg")
done
args+=("${EXTRA[@]}")

# MoltenVK configuration also happens in the renderer's Apple startup code;
# setting these here makes the first process deterministic too.
export MVK_CONFIG_SYNCHRONOUS_QUEUE_SUBMITS="${MVK_CONFIG_SYNCHRONOUS_QUEUE_SUBMITS:-1}"
export MVK_CONFIG_SEMAPHORE_SUPPORT_STYLE="${MVK_CONFIG_SEMAPHORE_SUPPORT_STYLE:-3}"
export MVK_CONFIG_PRESENT_WITH_COMMAND_BUFFER="${MVK_CONFIG_PRESENT_WITH_COMMAND_BUFFER:-1}"
export SDL_MAC_PRESS_AND_HOLD="${SDL_MAC_PRESS_AND_HOLD:-0}"

echo "Launching: $exe ${args[*]}"
echo "Log: $log"
SDL_VIDEO_MAC_FULLSCREEN_SPACES=0 exec "$exe" "${args[@]}"
