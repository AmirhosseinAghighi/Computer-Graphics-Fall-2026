#include "models/Models.h"

namespace team07::hq {

// Relief tiles for the breakout wall: a field of tilted felt triangles rising out of the mural.
// Origin at the lower left of the field, facing +z.
void acousticBaffles(Mesh& m, float width, float height) {
    const float side = .34f, rise = side * .866f;
    const std::array<V, 5> felts{V{.07f, .28f, .23f}, V{.12f, .42f, .32f}, V{.30f, .60f, .45f}, V{.62f, .78f, .62f}, V{.86f, .60f, .28f}};
    const int rows = static_cast<int>(height / rise), columns = static_cast<int>(width / side * 2);
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c) {
            const int hash = (r * 7 + c * 13 + r * c * 3) % 11;
            const float fade = static_cast<float>(c) / columns;
            if (hash < 1 + static_cast<int>(6 * std::abs(fade - .42f) * 2)) continue;  // thins out towards both ends
            const bool up = (r + c) % 2 == 0;
            const float x = c * side / 2, y = r * rise;
            const V a{x, y + (up ? 0 : rise), .004f}, b{x + side, y + (up ? 0 : rise), .004f}, d{x + side / 2, y + (up ? rise : 0), .004f};
            const V middle = (a + b + d) / 3.f;
            const float lift = .028f + .012f * (hash % 5);
            const auto inset = [&](V p, float k) { return middle + (p - middle) * k; };
            const V tone = felts[hash == 10 ? 4 : hash % 4];
            const V p0 = inset(up ? a : b, .93f), p1 = inset(up ? b : a, .93f), p2 = inset(d, .93f);
            const V tip = middle + V{(hash % 3 - 1) * .03f, (hash % 2) * .03f, lift};
            const Paint felt{tone, mat::felt};
            m.tri(p0, p1, tip, felt.tinted(V{.80f}));
            m.tri(p1, p2, tip, felt);
            m.tri(p2, p0, tip, felt.tinted(V{1.15f}));
        }
}

}  // namespace team07::hq
