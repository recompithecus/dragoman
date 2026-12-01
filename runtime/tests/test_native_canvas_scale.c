#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include "native_canvas_scale.h"

static void expect(int dw, int dh, int width, int height, int scale) {
    const PsxIntegerCanvas plan = psx_integer_canvas(dw, dh, 320, 240, 854, 752);
    assert(plan.width == width && plan.height == height && plan.scale == scale);
}

int main(void) {
    expect(2688, 1216, 537, 243, 5);
    expect(1920, 1080, 480, 270, 4);
    expect(2448, 1848, 349, 264, 7);
    expect(1240, 1080, 413, 360, 3);
    expect(1080, 1920, 360, 640, 3);
    expect(640, 480, 320, 240, 2);
    expect(319, 239, 320, 240, 0);
    expect(0, 0, 320, 240, 0);
    expect(7680, 480, 854, 240, 2);
    expect(640, 1920, 320, 752, 2);
    return 0;
}
