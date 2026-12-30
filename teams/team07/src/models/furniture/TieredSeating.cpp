#include "models/Models.h"
#include "hq/Layout.h"

namespace team07::hq {

// Stepped birch bleachers: individually grained boards, open shadow joints, light under every nosing.
// Drawn in office coordinates.
void tieredSeating(Mesh& m) {
    int seed = 0;
    for (size_t level = 0; level < kTiers.size(); ++level) {
        const Block& t = kTiers[level];
        const V lo = t.center - t.size * .5f, hi = t.center + t.size * .5f;
        const int boards = static_cast<int>(t.size.x / .62f + .5f);
        const float w = t.size.x / boards;
        for (int i = 0; i < boards; ++i, ++seed) {
            const Paint board = kBirch.tinted(V{.90f + .045f * ((seed * 7) % 5)});
            const float x = lo.x + (i + .5f) * w;
            m.box({x, (lo.y + hi.y) / 2 - .02f, hi.z - .02f}, {w - .006f, t.size.y - .05f, .02f}, board.tinted(V{.93f}), South);
            const int rows = static_cast<int>(t.size.z / .28f + .5f);
            for (int r = 0; r < rows; ++r) {
                const float d = t.size.z / rows;
                if (level + 1 < kTiers.size()) {  // skip what the next tier hides
                    const Block& n = kTiers[level + 1];
                    const float z = lo.z + (r + .5f) * d;
                    if (std::abs(x - n.center.x) < n.size.x / 2 && z + d / 2 < n.center.z + n.size.z / 2) continue;
                }
                m.box({x, hi.y - .011f, lo.z + (r + .5f) * d}, {w - .005f, .022f, d - .005f}, board.tinted(V{1.f + .02f * ((r * 3 + i) % 3)}), Top);
            }
        }
        m.bevel({t.center.x, hi.y - .018f, hi.z + .004f}, {t.size.x, .036f, .05f}, .008f, kBirch.tinted(V{.88f}), All);
        m.box({t.center.x, hi.y - .042f, hi.z + .012f}, {t.size.x - .06f, .010f, .014f}, Paint(V{1.f, .82f, .52f}).lit(1.8f), South | Bottom);
        m.strip({lo.x + .05f, hi.y - .05f, hi.z + .012f}, {t.size.x - .10f, 0, 0}, {0, 0, .02f}, 6.f, Lamps);
        for (float x : {lo.x, hi.x}) m.box({x, (lo.y + hi.y) / 2, t.center.z}, {.02f, t.size.y, t.size.z}, kBirch.tinted(V{.85f}), East | West);
        m.box({t.center.x, lo.y + .02f, hi.z - .025f}, {t.size.x, .05f, .02f}, Paint(kBlack), South);
    }
    // Brass wayfinding dots on the stair edge of the bleachers.
    for (int i = 0; i < 4; ++i) m.tube({2.0f + i * .06f, .381f, -5.80f}, {2.0f + i * .06f, .384f, -5.80f}, .014f, .013f, Paint(V{.80f, .58f, .25f}).shine(), 8, true);
}

}  // namespace team07::hq
