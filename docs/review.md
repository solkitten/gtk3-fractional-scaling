# Toolkit review and corrections

## Corrected

1. **Pre-realization scale mismatch.** A widget without a GdkWindow formerly reported 1 until realized at 1.5. A 24-pixel bitmap occupied 24 DIPs during initial layout and 16 afterwards. The explicit fallback is now available from the Wayland root, and wxGTK queries window/toplevel/root before realization. Tested 1.5 both before and after realization.
2. **Fractional scale transition without changed integer scale or logical size.** The GTK window now privately tracks exact scale and respects the initial xdg configure gate. Widget resources are invalidated even if the integer scale and logical size remain constant. GtkGLArea also independently compares backing framebuffer dimensions before attaching. The controlled dynamic GL test verifies allocation changes without a logical-size change; native compositor protocol events have not yet been exercised.
3. **Legacy image scale=0.** The old API keeps the integer scale for caller-supplied physical dimensions; a 100×40 legacy image stays 100×40 logical at integer 1, rather than silently becoming 66.667×26.667.
4. **Odd fractional Cairo dimensions.** Temporary similar/image surfaces round up to cover the full logical rectangle. The 101×41 case at 1.5 uses 152×62 physical pixels rather than truncating to 151×61.
5. **Theme icon density.** Theme icon-name/GIcon lookups can request the next whole density while preserving logical dimensions and explicit user pixbufs.

Earlier checks also established correct ownership of custom viewports, oversize SHM allocation rejection, old X11 fallback, opening/hiding/reopening windows and creating transients. The regression sources are in tests/.

See [validation](validation.md) for what was actually tested and remaining verification boundaries.
