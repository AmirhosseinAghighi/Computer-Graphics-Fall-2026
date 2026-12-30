#include "models/Models.h"

namespace team07::hq {

void column(Mesh& m, bool steel, float height) {
    if (steel) {
        // A round steel post on a bolted base plate.
        for (int i = 0; i < 6; ++i) m.tube({0, height * i / 6, 0}, {0, height * (i + 1) / 6, 0}, .075f, .075f, kBlackMetal, 12);
        m.box({0, .012f, 0}, {.26f, .024f, .26f}, kBlackMetal);
        for (float x : {-.095f, .095f})
            for (float z : {-.095f, .095f}) m.tube({x, .024f, z}, {x, .042f, z}, .013f, .011f, kChrome, 6, true);
        m.tube({0, .024f, 0}, {0, .07f, 0}, .092f, .076f, kBlackMetal, 12);
        m.box({0, height - .10f, 0}, {.30f, .03f, .30f}, kBlackMetal, All);
        return;
    }
    // Board-marked concrete with chamfered corners and a painted wayfinding band.
    const Paint concrete{V{1.16f, 1.15f, 1.12f}, mat::concrete, 2.1f};
    for (int i = 0; i < 7; ++i) {
        const float low = height * i / 7, high = height * (i + 1) / 7;
        m.bevel({0, (low + high) / 2, 0}, {.36f, high - low, .36f}, .028f, concrete, Sides);
    }
    m.bevel({0, .06f, 0}, {.40f, .12f, .40f}, .015f, kBlackMetal);
    m.box({0, 1.36f, 0}, {.366f, .10f, .366f}, Paint(kGreen * .9f), Sides);
}

}  // namespace team07::hq
