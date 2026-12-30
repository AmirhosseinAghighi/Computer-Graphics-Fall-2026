#include "models/Models.h"
#include "hq/Layout.h"

namespace team07::hq {

// Exposed joists on deep cross beams, interrupted at the stair opening. The beams are split along
// their length so each lamp leaves its own pool of light on them.
void ceilingStructure(Mesh& m, float ceiling) {
    const Paint joist{V{.60f, .57f, .52f}, mat::birch, 2.2f}, beam{V{.80f, .79f, .75f}, mat::plaster, 2.4f};
    const auto run = [&](float x, float from, float to, int pieces) {
        if (m.lean()) pieces = std::max(1, pieces / 4);
        for (int i = 0; i < pieces; ++i) {
            const float a = glm::mix(from, to, static_cast<float>(i) / pieces), b = glm::mix(from, to, static_cast<float>(i + 1) / pieces);
            m.box({x, ceiling - .075f, (a + b) / 2}, {.085f, .15f, b - a}, joist, East | West | Bottom);
        }
    };
    for (int i = 0; i < 24; ++i) {
        const float x = -7.47f + i * .65f;
        const bool open = x > kHoleLeft - .05f && x < kHoleRight + .05f;
        if (open) {
            run(x, -kInner, kHoleBack, 5);
            run(x, kHoleFront, kInner, 5);
        } else {
            run(x, -kInner, kInner, 12);
        }
    }
    for (float z : {-6.9f, -2.86f, 2.72f, 6.62f}) {
        const int pieces = m.lean() ? 4 : 12;
        for (int i = 0; i < pieces; ++i) {
            const float w = 2 * kInner / pieces;
            m.box({-kInner + (i + .5f) * w, ceiling - .15f, z}, {w, .30f, .20f}, beam, Bottom | North | South);
        }
    }
    // Trimmer around the stair opening, with a slim green edge light for wayfinding.
    const Paint trim{V{.22f, .24f, .24f}};
    for (float x : {kHoleLeft, kHoleRight}) m.box({x, ceiling - .09f, (kHoleBack + kHoleFront) / 2}, {.05f, .20f, kHoleFront - kHoleBack}, trim, All);
    m.box({(kHoleLeft + kHoleRight) / 2, ceiling - .09f, kHoleFront}, {kHoleRight - kHoleLeft, .20f, .05f}, trim, All);
}

}  // namespace team07::hq
