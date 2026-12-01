#ifndef PSX_WS_VERTICAL_REVEAL_H
#define PSX_WS_VERTICAL_REVEAL_H

#include <stdint.h>

/* Native 4:3 pixels. Each synthetic band needs a top and a bottom pad. */
static inline int ws_vertical_margin(int w, int h, int native_h, int cap) {
    if (w <= 0 || h <= 0 || native_h <= 0 || cap <= 0) return 0;
    const int64_t d = (int64_t)w * 3;
    const int64_t excess = (int64_t)h * 4 - d;
    if (excess <= 0) return 0;
    const int64_t margin = (excess * native_h + d) / (2 * d);
    return margin < cap ? (int)margin : cap;
}

static inline int ws_vertical_band_offset(int top, int band_height, int margin) {
    return margin * (top >= band_height ? 3 : 1);
}

#endif
