#include "models/Models.h"

namespace team07::hq {

void mug(Mesh& m, V glaze, bool coffee) {
    const Paint ceramic = Paint(glaze).shine();
    if (m.coarse()) return m.box({0, .045f, 0}, {.068f, .09f, .068f}, ceramic);
    m.lathe({0, 0, 0}, {{.032f, 0}, {.038f, .006f}, {.039f, .088f}, {.036f, .090f}, {.034f, .086f}, {.034f, coffee ? .074f : .012f}}, ceramic, 11);
    m.tube({0, coffee ? .073f : .011f, 0}, {0, coffee ? .074f : .012f, 0}, .034f, .034f, Paint(coffee ? V{.13f, .065f, .03f} : glaze * .7f), 11, true);
    if (!m.lean()) m.path({{.037f, .072f, 0}, {.060f, .068f, 0}, {.065f, .045f, 0}, {.055f, .024f, 0}, {.036f, .020f, 0}}, .0055f, ceramic, 5);
}

void bottle(Mesh& m, V glass, float h, float r, const Region* label) {
    if (m.coarse()) return m.lathe({0, 0, 0}, {{r, 0}, {r, h * .60f}, {r * .32f, h * .78f}, {r * .32f, h}}, Paint(glass).shine(), 5);
    m.lathe({0, 0, 0}, {{r * .92f, 0}, {r, .01f}, {r, h * .58f}, {r * .80f, h * .68f}, {r * .34f, h * .78f}, {r * .30f, h * .95f}}, Paint(glass).shine(), 11);
    if (!m.lean()) m.tube({0, h * .93f, 0}, {0, h, 0}, r * .38f, r * .38f, Paint(V{.72f, .55f, .30f}).shine(), 9, true);
    if (label)
        m.surface(6, 1, [&](float u, float v) {
            const float a = (u - .5f) * 2.3f;
            return V{r * 1.015f * std::sin(a), h * (.14f + .34f * v), r * 1.015f * std::cos(a)};
        }, print(*label));
}

void snackBox(Mesh& m, int brand, V s) {
    const Region all = mat::snacks;
    static std::array<Region, 8> fronts;
    fronts[brand] = {all.origin + glm::vec2{all.span.x * (brand + .015f) / 8, 0}, {all.span.x * .97f / 8, all.span.y}, all.tone};
    const std::array<V, 8> sides{V{.84f, .32f, .18f}, V{.14f, .52f, .42f}, V{.77f, .62f, .26f}, V{.27f, .36f, .59f}, V{.89f, .77f, .36f}, V{.36f, .23f, .17f}, V{.59f, .69f, .47f}, V{.22f, .24f, .27f}};
    m.box({0, s.y / 2, 0}, s, Paint(sides[brand]), North | East | West | Top);
    m.quad({-s.x / 2, 0, s.z / 2}, {s.x, 0, 0}, {0, s.y, 0}, Paint(V{1.f}, fronts[brand]));
}

void fruitBowl(Mesh& m) {
    m.lathe({0, 0, 0}, {{.05f, 0}, {.06f, .008f}, {.13f, .05f}, {.155f, .085f}, {.150f, .087f}, {.12f, .055f}, {0, .02f}}, kOak.tinted(V{.8f}), 14);
    const std::array<V, 3> fruit{V{.72f, .14f, .08f}, V{.90f, .48f, .06f}, V{.45f, .62f, .12f}};
    for (int i = 0; i < 6; ++i) {
        const float a = i * 1.19f;
        m.puff({i == 5 ? 0.f : .066f * std::cos(a), i == 5 ? .118f : .075f, i == 5 ? 0.f : .066f * std::sin(a)}, V{.076f}, Paint(fruit[i % 3]).shine(), .95f, 9, 6);
    }
}

void takeaway(Mesh& m) {
    // Last night's dinner.
    m.box({0, .004f, 0}, {.30f, .008f, .22f}, Paint(V{.80f, .72f, .56f}));
    m.box({-.055f, .034f, 0}, {.15f, .055f, .15f}, Paint(V{.86f, .80f, .66f}), Sides);
    m.box({-.055f, .010f, 0}, {.14f, .006f, .14f}, Paint(V{.70f, .62f, .46f}));
    {
        const auto lid = m.at({-.055f, .062f, -.075f}, 0, -112);
        m.box({0, .015f, .075f}, {.15f, .04f, .15f}, Paint(V{.88f, .82f, .68f}), All);
    }
    m.lathe({-.055f, .014f, 0}, {{.048f, 0}, {.052f, .014f}, {.056f, .017f}, {.056f, .026f}, {.058f, .030f}, {.052f, .034f}, {.050f, .044f}, {.030f, .060f}, {0, .064f}},
            Paint(V{.74f, .43f, .17f}), 12);
    for (int i = 0; i < 9; ++i) {
        const auto fry = m.at({.075f + (i % 3) * .018f, .014f + (i % 2) * .006f, -.05f + (i / 3) * .035f}, i * 47.f);
        m.box({0, 0, 0}, {.055f, .009f, .009f}, Paint(V{.92f, .70f, .28f}));
    }
}

void beverageCan(Mesh& m, V color) {
    if (m.coarse()) return m.box({0, .058f, 0}, {.056f, .116f, .056f}, Paint(color).shine());
    m.lathe({0, 0, 0}, {{.026f, 0}, {.032f, .008f}, {.032f, .108f}, {.027f, .118f}}, Paint(color).shine(), 10);
    m.tube({0, .114f, 0}, {0, .115f, 0}, .027f, .027f, kChrome, 10, true);
    m.lathe({0, .045f, 0}, {{.0325f, 0}, {.0325f, .030f}}, Paint(V{.93f}).shine(), 10);
}

// Neon tubing on a ribbed backing, wired to the shelf rail. Origin at the centre, facing +z.
void eatSign(Mesh& m) {
    for (int i = 0; i < 5; ++i) m.box({0, -.145f + i * .072f, 0}, {.92f, .052f, .035f}, Paint(V{.13f, .055f, .05f}).shine(), All);
    const Paint red = Paint(V{1.f, .23f, .10f}).lit(2.f), core = Paint(V{1.f, .80f, .62f}).lit(2.f);
    const auto stroke = [&](std::vector<V> p) {
        m.path(p, .0125f, red, 6);
        for (V& q : p) q.z += .009f;
        m.path(p, .0055f, core, 4);
    };
    constexpr float z = .045f, h = .115f;
    stroke({{-.19f, h, z}, {-.36f, h, z}, {-.36f, -h, z}, {-.19f, -h, z}});
    stroke({{-.36f, 0, z}, {-.21f, 0, z}});
    stroke({{-.105f, -h, z}, {-.005f, h, z}, {.095f, -h, z}});
    stroke({{-.070f, -.035f, z}, {.060f, -.035f, z}});
    stroke({{.17f, h, z}, {.37f, h, z}});
    stroke({{.27f, h, z}, {.27f, -h, z}});
    m.curve({{-.40f, .10f, .01f}, {-.48f, .02f, .02f}, {-.47f, -.18f, .01f}, {-.44f, -.34f, .0f}}, 4, .005f, Paint(kBlack), 4);
}

}  // namespace team07::hq
