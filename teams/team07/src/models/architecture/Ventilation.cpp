#include "models/Models.h"
#include "hq/Layout.h"

namespace team07::hq {

// A spiral duct over the main aisle, a branch to Richard's office, cable tray and sprinkler main.
void ventilation(Mesh& m) {
    const Paint zinc = Paint(V{.62f, .65f, .66f}, mat::brushed, 1.f).shine(), seam = Paint(V{.42f, .44f, .45f}).shine();
    constexpr float y = 2.68f, x = 2.72f;
    for (int i = 0; i < 11; ++i) {
        const float z = -7.7f + i * 1.4f;
        m.tube({x, y, z}, {x, y, z + 1.4f}, .19f, .19f, zinc, 14);
        m.tube({x, y, z + 1.36f}, {x, y, z + 1.40f}, .203f, .203f, seam, 14);
        if (i % 2 == 0) {
            for (float side : {-.205f, .205f}) m.box({x + side, y + .22f, z + .6f}, {.012f, .46f, .025f}, kBlackMetal, Sides);
            m.box({x, y - .205f, z + .6f}, {.42f, .012f, .03f}, kBlackMetal, All);
        }
        if (i % 3 == 1) {
            m.box({x - .185f, y - .06f, z + .7f}, {.05f, .12f, .46f}, seam, All);
            m.quad({x - .212f, y - .11f, z + .49f}, {0, 0, .42f}, {0, .10f, 0}, Paint(V{1.1f}, mat::vent));
        }
    }
    for (int i = 0; i < 7; ++i) {
        const float a = -7.7f + i * 1.46f;
        m.tube({a, y + .06f, -3.42f}, {a + 1.46f, y + .06f, -3.42f}, .125f, .125f, zinc, 10);
        m.tube({a + 1.42f, y + .06f, -3.42f}, {a + 1.46f, y + .06f, -3.42f}, .135f, .135f, seam, 10);
    }
    // Cable tray above the desks with bundled leads dropping to each island.
    for (float side : {-.11f, .11f}) m.box({-.16f + side, 2.74f, -2.3f}, {.012f, .05f, 7.4f}, kBlackMetal, All);
    for (int i = 0; i < 19 && !m.coarse(); ++i) m.box({-.16f, 2.722f, -5.9f + i * .4f}, {.22f, .008f, .02f}, kBlackMetal, Bottom | Top);
    for (int i = 0; i < 4; ++i)
        m.path({{-.22f + i * .038f, 2.735f, -5.8f}, {-.23f + i * .042f, 2.737f, -2.4f}, {-.21f + i * .036f, 2.735f, 1.2f}}, .012f,
               Paint(std::array{V{.10f, .34f, .28f}, V{.08f}, V{.16f, .20f, .32f}, V{.36f, .16f, .10f}}[i]), 4);
    const Paint red = Paint(V{.50f, .10f, .07f}).shine();
    m.tube({3.36f, 2.86f, -7.7f}, {3.36f, 2.86f, 7.7f}, .026f, .026f, red, 6);
    for (int i = 0; i < 5; ++i) {
        m.tube({3.36f, 2.86f, -6.2f + i * 3.1f}, {3.36f, 2.76f, -6.2f + i * 3.1f}, .012f, .012f, red, 5);
        m.tube({3.36f, 2.76f, -6.2f + i * 3.1f}, {3.36f, 2.745f, -6.2f + i * 3.1f}, .012f, .034f, kChrome, 7, true);
    }
}

}  // namespace team07::hq
