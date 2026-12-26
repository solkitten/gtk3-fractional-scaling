# Design and interfaces

GTK3 historically reports an integer widget/window scale. This patch separates the exact render scale used to allocate and draw buffers from that integer compatibility interface. It does not redefine the integer API or require callers to link a new GTK symbol.

* `wp_fractional_scale_manager_v1` provides the preferred exact surface scale when advertised by the compositor. The patch also binds `wp_viewporter` for fractional buffer geometry.
* WSLg's observed registry exposes the viewporter but not the fractional-scale manager. With this environment use the explicit process-local `GDK_FRACTIONAL_SCALE` fallback (range 1.0–8.0), matched to the actual desktop scale. A native protocol offer takes precedence.
* The Wayland buffer is sized to the fractional physical resolution and the destination is the logical surface size. Cairo/SHM and EGL use the exact render scale. The legacy integer GTK API and old `scale=0` image semantics remain intact.
* `gdk_window_get_render_scale()` is the optional exact-scale query. wxWidgets discovers it with `dlsym(RTLD_DEFAULT, ...)`; existing binaries use the legacy integer scale if the symbol is absent. The pre-realization root/toplevel fallback maintains stable content scale during first layout.
* Scrolling widgets invalidate cached surfaces when the exact render scale changes. At fractional scale, Cairo copies the rasterized cache with nearest-neighbor sampling to avoid blurring text at subpixel offsets.
* GLArea rechecks framebuffer dimensions; GPU readback/Cairo compositing and full EGL swaps remain conservative. The patch does not attempt to port an unrelated renderer.

## Prior art

These were design references rather than patches applied directly:

- [GTK3 X11 fractional scaling (Stained Glass OS)](https://github.com/Stained-Glass-OS/sg-image/blob/66fdc39881b239c991bc86bd033ca26b8b85cd54/gtk-scale/gtk3-fractional-scale.patch)
- GTK4 Wayland protocol [!5763](https://gitlab.gnome.org/GNOME/gtk/-/merge_requests/5763) and fractional Cairo [!5767](https://gitlab.gnome.org/GNOME/gtk/-/merge_requests/5767)
- GTK4 exact scale API [!5769](https://gitlab.gnome.org/GNOME/gtk/-/merge_requests/5769) and GL renderer [!5770](https://gitlab.gnome.org/GNOME/gtk/-/merge_requests/5770)

Related upstream GTK4 commits: `54e8bd89`, `40ac6f22`, `8dd5d649`, `84b235aa`, `1a71e82f`, `6d4d9af1`, `075bea78`, `fa58dd92`.
