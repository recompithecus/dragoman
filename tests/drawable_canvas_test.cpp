#include "drawable_canvas.h"

constexpr CanvasSize native{320, 240};
constexpr CanvasMargins guard{704, 256};
constexpr CanvasSize solve(int w, int h, PixelAspect pixel = {1, 1}) {
    return solve_drawable_canvas({w, h}, native, pixel, guard, native);
}
constexpr bool is(CanvasSize s, int w, int h) {
    return s.width == w && s.height == h;
}

static_assert(is(solve(4, 3), 320, 240));
static_assert(is(solve(16, 9), 426, 240));
static_assert(is(solve(64, 27), 568, 240));
static_assert(is(solve(32, 9), 854, 240));
static_assert(is(solve(31, 27), 320, 278));
static_assert(is(solve(9, 16), 320, 568));
static_assert(is(solve(4, 3, {8, 7}), 320, 274));
static_assert(is(solve(4, 3, {7, 8}), 366, 240));
static_assert(is(solve(320 + 1, 240), 322, 240));
static_assert(is(solve(640 + 1, 480), 320, 240));
static_assert(is(solve(99, 1), 1728, 240));
static_assert(is(solve(1, 99), 320, 752));
static_assert(is(solve_drawable_canvas({0, 0}, native, {1, 1}, guard, {426, 240}), 426, 240));
int main() {}

constexpr bool fits_integer(int dw, int dh, int k, int w, int h, int bx, int by) {
    const auto plan = solve_integer_canvas({dw, dh}, native, {1, 1}, guard);
    return is(plan.size, w, h) && plan.scale_x == k && plan.scale_y == k &&
           dw - w * k == bx && dh - h * k == by;
}
static_assert(fits_integer(2688, 1216, 5, 537, 243, 3, 1));
static_assert(fits_integer(1920, 1080, 4, 480, 270, 0, 0));
static_assert(fits_integer(2448, 1848, 7, 349, 264, 5, 0));
static_assert(fits_integer(1240, 1080, 3, 413, 360, 1, 0));
static_assert(fits_integer(1080, 1920, 3, 360, 640, 0, 0));
static_assert(fits_integer(640, 480, 2, 320, 240, 0, 0));
static_assert(fits_integer(319, 239, 0, 320, 240, 319, 239));
static_assert(fits_integer(320, 1000, 1, 320, 752, 0, 248));
constexpr auto crt = solve_integer_canvas({2688, 1848}, native, {16, 14}, guard);
static_assert(crt.scale_x == 8 && crt.scale_y == 7 && is(crt.size, 336, 264));
