# Validation and limits

Test environment: WSLg 1.0.79, Wayland viewporter present, fractional-scale manager absent. Weston scale 1, client scale 1.50; host Windows monitor fixed at 150% (144 DPI). GTK3 and wxGTK3 were privately built; all changes are toolkit patches, and no system libraries were replaced.

## Physical-resolution and logical-geometry matrix

| Explicit render scale | GTK logical window | GTK SHM/Cairo physical buffer | wx bitmap for logical 100×40 | Windows client rectangle |
|---|---|---|---|---|
| 100% | 400×300 | 400×300 | 100×40 | 600×450 |
| 125% | 400×300 | 500×375 | 125×50 | 600×450 |
| 150% | 400×300 | 600×450 | 150×60 | 600×450 |
| 175% | 400×300 | 700×525 | 175×70 | 600×450 |
| 200% | 400×300 | 800×600 | 200×80 | 600×450 |

The synthetic GTK white ruler is 100×40 logical at (20,20). A DPI-aware Win32 capture measured an exact 150×60 white rectangle at physical offset (30,30), 9,000 white pixels, on all five overrides. With the override matching the actual monitor at 150%, the physical application buffer and presentation were both 600×450: direct 1:1 physical resolution, not an integer-resolution buffer downsample. The other four override values deliberately differ from the host, so WSLg necessarily resamples those frames. Do not present this as an end-to-end test at five different Windows system DPI settings.

Client-targeted test clicks at physical (60,45) reached GTK as (40,30) within one logical pixel in all five cases. wx's native label/button/menu allocations remained constant at 145×18, 100×32 and 400×26 logical across the five overrides. Each wx backing bitmap had the expected physical dimensions and the magenta ruler was 150×60 in the physical capture, except one 150×59 saturated-pixel result at 150% (the source bitmap was 150×60).

[Sanitized GTK matrix output](v4-ruler-results.txt) · [Sanitized wx matrix output](v4-wx-results.txt)

The recorded CPU raster probe drew 40 frames, 640×360 logical and 20 text rows, in approximately 0.757 / 0.828 / 0.880 / 0.941 / 1.055 ms per frame at the five overrides. These are exploratory microbenchmark readings from the original synthetic probe (display text has since been generalized), not a portable performance claim or end-to-end latency benchmark.

## Independent checks

- Before/after realization: wx exact scale 1.5 on both sides; a 24-pixel icon uses 16 logical pixels.
- GTK temporary surfaces in similar and explicit image modes: logical 101×41 at 1.5 occupies 152×62 physical.
- Existing implicit integer image API still yields a 100×40 logical image at integer scale 1.
- Controlled dynamic GLArea scale-query test: logical allocation 352×200 stays unchanged while actual renderbuffer dimensions update from 528×300 (1.5) to 616×350 (1.75) to 440×250 (1.25); D3D12 on a supported adapter, no framebuffer-size failures. The query interposition deliberately tests allocation behavior rather than compositor events.
- Stock GTK3 X11 runtime symbol resolution and wx probe passed without loading the patched library (integer scale 1).
- Both pinned toolkit patch files passed clean-source applicability checks.

## Not yet verified

- Actual native compositor fractional preferred-scale callbacks and configure ordering, popups, dynamic mixed-DPI monitor changes. WSLg cannot expose this path; the dynamic GL test is only a controlled query test.
- Physical 1:1 presentation at actual Windows desktop DPI 100%, 125%, 175% and 200%; test after changing the system DPI in a controlled environment rather than inferring them from process-local override values.
- General Linux distribution coverage, individual toolkit widgets beyond the probes, GPU-accelerated fractional compositing/damage optimization, and representative application throughput.
