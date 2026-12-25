# Source from another shell script. All builds stay in the selected workspace.
repo="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
work="${WORK_DIR:-$repo/build-work}"
prefix="${GTK_PREFIX:-$work/gtk-prefix}"
probes="${PROBE_DIR:-$work/probes}"
gtk_build="${GTK_BUILD:-$work/gtk-build}"
wx_config="${WX_CONFIG:-$work/wx-build/wx-config}"
pc="$(find "$prefix" -type f -name gtk+-3.0.pc -print -quit)"
[[ -n "$pc" ]] || { echo "Build private GTK first (or set GTK_PREFIX)." >&2; exit 1; }
export PKG_CONFIG_PATH="$(dirname "$pc")${PKG_CONFIG_PATH:+:$PKG_CONFIG_PATH}"
libdir="$(pkg-config --variable=libdir gtk+-3.0)"
[[ "$libdir" == "$prefix/"* ]] ||
    { echo "Expected the private GTK prefix; got $libdir." >&2; exit 1; }
export LD_LIBRARY_PATH="$libdir${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
