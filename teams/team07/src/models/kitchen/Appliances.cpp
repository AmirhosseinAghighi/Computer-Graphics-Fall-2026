#include "models/Models.h"

namespace team07::hq {

// A two-group lever machine: polished body, cup rail, drip tray, steam wands. Front is +z.
void espressoMachine(Mesh& m) {
    const Paint steel = Paint(V{.78f, .80f, .81f}, mat::brushed, .8f).shine(), enamel = Paint(V{.10f, .36f, .29f}).shine();
    for (float x : {-.30f, .30f})
        for (float z : {-.17f, .17f}) m.tube({x, 0, z}, {x, .045f, z}, .018f, .022f, kBlackMetal, 8);
    m.bevel({0, .075f, .015f}, {.74f, .06f, .46f}, .014f, steel);
    m.bevel({0, .27f, -.115f}, {.72f, .34f, .22f}, .020f, enamel);
    m.bevel({0, .455f, -.015f}, {.76f, .075f, .44f}, .030f, steel, All);
    for (float s : {-1.f, 1.f}) m.bevel({s * .368f, .27f, .0f}, {.022f, .40f, .42f}, .010f, enamel);
    // Work light under the hood.
    m.box({0, .414f, .13f}, {.56f, .006f, .012f}, Paint(V{1.f, .88f, .66f}).lit(1.7f), Bottom | South);
    m.strip({-.28f, .408f, .13f}, {.56f, 0, 0}, {0, 0, .02f}, 26.f, Lamps);
    m.box({0, .107f, .09f}, {.66f, .008f, .26f}, Paint(V{.8f}, mat::perforated, .5f));
    m.path({{-.34f, .52f, .18f}, {-.34f, .555f, .18f}, {.34f, .555f, .18f}, {.34f, .52f, .18f}}, .006f, kChrome, 5);
    m.path({{-.34f, .52f, -.20f}, {-.34f, .555f, -.20f}, {.34f, .555f, -.20f}, {.34f, .52f, -.20f}}, .006f, kChrome, 5);
    for (float s : {-1.f, 1.f}) {
        const float x = s * .16f;
        m.lathe({x, .315f, .085f}, {{.022f, -.030f}, {.042f, -.022f}, {.045f, .02f}, {.034f, .05f}, {.030f, .10f}}, kChrome, 12);
        m.tube({x, .288f, .10f}, {x, .272f, .27f}, .012f, .017f, Paint(V{.20f, .12f, .07f}), 8, true);
        m.tube({x - .014f, .285f, .085f}, {x - .014f, .258f, .090f}, .005f, .004f, kChrome, 6);
        m.tube({x + .014f, .285f, .085f}, {x + .014f, .258f, .090f}, .005f, .004f, kChrome, 6);
        m.curve({{s * .30f, .41f, .14f}, {s * .315f, .36f, .20f}, {s * .305f, .24f, .205f}, {s * .285f, .15f, .22f}}, 3, .006f, kChrome, 6);
        m.tube({s * .30f, .425f, .19f}, {s * .30f, .425f, .225f}, .020f, .022f, Paint(kBlack), 9, true);
    }
    m.tube({0, .425f, .198f}, {0, .425f, .212f}, .030f, .030f, kChrome, 14, true);
    m.tube({0, .425f, .2125f}, {0, .425f, .213f}, .024f, .024f, Paint(V{.92f}), 14, true);
    m.display(Show::Espresso, {.055f, .407f, .2105f}, {.12f, 0, 0}, {0, .036f, 0});
    for (int i = 0; i < 9; ++i) {
        const auto cup = m.at({-.29f + i * .072f, .493f, (i % 2) * .10f - .08f}, i * 40.f);
        m.lathe({0, 0, 0}, {{.020f, 0}, {.030f, .012f}, {.033f, .045f}, {.030f, .045f}, {.026f, .015f}, {0, .012f}}, Paint(kIvory * 1.05f), 9);
    }
}

void coffeeGrinder(Mesh& m) {
    m.bevel({0, .14f, 0}, {.16f, .27f, .20f}, .016f, kBlackMetal);
    m.lathe({0, .275f, 0}, {{.035f, 0}, {.050f, .02f}, {.082f, .12f}, {.082f, .17f}, {.070f, .185f}, {0, .19f}}, Paint(V{.30f, .19f, .12f}).shine(), 12);
    m.box({0, .10f, .11f}, {.09f, .02f, .05f}, kChrome);
    m.tube({0, .19f, .10f}, {0, .16f, .125f}, .022f, .016f, kChrome, 8);
    m.led({.045f, .22f, .1005f}, {.006f, 0, 0}, {0, .006f, 0}, {.3f, .9f, 1.f});
}

// The smart fridge Jian-Yang jailbroke. Front is +z.
void refrigerator(Mesh& m, V s) {
    const Paint steel = Paint(V{.62f, .64f, .65f}, mat::brushed, 1.2f).shine();
    m.box({0, s.y / 2 + .02f, -.03f}, {s.x, s.y - .04f, s.z - .06f}, steel.tinted(V{.8f}), Sides | Top);
    m.bevel({0, s.y * .66f + .01f, s.z / 2 - .035f}, {s.x - .008f, s.y * .66f - .03f, .06f}, .014f, steel);
    m.bevel({0, s.y * .165f + .015f, s.z / 2 - .035f}, {s.x - .008f, s.y * .33f - .04f, .06f}, .014f, steel);
    m.tube({-s.x / 2 + .07f, s.y * .42f, s.z / 2 + .035f}, {-s.x / 2 + .07f, s.y * .90f, s.z / 2 + .035f}, .011f, .011f, kChrome, 7, true, true);
    m.tube({-s.x / 2 + .14f, s.y * .285f, s.z / 2 + .035f}, {s.x / 2 - .14f, s.y * .285f, s.z / 2 + .035f}, .011f, .011f, kChrome, 7, true, true);
    m.quad({-.20f, .86f, s.z / 2 - .0040f}, {.27f, 0, 0}, {0, .54f, 0}, Paint(V{.95f}, mat::fridge));
    m.bevel({.18f, 1.40f, s.z / 2 - .003f}, {.24f, .30f, .012f}, .004f, Paint(kBlack));
    m.display(Show::Fridge, {.075f, 1.265f, s.z / 2 + .0045f}, {.21f, 0, 0}, {0, .27f, 0});
}

void microwave(Mesh& m) {
    m.bevel({0, .14f, 0}, {.48f, .27f, .34f}, .012f, Paint(V{.14f, .145f, .15f}).shine());
    m.quad({-.215f, .035f, .1705f}, {.30f, 0, 0}, {0, .21f, 0}, Paint(V{.05f}, mat::perforated));
    m.tube({.095f, .05f, .195f}, {.095f, .23f, .195f}, .008f, .008f, kChrome, 6, true, true);
    m.display(Show::Clock, {.12f, .185f, .1712f}, {.10f, 0, 0}, {0, .035f, 0}, 1);
    for (int i = 0; i < 9; ++i) m.box({.135f + (i % 3) * .034f, .06f + (i / 3) * .036f, .171f}, {.024f, .024f, .004f}, Paint(V{.42f}), South);
}

// Clear drums on a chrome stand: loops, flakes, and something green.
void cerealDispensers(Mesh& m) {
    const std::array<V, 3> fill{V{.85f, .55f, .20f}, V{.62f, .34f, .16f}, V{.45f, .66f, .28f}};
    m.slab({0, .010f, 0}, .52f, .20f, .02f, .02f, kBlackMetal, kBlackMetal, 2);
    for (int i = 0; i < 3; ++i) {
        const float x = (i - 1) * .17f;
        m.box({x, .11f, -.07f}, {.03f, .20f, .02f}, kChrome, Sides);
        m.lathe({x, .20f, 0}, {{.028f, -.03f}, {.045f, .0f}, {.072f, .03f}, {.072f, .17f}}, Paint(fill[i], mat::fabric), 12);
        m.lathe({x, .20f, 0}, {{.072f, .17f}, {.072f, .23f}, {.060f, .245f}, {0, .25f}}, Paint(V{.72f, .77f, .77f}).shine(), 12);
        m.tube({x, .175f, .045f}, {x, .175f, .075f}, .018f, .018f, Paint(kBlack), 8, true);
        m.lathe({x, .02f, .01f}, {{.030f, 0}, {.052f, .035f}, {.049f, .035f}, {.0f, .012f}}, Paint(kIvory), 10);
    }
}

void paperTowels(Mesh& m) {
    m.lathe({0, 0, 0}, {{.075f, 0}, {.075f, .012f}, {.010f, .016f}, {.008f, .33f}, {.014f, .345f}, {0, .355f}}, kBlackMetal, 12);
    m.lathe({0, .018f, 0}, {{.058f, 0}, {.058f, .26f}, {.018f, .26f}}, Paint(V{.95f, .95f, .92f}, mat::fabric), 14);
    m.surface(1, 3, [](float u, float v) { return V{.058f + .012f * std::sin(v * 3), .278f - v * .20f, -.01f + u * .0f - .07f * u}; }, Paint(V{.97f}));
}

}  // namespace team07::hq
