# Screenshots

Capture only synthetic demo or probe windows, not the desktop or a personal application.

At a real Windows desktop scale of 150%, use the 150% fallback described in the README. From WSL, after building the probes, the demo saves the Cairo image directly without desktop contents:

```sh
source tests/env.sh
GDK_BACKEND=wayland GDK_FRACTIONAL_SCALE=1.5 GTK_PROBE_HOLD_MS=3000 \
  "$probes/demo" 1.5 screenshots/gtk3-150-buffer.png
```

This PNG records the application buffer, not the Windows compositor output. For physical end-to-end screenshots, crop the entire synthetic demo window while fully visible, verify the host and override scales match, and label the measured DPI. The numerical 150% WSLg verification already appears in [validation](../docs/validation.md). No screenshot is included until a clean synthetic capture is reviewed.
