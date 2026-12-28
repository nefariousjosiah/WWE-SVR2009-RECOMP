# WWE SmackDown vs. Raw 2009 recomp — macOS Apple Silicon

Status: **working native Apple Silicon build**, tested on an M1 MacBook Air
(macOS 27, Command Line Tools only) at 60fps in fullscreen. No game ISO,
extracted game files, generated game C++, or generated shader cache is
included — you supply your own disc image, exactly as on Windows.

The native renderer runs through Vulkan → MoltenVK → Metal. The underlying
ReXGlue SDK version pinned by the project supports macOS ARM64, and the
renderer already contained Apple/MoltenVK window code; this adds the macOS
build scripts and the small fixes needed to compile and run on a Mac.

## Requirements

- Apple Silicon Mac
- macOS 13.3 or newer
- Xcode Command Line Tools with AppleClang 16 or newer (full Xcode is not
  required)
- Homebrew packages: `cmake`, `ninja`, `python`
- Free disk space: the ISO is about 7.3GB and extracted assets about 6.5GB,
  plus generated code, the SDK, shader dumps and two builds during setup.
  Freeing 25–35GB before starting is sensible; the ISO and the shader-dump
  build can be deleted afterwards.
- Your own USA/Europe Xbox 360 disc image:
  - Title ID: `54510826`
  - Media ID: `7AFA4596`

Install the basic tools if needed:

```bash
brew install cmake ninja python
```

## Build sequence

From the project folder:

```bash
tools/macos/setup.sh --iso "/path/to/your-svr2009.iso"
```

That script:

1. Fetches ReXGlue SDK `c94f5eb`, plume `e0c8871`, and XenosRecomp
   `339af41`, including submodules.
2. Applies the project's three pinned patches.
3. Links the bundled arm64 DXC library into the location DXC expects.
4. Builds and installs ReXGlue for `mac-arm64` into `sdk/`.
5. Extracts your ISO into `assets/`.
6. Runs ReXGlue codegen into `generated/default/`.
7. Builds the shader-dump (census) version first.

Then collect shaders by playing through menus and at least one match. The
census build uses the emulated GPU and runs slowly (around 10fps on an M1);
that is expected. A full dump is **497 shaders**:

```bash
SVR_DUMP_SHADERS="$PWD/logs/shaders" tools/macos/run.sh --census
```

Build the native shader cache:

```bash
tools/macos/build_shader_cache.sh
```

Build and run the native Vulkan/MoltenVK renderer:

```bash
tools/macos/build.sh --native
tools/macos/run.sh
```

Package a personal app bundle after the native build works:

```bash
tools/macos/package_app.sh
```

By default the app symlinks `assets/` from the project instead of duplicating
the game files. Use `tools/macos/package_app.sh --copy-assets` only for a
self-contained personal copy.

## Fullscreen note

The run script and packaged app set `SDL_VIDEO_MAC_FULLSCREEN_SPACES=0`, so
fullscreen is borderless on the current desktop instead of a native macOS
fullscreen Space. Native Spaces fullscreen showed a black screen unless the
Dock was set to auto-hide, and left empty Spaces behind after quitting.
Borderless fullscreen avoids both problems and needs no Dock changes.

## Known quirks

- The first entrance after each launch can hitch briefly while MoltenVK
  compiles pipelines; it smooths out immediately afterwards. Previously used
  pipelines are pre-compiled in the background from `pipelines.bin`.
- The FPS counter is toggled with F2 (or `--svr_fps_counter=false`).
- The in-game updater and file picker are Windows implementations; the Mac
  build relies on explicit paths and manual updates.

## Changes in this macOS support

- Added `tools/macos/setup.sh`, `build.sh`, `build_shader_cache.sh`,
  `run.sh` and `package_app.sh`.
- `cmake/native_renderer.cmake`: use the arm64 `dxc-macos`, link `iconv` on
  Apple, and use ld64's `-Wl,-map,...` linker-map spelling instead of the
  Windows `-Wl,/MAP:...`.
- `src/dev/d3d_census.cpp`: omit the census hook for `sub_82257958`, which
  `src/gpu_wait.cpp` already hooks; the duplicate is a link error with
  Mach-O/ld64.

macOS support prepared by Muse (Meta AI) and tested end-to-end by prb7m
on an M1 MacBook Air.
