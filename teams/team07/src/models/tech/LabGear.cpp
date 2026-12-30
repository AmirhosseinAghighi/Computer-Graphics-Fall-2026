#include "models/Models.h"

namespace team07::hq {

// An opened phone-sized board on a static mat with probes clipped on.
void debugBoard(Mesh& m) {
    m.slab({0, .002f, 0}, .52f, .34f, .004f, .015f, Paint(V{.10f, .30f, .36f}, mat::felt), Paint(V{.08f, .22f, .26f}), 2);
    m.slab({-.05f, .016f, 0}, .20f, .13f, .006f, .006f, Paint(V{.05f, .30f, .20f}), Paint(V{.30f, .25f, .10f}), 1);
    for (int i = 0; i < 9; ++i) {
        const float x = -.13f + (i % 5) * .038f, z = -.04f + (i / 5) * .058f + (i % 2) * .012f;
        m.box({x, .024f, z}, {.014f + (i % 3) * .008f, .010f, .012f + (i % 2) * .012f}, i % 4 == 1 ? kChrome : Paint(kBlack));
    }
    m.led({-.135f, .0205f, .045f}, {.003f, 0, 0}, {0, 0, -.003f}, {.2f, 1.f, .4f}, 3.1f, 0);
    m.led({-.12f, .0205f, .045f}, {.003f, 0, 0}, {0, 0, -.003f}, {1.f, .3f, .1f}, 1.7f, .4f);
    m.curve({{-.02f, .025f, -.02f}, {.02f, .09f, -.05f}, {.10f, .05f, -.12f}, {.17f, .02f, -.20f}}, 4, .0025f, Paint(V{.75f, .10f, .08f}), 4);
    m.curve({{-.06f, .025f, -.03f}, {-.02f, .11f, -.07f}, {.09f, .06f, -.15f}, {.20f, .02f, -.21f}}, 4, .0025f, Paint(kBlack), 4);
    // Soldering iron in its coil stand.
    const auto stand = m.at({.19f, .004f, .06f}, 25);
    m.slab({0, .010f, 0}, .10f, .07f, .02f, .01f, kBlackMetal, kBlackMetal, 1);
    std::vector<V> coil;
    for (int i = 0; i <= 24; ++i) coil.push_back({.018f * std::cos(i * .9f), .035f + i * .0032f, .018f * std::sin(i * .9f) - .010f});
    m.path(coil, .0016f, kChrome, 3);
    m.tube({0, .045f, -.005f}, {.0f, .165f, .035f}, .007f, .011f, Paint(V{.92f, .45f, .08f}), 7, true);
}

void oscilloscope(Mesh& m) {
    m.bevel({0, .10f, 0}, {.34f, .19f, .16f}, .012f, Paint(V{.74f, .75f, .72f}));
    m.quad({-.155f, .035f, .0805f}, {.19f, 0, 0}, {0, .135f, 0}, Paint(V{.02f, .05f, .04f}));
    for (int i = 0; i < 6; ++i) m.tube({.065f + (i % 3) * .038f, .075f + (i / 3) * .055f, .079f}, {.065f + (i % 3) * .038f, .075f + (i / 3) * .055f, .095f}, .013f, .011f, kBlackMetal, 8, true);
    for (int i = 0; i < 3; ++i) m.tube({.065f + i * .038f, .030f, .079f}, {.065f + i * .038f, .030f, .092f}, .007f, .007f, kChrome, 6, true);
}

}  // namespace team07::hq
