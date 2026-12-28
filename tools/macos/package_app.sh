#!/bin/zsh
# Package the native macOS build as a personal .app bundle.
# Game assets are symlinked by default so the app does not duplicate several GB.
# Use --copy-assets for a self-contained personal copy.
set -euo pipefail

ROOT="${0:A:h:h:h}"
cd "$ROOT"
COPY_ASSETS=0
APP="${APP:-$ROOT/dist/WWE SmackDown vs. Raw 2009.app}"

while (( $# )); do
  case "$1" in
    --copy-assets) COPY_ASSETS=1; shift ;;
    --app)
      [[ $# -ge 2 ]] || { echo "--app needs a path" >&2; exit 2; }
      APP="$2"; shift 2 ;;
    *) echo "Unknown argument: $1" >&2; exit 2 ;;
  esac
done

record="$ROOT/out/macos/native-executable.txt"
[[ -f "$record" ]] || { echo "Build the native version first: tools/macos/build.sh --native" >&2; exit 1; }
exe="$(<"$record")"
exe_dir="${exe:h}"
[[ -x "$exe" ]] || { echo "Executable missing: $exe" >&2; exit 1; }
[[ -f "$ROOT/assets/default.xex" ]] || { echo "assets/default.xex is missing" >&2; exit 1; }

rm -rf "$APP"
mkdir -p "$APP/Contents/MacOS" "$APP/Contents/Resources" "$APP/Contents/Frameworks"

cp "$exe" "$APP/Contents/MacOS/svr2009-bin"
chmod +x "$APP/Contents/MacOS/svr2009-bin"
cat > "$APP/Contents/MacOS/svr2009" <<'LAUNCHER'
#!/bin/zsh
DIR="${0:A:h}"
SDL_VIDEO_MAC_FULLSCREEN_SPACES=0 exec "$DIR/svr2009-bin" \
  --game_data_root="$DIR/assets" \
  --user_data_root="$DIR/userdata" \
  --mnk_mode=true \
  --texture_cache_memory_limit_soft=1536 \
  --texture_cache_memory_limit_hard=2048 \
  --fullscreen=true \
  --window_width=1600 \
  --window_height=900 \
  --gpu_backend=vulkan \
  --svr_60fps=true \
  --anisotropic_override=4 \
  "$@"
LAUNCHER
chmod +x "$APP/Contents/MacOS/svr2009"

# SDK/runtime libraries staged beside the executable, plus Vulkan/MoltenVK.
for item in "$exe_dir"/*.dylib; do
  [[ -e "$item" ]] && cp -a "$item" "$APP/Contents/MacOS/"
done
if [[ -d "$exe_dir/vulkan" ]]; then
  cp -a "$exe_dir/vulkan" "$APP/Contents/MacOS/vulkan"
fi
if [[ -d "$exe_dir/fonts" ]]; then
  cp -a "$exe_dir/fonts" "$APP/Contents/MacOS/fonts"
else
  cp -a "$ROOT/res/fonts" "$APP/Contents/MacOS/fonts"
fi

if (( COPY_ASSETS )); then
  cp -a "$ROOT/assets" "$APP/Contents/MacOS/assets"
else
  ln -s "$ROOT/assets" "$APP/Contents/MacOS/assets"
fi
mkdir -p "$APP/Contents/MacOS/userdata"

cat > "$APP/Contents/Info.plist" <<'PLIST'
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
  <key>CFBundleName</key><string>WWE SmackDown vs. Raw 2009</string>
  <key>CFBundleDisplayName</key><string>WWE SmackDown vs. Raw 2009</string>
  <key>CFBundleIdentifier</key><string>local.svr2009.recomp</string>
  <key>CFBundleExecutable</key><string>svr2009</string>
  <key>CFBundlePackageType</key><string>APPL</string>
  <key>CFBundleShortVersionString</key><string>4.2-mac-prep</string>
  <key>LSMinimumSystemVersion</key><string>13.3</string>
  <key>NSHighResolutionCapable</key><true/>
  <key>LSApplicationCategoryType</key><string>public.app-category.games</string>
  <key>LSSupportsGameMode</key><true/>
</dict>
</plist>
PLIST

xattr -cr "$APP" 2>/dev/null || true
# Do not re-sign the bundle: Contents/MacOS contains data folders (fonts,
# vulkan/share, userdata) that codesign rejects as unrecognised subcomponents.
# The executable and dylibs keep their existing linker signatures.
touch "$APP"

echo "Packaged: $APP"
file "$APP/Contents/MacOS/svr2009-bin"
