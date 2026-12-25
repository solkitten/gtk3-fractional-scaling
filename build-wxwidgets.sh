#!/usr/bin/env bash
# Build the pinned patched wxGTK using the already-built private GTK.
set -euo pipefail
repo="$(cd "$(dirname "$0")" && pwd)"
work="${WORK_DIR:-$repo/build-work}"
mkdir -p "$work"
cd "$work"
work="$PWD"
prefix="${GTK_PREFIX:-$work/gtk-prefix}"
pc="$(find "$prefix" -type f -name gtk+-3.0.pc -print -quit)"
[[ -n "$pc" ]] || { echo "Build private GTK first (or set GTK_PREFIX)." >&2; exit 1; }
export PKG_CONFIG_PATH="$(dirname "$pc")${PKG_CONFIG_PATH:+:$PKG_CONFIG_PATH}"
[[ "$(pkg-config --variable=libdir gtk+-3.0)" == "$prefix/"* ]] ||
    { echo "pkg-config is not selecting the private GTK." >&2; exit 1; }
version=3.2.12
archive="wxWidgets-$version.tar.bz2"
source="wxWidgets-$version"
patch_file="$repo/patches/wxwidgets/wxWidgets-3.2.12-render-scale.patch"
if [[ ! -f "$archive" ]]; then
    curl -fL --retry 2 -o "$archive" "https://github.com/wxWidgets/wxWidgets/releases/download/v$version/$archive"
fi
printf '%s  %s\n' 'a62719bb5e1dcc41c1a6fc1eecd499c7ee8521f70402c7b1bb3342a1e16344e0' "$archive" | sha256sum -c -
if [[ ! -d "$source" ]]; then tar -xf "$archive"; fi
if patch -d "$source" -p1 --dry-run --forward --batch < "$patch_file" >/dev/null 2>&1; then
    patch -d "$source" -p1 --forward --batch < "$patch_file"
elif ! patch -d "$source" -p1 --dry-run --reverse --batch < "$patch_file" >/dev/null 2>&1; then
    echo "Patch does not match the extracted source tree; use a fresh WORK_DIR." >&2
    exit 1
fi
cmake -S "$source" -B wx-build -G Ninja -DCMAKE_BUILD_TYPE=Release \
    -DwxBUILD_TOOLKIT=gtk3 -DwxBUILD_SHARED=OFF -DwxBUILD_INSTALL=OFF \
    -DwxBUILD_SAMPLES=OFF -DwxBUILD_TESTS=OFF -DwxUSE_WEBVIEW=OFF -DwxUSE_MEDIACTRL=OFF
cmake --build wx-build --parallel "${JOBS:-12}"
printf 'wx-config: %s\n' "$work/wx-build/wx-config"
