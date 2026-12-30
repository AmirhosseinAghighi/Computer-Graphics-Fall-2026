#include "models/Models.h"

namespace team07::hq {

// Low modular sofa on a recessed plinth. Faces +z; the back is along -z.
void sofa(Mesh& m, float width, float depth, int seats, V fabric, bool leftArm, bool rightArm) {
    const Paint cloth{fabric, mat::felt}, deep = cloth.tinted(V{.82f});
    m.box({0, .06f, 0}, {width - .12f, .08f, depth - .14f}, Paint(kBlack), Sides);
    m.bevel({0, .185f, 0}, {width, .17f, depth}, .03f, deep);
    const float arm = .17f, left = -width / 2 + (leftArm ? arm : 0), right = width / 2 - (rightArm ? arm : 0), w = (right - left) / seats;
    for (int i = 0; i < seats; ++i) {
        const float x = left + (i + .5f) * w;
        m.puff({x, .345f, .08f}, {w * 1.02f, .19f, depth - .20f}, cloth.tinted(V{1.f + .03f * (i % 2)}), .30f, 14, 6);
        const auto lean = m.at({x, .585f, -depth / 2 + .19f}, 0, -12);
        m.puff({0, 0, 0}, {w * 1.0f, .43f, .22f}, cloth, .34f, 14, 6);
    }
    m.bevel({0, .44f, -depth / 2 + .06f}, {width, .56f, .12f}, .04f, deep);
    if (leftArm) m.bevel({-width / 2 + arm / 2, .36f, .02f}, {arm, .40f, depth - .04f}, .05f, deep);
    if (rightArm) m.bevel({width / 2 - arm / 2, .36f, .02f}, {arm, .40f, depth - .04f}, .05f, deep);
}

// A wire-legged lounge chair with a slung leather shell and a blanket nobody admits owning. Faces +z.
void armchair(Mesh& m, V fabric) {
    const Paint shellPaint{fabric, mat::leather};
    const auto shell = [](float u, float v) {
        const float x = u * 2 - 1;
        const float s = v * 1.9f;
        V p = s < 1 ? V{0, .36f - .05f * std::sin(s * kPi / 2), .34f - s * .52f} : V{0, .31f + (s - 1) * .60f, -.18f - (s - 1) * .20f};
        p.x = x * (.35f + .03f * std::sin(v * kPi));
        p.y += .15f * x * x * (1 - .35f * v);
        p.z += (s > 1 ? .10f : 0.f) * x * x;
        return p;
    };
    m.surface(8, 10, shell, shellPaint);
    m.surface(8, 10, [&](float u, float v) { return shell(1 - u, v) + V{0, -.02f, -.012f}; }, shellPaint.tinted(V{.6f}));
    for (float x : {-1.f, 1.f}) {
        m.path({{x * .30f, .34f, .26f}, {x * .34f, .01f, .32f}, {x * .30f, .30f, 0}, {x * .34f, .01f, -.30f}, {x * .30f, .40f, -.20f}}, .009f, kBlackMetal, 5);
    }
    const Paint knit{V{.80f, .36f, .20f}, mat::fabric};
    m.surface(6, 8, [&](float u, float v) {
        const V p = shell(.12f + .50f * u, .46f + .52f * v);
        return p + V{.02f * std::sin(v * 9), .014f + .008f * std::sin(u * 14 + v * 5), .014f};
    }, knit);
    m.puff({.10f, .46f, -.06f}, {.36f, .30f, .13f}, Paint(V{.88f, .83f, .66f}, mat::fabric), .5f, 12, 6);
}

}  // namespace team07::hq
