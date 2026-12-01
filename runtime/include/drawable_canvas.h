#pragma once

#include <cstdint>

struct CanvasSize {
    int width, height;
};
struct PixelAspect {
    int numerator, denominator;
};
struct CanvasMargins {
    int x, y;
};

// Round to the nearest symmetric pair of native pixels. A minimized window
// does not change the last valid plan. The caller supplies its renderer guards.
constexpr CanvasSize solve_drawable_canvas(CanvasSize drawable, CanvasSize native,
                                           PixelAspect pixel, CanvasMargins limit,
                                           CanvasSize previous) {
    if (drawable.width <= 0 || drawable.height <= 0 ||
        pixel.numerator <= 0 || pixel.denominator <= 0)
        return previous;
    const int64_t dx = int64_t(drawable.height) * pixel.numerator;
    const int64_t dy = int64_t(drawable.width) * pixel.denominator;
    const int64_t x = dy * native.height;
    const int64_t y = dx * native.width;
    const int64_t mx = x > y ? ((x - y) / dx + 1) / 2 : 0;
    const int64_t my = y > x ? ((y - x) / dy + 1) / 2 : 0;
    return {native.width + 2 * int(mx > limit.x ? limit.x : mx),
            native.height + 2 * int(my > limit.y ? limit.y : my)};
}
