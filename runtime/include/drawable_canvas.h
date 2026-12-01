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

struct IntegerCanvas {
    CanvasSize size;
    int scale_x, scale_y;
};

// A pixel aspect of p:q requires a whole p-by-q block (in lowest terms).
// A zero scale means the base frame will not fit; use sharp-fit in that case.
constexpr IntegerCanvas solve_integer_canvas(CanvasSize drawable, CanvasSize native,
                                              PixelAspect pixel, CanvasMargins limit) {
    if (drawable.width <= 0 || drawable.height <= 0 ||
        pixel.numerator <= 0 || pixel.denominator <= 0 ||
        native.width <= 0 || native.height <= 0)
        return {native, 0, 0};
    int p = pixel.numerator, q = pixel.denominator;
    int a = p, b = q;
    while (b) { const int r = a % b; a = b; b = r; }
    p /= a;
    q /= a;
    const int kw = drawable.width / native.width / p;
    const int kh = drawable.height / native.height / q;
    const int k = kw < kh ? kw : kh;
    if (!k) return {native, 0, 0};
    const int w = drawable.width / (k * p), h = drawable.height / (k * q);
    const int max_w = native.width + 2 * limit.x, max_h = native.height + 2 * limit.y;
    return {{w < max_w ? w : max_w, h < max_h ? h : max_h}, k * p, k * q};
}
