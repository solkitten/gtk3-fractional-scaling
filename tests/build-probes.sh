#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/env.sh"
mkdir -p "$probes"
for test in demo ruler api lifecycle odd-legacy pool_fixed; do
    cc "$repo/tests/$test.c" -o "$probes/$test" $(pkg-config --cflags --libs gtk+-3.0) -Wl,-rpath,"$libdir" -lm
done
cc "$repo/tests/custom.c" "$gtk_build/gdk/wayland/viewporter-protocol.c" -I"$gtk_build/gdk/wayland" \
    -o "$probes/custom" $(pkg-config --cflags --libs gtk+-3.0 wayland-client) -Wl,-rpath,"$libdir"
cc "$repo/tests/gl_fixed.c" -o "$probes/gl_fixed" $(pkg-config --cflags --libs gtk+-3.0 epoxy) -Wl,-rpath,"$libdir" -lm
cc "$repo/tests/dynamic-gl.c" -o "$probes/dynamic-gl" -Wl,--export-dynamic $(pkg-config --cflags --libs gtk+-3.0 epoxy) -Wl,-rpath,"$libdir" -lm
if [[ -x "$wx_config" ]]; then
    c++ "$repo/tests/wxprobe.cpp" -o "$probes/wxprobe" $("$wx_config" --cxxflags) -L"$libdir" $("$wx_config" --libs core,base) -pthread
    c++ "$repo/tests/pre-realize.cpp" -o "$probes/pre-realize" $("$wx_config" --cxxflags) $(pkg-config --cflags gtk+-3.0) -L"$libdir" $("$wx_config" --libs core,base) -pthread
else
    echo "wx-config absent; built GTK probes only. Set WX_CONFIG or run build-wxwidgets.sh for wx tests."
fi
echo "Probe output: $probes"
