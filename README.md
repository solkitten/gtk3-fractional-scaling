# GTK3 fractional Wayland scaling (experimental)

Two independent patches enable true fractional-resolution rendering in **GTK 3.24.52** and expose the exact scale to **wxWidgets 3.2.12 / wxGTK3**.

GTK renders into a correctly sized fractional SHM/Cairo or EGL buffer while retaining logical window dimensions. The legacy integer GTK scale API and ABI remain intact; `gdk_window_get_render_scale()` exposes the exact factor. The wxGTK patch discovers that optional symbol at runtime and falls back on unmodified GTK3. No application-specific source or changes are included.

| Patch | Upstream release |
|---|---|
| [GTK3 Wayland](patches/gtk3/gtk-3.24.52-fractional-wayland.patch) | GTK 3.24.52 |
| [wxGTK3 exact content scale](patches/wxwidgets/wxWidgets-3.2.12-render-scale.patch) | wxWidgets 3.2.12 |

## Build on Linux / WSL

Install the upstream GTK3/Wayland build dependencies, including wayland-protocols **≥ 1.31**, wayland-scanner, Ninja, Python with venv, C/C++ toolchain, pkg-config, and the wxGTK/GL development dependencies. The scripts use curl, GNU patch, tar, sha256sum, and CMake (wx). Prefer the native Linux filesystem for source/build trees under WSL.

```sh
bash build-gtk.sh
bash build-wxwidgets.sh
bash tests/build-probes.sh
```

Both upstream tarballs are SHA-256 verified. Installation is confined to the private build-work/gtk-prefix, and the wx build uses that private GTK via pkg-config. The system GTK is not replaced. Set WORK_DIR, GTK_PREFIX, PROBE_DIR, GTK_BUILD, WX_CONFIG or JOBS if you need custom locations. Use a fresh WORK_DIR when changing pins or build options.

## Run

On a compositor advertising the fractional-scale manager, the patch honors the compositor's preferred scale.

The tested WSLg advertises wp_viewporter but **not** wp_fractional_scale_manager_v1. It therefore needs an explicit process-local fallback matching the host display. For a real 150% Windows display:

```sh
source tests/env.sh
export GDK_BACKEND=wayland
export GDK_FRACTIONAL_SCALE=1.5
"$probes/demo" 1.5
"$probes/wxprobe"
```

Select the appropriate private GTK library path for your application and build that application against the patched wxWidgets if it queries wxGTK content scale. The override is not auto-discovery; do not set 1.5 for a different host display scale expecting pixel-for-pixel presentation.

## Validation

```sh
bash tests/run.sh
```

This suite exercises the explicit fallback on WSLg, including temporary Cairo allocations, legacy API behavior, custom viewport ownership, window lifecycle, resize, GL framebuffer allocation and five wx/Cairo scale factors. It opens short-lived windows. On a native compositor the preferred scale takes precedence, so the fixed-value WSLg regression suite isn't a test of native scale events.

On Windows, run the [matrix probe](tests/wslg-matrix.ps1) with a path to the Linux checkout, for example:

```powershell
.\tests\wslg-matrix.ps1 -Probe ruler -Lab /path/to/gtk3-fractional-scaling
.\tests\wslg-matrix.ps1 -Probe wxprobe -Lab /path/to/gtk3-fractional-scaling
```

Use -SendTestClick to verify logical input mapping. Keep probe windows unobscured. Custom prefixes can be passed via -GtkLibDir and -ProbeDir.

See [implementation notes](docs/design.md), [results and limits](docs/validation.md), [toolkit review corrections](docs/review.md) and [screenshot reproduction](screenshots/README.md). The actual 150% host test measured correct physical geometry at pixel resolution. All five override render scales passed, but host DPI remained 150% throughout; only its matching override establishes 1:1 presentation. Native compositor events, mixed-DPI displays and GPU readback performance remain open.

## Licence

See [LICENSE](LICENSE) and exact [upstream licence texts](LICENSES/). The toolkits remain under their respective upstream licences. No upstream source release, binaries or build artifacts are included.
