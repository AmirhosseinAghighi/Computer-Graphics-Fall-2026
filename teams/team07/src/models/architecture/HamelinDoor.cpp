#include "models/Models.h"

namespace team07::hq {

// The orange door in its timber surround, and a hanging sign.
void hamelinDoor(Mesh& m) {
    const Paint timber = kWalnut.tinted(V{.62f, .55f, .50f});
    for (int i = 0; i < 2; ++i) {
        const float x = i ? .63f : -.63f;
        for (int k = 0; k < 3; ++k) m.bevel({x, .39f + k * .78f, .05f}, {.22f, .76f, .10f}, .008f, timber);
    }
    m.bevel({0, 2.40f, .055f}, {1.52f, .16f, .13f}, .010f, timber, All);
    m.box({0, 2.50f, .075f}, {1.60f, .05f, .18f}, timber, All);
    const Paint orange{V{.93f, .40f, .22f}};
    m.box({0, 1.16f, .030f}, {1.00f, 2.32f, .05f}, orange, Sides);
    for (float y : {.62f, 1.72f}) {
        const float h = y < 1 ? .86f : .82f;
        for (float x : {-.36f, .36f}) m.box({x, y, .060f}, {.018f, h, .012f}, orange.tinted(V{.78f}), Sides);
        for (float dy : {-h / 2, h / 2}) m.box({0, y + dy, .060f}, {.72f, .018f, .012f}, orange.tinted(V{.86f}), All);
    }
    m.tube({.42f, 1.02f, .055f}, {.42f, 1.02f, .095f}, .018f, .018f, kChrome, 8);
    m.tube({.42f, 1.02f, .095f}, {.30f, 1.02f, .095f}, .010f, .010f, kChrome, 6, true);
    m.bevel({.42f, 1.17f, .062f}, {.052f, .09f, .016f}, .006f, kBlackMetal);
    m.led({.42f, 1.18f, .0715f}, {.006f, 0, 0}, {0, .006f, 0}, {1.f, .18f, .10f}, 0, 0);
    m.quad({-.13f, 1.50f, .058f}, {.26f, 0, 0}, {0, .26f, 0}, print(art::hazard));
    // Hanging sign beside the frame on a wrought bracket.
    {
        const auto sign = m.at({1.02f, 2.06f, .20f}, -24);
        m.bevel({0, 0, 0}, {.58f, .30f, .030f}, .006f, timber, All);
        m.quad({-.275f, -.135f, .0155f}, {.55f, 0, 0}, {0, .27f, 0}, print(art::hamelin));
        for (float x : {-.2f, .2f}) m.tube({x, .15f, 0}, {x, .25f, 0}, .004f, .004f, kBlack, 4);
        m.tube({-.32f, .25f, 0}, {.30f, .25f, 0}, .010f, .010f, kBlackMetal, 6, true, true);
    }
    // Illuminated exit sign above the header.
    m.bevel({0, 2.72f, .07f}, {.34f, .17f, .05f}, .008f, kBlackMetal, All);
    m.quad({-.155f, 2.645f, .0955f}, {.31f, 0, 0}, {0, .15f, 0}, print(art::exit, V{1.1f}).lit(1.f));
    m.strip({-.155f, 2.645f, .10f}, {.31f, 0, 0}, {0, .15f, 0}, 2.0f, Accent);
}

void switchPlate(Mesh& m, bool thermostat) {
    if (thermostat) {
        m.tube({0, 0, 0}, {0, 0, .022f}, .045f, .042f, kChrome, 14, true);
        m.tube({0, 0, .022f}, {0, 0, .024f}, .034f, .034f, kBlack, 14, true);
        m.led({0, 0, .0245f}, {.012f, 0, 0}, {0, .003f, 0}, {1.f, .55f, .15f});
        return;
    }
    m.bevel({0, 0, .005f}, {.085f, .125f, .010f}, .004f, Paint(kIvory));
    for (float x : {-.016f, .016f}) m.box({x, .004f, .012f}, {.018f, .044f, .008f}, Paint(V{.95f}));
}

}  // namespace team07::hq
