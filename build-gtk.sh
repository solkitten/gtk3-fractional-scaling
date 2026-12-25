#!/usr/bin/env bash
# Build the pinned patched GTK in a private prefix; never install system-wide.
set -euo pipefail
repo="$(cd "$(dirname "$0")" && pwd)"
work="${WORK_DIR:-$repo/build-work}"
mkdir -p "$work"
cd "$work"
work="$PWD"
version=3.24.52
archive="gtk-$version.tar.xz"
source="gtk-$version"
patch_file="$repo/patches/gtk3/gtk-3.24.52-fractional-wayland.patch"
prefix="${GTK_PREFIX:-$work/gtk-prefix}"
if [[ ! -f "$archive" ]]; then
    curl -fL --retry 2 -o "$archive" "https://download.gnome.org/sources/gtk/3.24/$archive"
fi
printf '%s  %s\n' '80931fa472a77b9a164f6740e3c0b444fac6770054632d35a7ff9d679e5e7b9f' "$archive" | sha256sum -c -
if [[ ! -d "$source" ]]; then tar -xf "$archive"; fi
if patch -d "$source" -p1 --dry-run --forward --batch < "$patch_file" >/dev/null 2>&1; then
    patch -d "$source" -p1 --forward --batch < "$patch_file"
elif ! patch -d "$source" -p1 --dry-run --reverse --batch < "$patch_file" >/dev/null 2>&1; then
    echo "Patch does not match the extracted source tree; use a fresh WORK_DIR." >&2
    exit 1
fi
if [[ ! -x tools/bin/meson ]]; then
    python3 -m venv tools
    tools/bin/pip install 'meson==1.13.1'
fi
if [[ ! -f gtk-build/build.ninja ]]; then
    tools/bin/meson setup gtk-build "$source" --prefix="$prefix" --libdir=lib --buildtype=release \
        -Dx11_backend=true -Dwayland_backend=true -Ddemos=false -Dexamples=false \
        -Dtests=false -Dintrospection=false -Dgtk_doc=false -Dman=false \
        -Dprint_backends=file -Dcolord=no -Dtracker3=false -Dcloudproviders=false
fi
ninja -C gtk-build -j "${JOBS:-12}"
tools/bin/meson install -C gtk-build --no-rebuild
printf 'Private GTK installed in %s\n' "$prefix"
