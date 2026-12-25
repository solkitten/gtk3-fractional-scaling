#!/usr/bin/env bash
# WSLg/viewport-only fallback regression suite. Opens short-lived test windows.
# On a native fractional-scale compositor the compositor preference wins;
# this hardcoded 150% test suite is not a native-protocol test.
set -euo pipefail
source "$(dirname "$0")/env.sh"
export GDK_BACKEND=wayland GDK_FRACTIONAL_SCALE=1.5
echo "Custom viewport ownership"; "$probes/custom"
echo "Exact/legacy API"; "$probes/api"
echo "Surface lifecycle"; "$probes/lifecycle"
echo "Odd-sized surfaces"; for mode in similar image; do GDK_RENDERING=$mode "$probes/odd-legacy"; done
echo "Oversize SHM pool"; (ulimit -v 2097152; timeout 6s "$probes/pool_fixed")
echo "GL transition"; "$probes/gl_fixed"
echo "Dynamic GL allocation (controlled scale-query probe)"; "$probes/dynamic-gl"
if [[ "${GTK_REVIEW_D3D12:-0}" == 1 ]]; then
    GALLIUM_DRIVER=d3d12 "$probes/gl_fixed"
    GALLIUM_DRIVER=d3d12 "$probes/dynamic-gl"
fi
for scale in 1.0 1.25 1.5 1.75 2.0; do
    echo "Cairo $scale"; GDK_FRACTIONAL_SCALE="$scale" "$probes/demo" "$scale"
    if [[ -x "$probes/wxprobe" ]]; then
        echo "wxGTK $scale"; GDK_FRACTIONAL_SCALE="$scale" "$probes/wxprobe"
        GDK_FRACTIONAL_SCALE="$scale" "$probes/pre-realize"
    fi
done
if [[ -n "${DISPLAY:-}" ]]; then
    echo "X11 unaffected"; env -u GDK_FRACTIONAL_SCALE GDK_BACKEND=x11 "$probes/demo" 1.0
else
    echo "X11 skipped: DISPLAY is unset."
fi
echo "All executed regression checks passed."
