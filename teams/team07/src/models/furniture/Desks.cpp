#include "models/Models.h"

namespace team07::hq {

// Shared bench for four: bevelled top, trestle frame, spine tray, felt divider and cable drops.
// The lit top surface itself is a light-mapped plane laid over this slab.
void benchDesk(Mesh& m, float width, float depth, bool dark) {
    const Paint top = dark ? kWalnut : kOak;
    m.slab({0, .722f, 0}, width, depth, .034f, .03f, top, top.tinted(V{.62f}), 2);
    for (float x : {-width / 2 + .16f, width / 2 - .16f}) {
        for (float z : {-depth / 2 + .10f, depth / 2 - .10f}) m.box({x, .352f, z}, {.05f, .704f, .05f}, kBlackMetal, Sides);
        m.box({x, .675f, 0}, {.05f, .05f, depth - .2f}, kBlackMetal, Sides);
        m.box({x, .06f, 0}, {.04f, .04f, depth - .2f}, kBlackMetal, Sides | Top);
    }
    m.box({0, .60f, 0}, {width - .5f, .10f, .22f}, kBlackMetal, Sides);
    // Acoustic divider in two felts.
    for (int i = 0; i < 2; ++i)
        m.bevel({(i ? .25f : -.25f) * width, .905f, 0}, {width / 2 - .03f, .33f, .028f}, .008f, Paint(i == dark ? kGreen * 1.05f : V{.42f, .46f, .45f}, mat::felt, .9f));
    for (float x : {-width / 2 + .07f, 0.f, width / 2 - .07f}) m.box({x, .755f, 0}, {.03f, .04f, .06f}, kBlackMetal);
    for (float x : {-.62f, .58f}) m.curve({{x, .56f, .03f}, {x + .03f, .34f, .07f}, {x - .02f, .12f, .02f}, {x + .05f, .008f, .10f}}, 3, .008f, Paint(kBlack), 4);
    m.slab({0, .010f, .10f}, .34f, .10f, .02f, .02f, Paint(kIvory), Paint(kIvory * .8f), 1);
}

void standingDesk(Mesh& m, float width, float depth, float height) {
    m.slab({0, height - .017f, 0}, width, depth, .034f, .04f, kBirch, kBirch.tinted(V{.62f}), 2);
    for (float x : {-width / 2 + .22f, width / 2 - .22f}) {
        m.box({x, .012f, 0}, {.07f, .024f, depth - .06f}, kBlackMetal);
        m.box({x, height * .30f, 0}, {.075f, height * .56f, .055f}, kBlackMetal, Sides | Top);
        m.box({x, height * .75f, 0}, {.055f, height * .42f, .038f}, kChrome, Sides);
    }
    m.box({0, height - .06f, 0}, {width - .40f, .04f, .05f}, kBlackMetal, Sides);
    m.bevel({width / 2 - .20f, height - .045f, depth / 2 - .02f}, {.12f, .022f, .03f}, .005f, Paint(kBlack), All);
    m.led({width / 2 - .20f, height - .045f, depth / 2 - .0045f}, {.022f, 0, 0}, {0, .005f, 0}, {.5f, .9f, 1.f});
}

void drawerPedestal(Mesh& m) {
    m.bevel({0, .29f, 0}, {.38f, .52f, .50f}, .012f, Paint(V{.80f, .81f, .79f}));
    for (int i = 0; i < 3; ++i) {
        const float y = .13f + i * .165f;
        m.bevel({0, y, .253f}, {.362f, .155f, .014f}, .004f, Paint(V{.88f, .88f, .85f}));
        m.box({0, y + .045f, .264f}, {.12f, .010f, .012f}, kBlackMetal, All);
    }
    for (float x : {-.14f, .14f})
        for (float z : {-.19f, .19f}) m.tube({x - .012f, .02f, z}, {x + .012f, .02f, z}, .020f, .020f, Paint(kBlack), 6, true, true);
}

// A waterfall-edged table on splayed legs with a flush cable hatch.
void conferenceTable(Mesh& m, V size) {
    m.slab({0, size.y - .026f, 0}, size.x, size.z, .052f, .16f, kWalnut, kWalnut.tinted(V{.75f}), 4);
    m.slab({0, size.y - .062f, 0}, size.x - .10f, size.z - .10f, .02f, .12f, Paint(kBlack), kBlackMetal, 3);
    for (float x : {-1.f, 1.f})
        for (float z : {-1.f, 1.f}) m.tube({x * (size.x / 2 - .10f), 0, z * (size.z / 2 - .22f)}, {x * (size.x / 2 - .24f), size.y - .07f, z * (size.z / 2 - .42f)}, .022f, .036f, kBlackMetal, 8);
    m.box({0, size.y - .11f, 0}, {.08f, .06f, size.z - .9f}, kBlackMetal, Sides);
    m.slab({0, size.y + .002f, .34f}, .13f, .30f, .006f, .02f, kChrome, kChrome, 2);
    m.box({0, size.y + .0055f, .34f}, {.09f, .002f, .24f}, Paint(kBlack));
    for (int i = 0; i < 3; ++i) m.box({0, size.y + .007f, .26f + i * .08f}, {.05f, .002f, .035f}, Paint(V{.75f}));
    m.curve({{.02f, size.y + .008f, .30f}, {.12f, size.y + .012f, .18f}, {.24f, size.y + .006f, .10f}, {.33f, size.y + .006f, -.05f}}, 4, .004f, Paint(kBlack), 4);
}

// Richard's desk: a grown-up walnut executive top on slightly wrong hairpin legs.
void executiveDesk(Mesh& m, V size) {
    m.slab({0, size.y - .02f, 0}, size.x, size.z, .04f, .05f, kWalnut, kWalnut.tinted(V{.7f}), 3);
    m.bevel({size.x / 2 - .24f, size.y - .13f, 0}, {.42f, .16f, size.z - .12f}, .008f, kWalnut.tinted(V{.85f}), All);
    m.box({size.x / 2 - .24f, size.y - .13f, size.z / 2 - .055f}, {.14f, .012f, .012f}, kChrome, All);
    for (float x : {-1.f, 1.f})
        for (float z : {-1.f, 1.f}) {
            const V foot{x * (size.x / 2 - .07f), 0, z * (size.z / 2 - .07f)};
            m.path({{x * (size.x / 2 - .22f), size.y - .04f, z * (size.z / 2 - .06f)}, foot + V{-.012f * x, .01f, 0}, foot + V{0, .01f, -.012f * z}, {x * (size.x / 2 - .06f), size.y - .04f, z * (size.z / 2 - .22f)}},
                   .008f, kBlackMetal, 5);
        }
}

void sideboard(Mesh& m, V s) {
    m.bevel({0, s.y / 2 + .05f, 0}, {s.x, s.y - .10f, s.z}, .010f, kWalnut);
    for (int i = 0; i < 3; ++i) {
        const float w = s.x / 3, x = (i - 1) * w;
        m.bevel({x, s.y / 2 + .05f, s.z / 2 + .008f}, {w - .012f, s.y - .13f, .016f}, .004f, i == 1 ? Paint(V{.80f, .82f, .78f}) : kWalnut.tinted(V{1.12f}));
        m.tube({x + (i == 2 ? -.2f : .2f), s.y * .62f, s.z / 2 + .016f}, {x + (i == 2 ? -.2f : .2f), s.y * .62f, s.z / 2 + .034f}, .012f, .012f, kChrome, 8, true);
    }
    for (float x : {-s.x / 2 + .12f, s.x / 2 - .12f})
        for (float z : {-s.z / 2 + .06f, s.z / 2 - .06f}) m.tube({x, 0, z}, {x, .11f, z}, .010f, .016f, kBlackMetal, 6);
}

void coffeeTable(Mesh& m, float width, float depth) {
    m.slab({0, .365f, 0}, width, depth, .030f, depth * .48f, kWalnut.tinted(V{1.2f}), kWalnut.tinted(V{.8f}), 5);
    m.slab({.06f, .165f, 0}, width * .66f, depth * .62f, .016f, depth * .30f, kBlackMetal, kBlackMetal, 4);
    for (float x : {-1.f, 1.f})
        for (float z : {-1.f, 1.f}) m.tube({x * width * .36f, 0, z * depth * .32f}, {x * width * .27f, .35f, z * depth * .24f}, .009f, .013f, kBlackMetal, 6);
}

// Dark top, folded undercarriage, sagging net, two paddles waiting for the next grudge match.
void pingPongTable(Mesh& m, V s) {
    const Paint top{V{.05f, .22f, .24f}}, line{V{.88f, .90f, .88f}};
    for (float side : {-1.f, 1.f}) {
        const float w = s.x / 2 - .006f, x = side * (w / 2 + .006f);
        m.box({x, s.y - .012f, 0}, {w, .024f, s.z}, top, Sides | Top);
        for (float z : {-s.z / 2 + .010f, 0.f, s.z / 2 - .010f}) m.quad({x - w / 2, s.y + .001f, z + (z == 0 ? .003f : .010f)}, {w, 0, 0}, {0, 0, z == 0 ? -.006f : -.02f}, line);
        m.quad({side * (s.x / 2 - .010f) - .010f, s.y + .0012f, s.z / 2}, {.02f, 0, 0}, {0, 0, -s.z}, line);
        for (float z : {-1.f, 1.f}) {
            m.box({side * s.x * .34f, s.y / 2 - .012f, z * s.z * .38f}, {.04f, s.y - .024f, .04f}, kBlackMetal, Sides);
            m.tube({side * s.x * .34f - .014f, .03f, z * s.z * .38f}, {side * s.x * .34f + .014f, .03f, z * s.z * .38f}, .03f, .03f, Paint(kBlack), 7, true, true);
        }
        m.box({side * s.x * .34f, .20f, 0}, {.03f, .03f, s.z * .74f}, kBlackMetal, Sides);
        m.tube({0, s.y - .03f, side * (s.z / 2 + .06f)}, {0, s.y + .155f, side * (s.z / 2 + .06f)}, .008f, .008f, kBlackMetal, 5, true);
    }
    if (m.coarse()) m.quad({0, s.y + .01f, -s.z / 2}, {0, 0, s.z}, {0, .14f, 0}, Paint(V{.30f}));
    for (int i = 0; i < 6 && !m.coarse(); ++i) {
        const float a = -s.z / 2 - .06f + i * (s.z + .12f) / 6, w = (s.z + .12f) / 6;
        const auto sag = [&](float z) { return .147f - .008f * std::cos(z / s.z * kPi); };
        for (int k = 0; k < 4; ++k) m.quad({0, s.y + .012f + k * .032f, a}, {0, 0, w}, {0, .003f, 0}, Paint(V{.10f}));
        m.quad({.001f, s.y + sag(a) - .014f, a}, {0, sag(a + w) - sag(a), w}, {0, .016f, 0}, line);
        for (int k = 0; k < 5; ++k) m.quad({0, s.y + .01f, a + k * w / 5}, {0, 0, .003f}, {0, .13f, 0}, Paint(V{.10f}));
    }
    int n = 0;
    for (const auto& [x, z, yaw] : {std::array{-.82f, .30f, 30.f}, std::array{.88f, -.26f, 205.f}}) {
        const auto paddle = m.at({x, s.y + .008f, z}, yaw);
        std::vector<V> blade;
        for (int i = 11; i >= 0; --i) blade.push_back({.075f * std::cos(kPi * i / 6), .006f, .080f * std::sin(kPi * i / 6)});
        m.polygon(blade, Paint(n++ ? V{.10f} : V{.62f, .07f, .06f}));
        m.box({0, .004f, .115f}, {.026f, .016f, .10f}, kBirch);
    }
}

// A museum case for the company's hardware past.
void displayCase(Mesh& m, V s) {
    m.bevel({0, .24f, 0}, {s.x, .48f, s.z}, .012f, Paint(V{.16f, .19f, .19f}));
    m.box({0, .485f, 0}, {s.x - .04f, .012f, s.z - .04f}, Paint(V{.88f, .87f, .82f}));
    for (float x : {-1.f, 1.f})
        for (float z : {-1.f, 1.f}) m.box({x * (s.x / 2 - .010f), (s.y + .48f) / 2, z * (s.z / 2 - .010f)}, {.014f, s.y - .48f, .014f}, kBlackMetal, Sides);
    // An open top frame, so the exhibits can be read standing up. The light hides in its back rail.
    for (float z : {-1.f, 1.f}) m.box({0, s.y, z * (s.z / 2 - .010f)}, {s.x, .022f, .020f}, kBlackMetal, All);
    for (float x : {-1.f, 1.f}) m.box({x * (s.x / 2 - .010f), s.y, 0}, {.020f, .022f, s.z}, kBlackMetal, All);
    m.box({0, s.y - .014f, -s.z / 2 + .026f}, {s.x - .06f, .008f, .012f}, Paint(V{1.f, .90f, .72f}).lit(1.5f), Bottom | South);
    m.lamp({0, s.y - .04f, -s.z / 2 + .07f}, .30f, Lamps, {0, -1, .5f});
}

}  // namespace team07::hq
