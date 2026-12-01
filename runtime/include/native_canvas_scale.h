#ifndef PSX_NATIVE_CANVAS_SCALE_H
#define PSX_NATIVE_CANVAS_SCALE_H

#include <stdint.h>

/* Whole guest pixels and one whole-number output scale on both axes. Zero
 * scale means that a native frame cannot fit: keep ordinary aspect fit. */
typedef struct PsxIntegerCanvas {
    int width, height, scale;
} PsxIntegerCanvas;

static inline PsxIntegerCanvas psx_integer_canvas(int dw, int dh, int nw, int nh,
                                                   int max_w, int max_h) {
    PsxIntegerCanvas result = {nw, nh, 0};
    if (dw <= 0 || dh <= 0 || nw <= 0 || nh <= 0 || max_w < nw || max_h < nh)
        return result;
    const int kw = dw / nw, kh = dh / nh;
    result.scale = kw < kh ? kw : kh;
    if (!result.scale) return result;
    const int w = dw / result.scale, h = dh / result.scale;
    result.width = w < max_w ? w : max_w;
    result.height = h < max_h ? h : max_h;
    return result;
}

#endif
