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
