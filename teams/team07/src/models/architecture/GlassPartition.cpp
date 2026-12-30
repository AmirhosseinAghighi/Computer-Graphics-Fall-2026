#include "models/Models.h"

namespace team07::hq {

// Slim black framing for a run of glass along +x. The panes themselves are drawn by the glazing pass.
void glassFrame(Mesh& m, float length, int bays, float top) {
    const Paint frame = Paint(V{.10f, .11f, .115f}).shine();
    for (int i = 0; i <= bays; ++i) {
        const bool post = i == 0 || i == bays;
        m.box({length * i / bays, top / 2, 0}, {post ? .05f : .026f, top, post ? .055f : .05f}, frame, Sides);
    }
    m.box({length / 2, .03f, 0}, {length, .06f, .05f}, frame, Sides | Top);
    m.box({length / 2, top - .025f, 0}, {length, .05f, .055f}, frame, All);
    m.box({length / 2, top - .52f, 0}, {length, .022f, .045f}, frame, All);
    m.box({length / 2, top + .16f, 0}, {length, .32f, .06f}, Paint(V{.80f, .80f, .76f}), Sides | Bottom);
}

// A door leaf hinged at the origin and spanning +x, with pull bar, hinges and floor closer.
void glassDoor(Mesh& m, float width) {
    const Paint frame = Paint(V{.10f, .11f, .115f}).shine();
    constexpr float h = 2.16f;
    for (float x : {.022f, width - .022f}) m.box({x, h / 2 + .012f, 0}, {.044f, h, .04f}, frame, Sides);
    m.box({width / 2, .06f, 0}, {width, .10f, .04f}, frame, Sides | Top);
    m.box({width / 2, h - .01f, 0}, {width, .044f, .04f}, frame, All);
    for (float side : {-1.f, 1.f}) {
        m.path({{width - .10f, .82f, .022f * side}, {width - .10f, .82f, .062f * side}, {width - .10f, 1.36f, .062f * side}, {width - .10f, 1.36f, .022f * side}},
               .011f, kChrome, 6);
    }
    for (float y : {.30f, 1.10f, 1.94f}) m.tube({-.008f, y - .05f, 0}, {-.008f, y + .05f, 0}, .012f, .012f, kChrome, 7, true);
    m.box({.03f, .015f, 0}, {.10f, .03f, .06f}, kChrome);
}

}  // namespace team07::hq
