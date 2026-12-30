#include "models/Models.h"

namespace team07::hq {

// PiperNet's most loyal users. Stands on y = 0, looks along +z.
void rat(Mesh& m) {
    const Paint fur{V{.30f, .27f, .25f}}, skin = Paint(V{.80f, .50f, .46f});
    if (m.coarse()) {
        m.box({0, .035f, -.02f}, {.060f, .055f, .13f}, fur);
        return m.box({0, .038f, .065f}, {.036f, .036f, .06f}, fur);
    }
    m.puff({0, .038f, -.025f}, {.070f, .066f, .135f}, fur, .9f, 9, 5);
    m.puff({0, .045f, .055f}, {.046f, .044f, .075f}, fur.tinted(V{1.15f}), 1.f, 8, 5);
    m.puff({0, .040f, .093f}, V{.011f}, skin, 1.f, 5, 4);
    for (float s : {-1.f, 1.f}) {
        m.puff({s * .019f, .069f, .040f}, {.022f, .024f, .008f}, skin, 1.f, 6, 4);
        m.puff({s * .015f, .054f, .076f}, V{.007f}, Paint(V{.02f}), 1.f, 4, 3);
        for (float z : {-.06f, .025f}) m.box({s * .025f, .006f, z}, {.012f, .012f, .026f}, skin, NoBottom);
    }
    m.curve({{0, .030f, -.088f}, {.018f, .014f, -.125f}, {-.016f, .008f, -.165f}, {.010f, .007f, -.205f}}, 3, .004f, skin, 4);
}

}  // namespace team07::hq
