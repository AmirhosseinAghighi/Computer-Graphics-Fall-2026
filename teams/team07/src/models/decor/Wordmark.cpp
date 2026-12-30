#include "models/Models.h"
#include "models/WordmarkOutlines.h"

namespace team07::hq {
namespace {

void letter(Mesh& m, const outline::Glyph& g, float x, float scale, float depth, const Paint& face, const Paint& edge, bool detailed) {
    const auto point = [&](int i, float z) { return V{x + g.points[i][0] * scale, g.points[i][1] * scale, z}; };
    for (int i = 0; i < g.faceCount; ++i)
        m.tri(point(g.faces[3 * i], depth), point(g.faces[3 * i + 1], depth), point(g.faces[3 * i + 2], depth), face);
    if (!detailed) return;
    for (int i = 0; i < g.edgeCount; ++i) {
        const V a = point(g.edges[2 * i], 0), b = point(g.edges[2 * i + 1], 0);
        m.quad(b, a - b, {0, 0, depth}, edge);
    }
}

// The leaf-shaped flute in the logo tile.
void flute(Mesh& m, float s, float z, const Paint& pale, const Paint& shade) {
    const std::array<glm::vec2, 8> upper{{{-.35f, -.36f}, {-.26f, -.16f}, {-.16f, .03f}, {-.05f, .16f}, {.08f, .26f}, {.22f, .33f}, {.36f, .36f}, {.36f, .36f}}};
    const std::array<glm::vec2, 8> lower{{{-.35f, -.36f}, {-.22f, -.30f}, {-.08f, -.24f}, {.05f, -.15f}, {.17f, -.02f}, {.26f, .14f}, {.33f, .28f}, {.36f, .36f}}};
    for (size_t i = 1; i < upper.size(); ++i) {
        const auto at = [&](glm::vec2 p, float lift) { return V{p.x * s, p.y * s, z + lift}; };
        const glm::vec2 a = (upper[i - 1] + lower[i - 1]) * .5f, b = (upper[i] + lower[i]) * .5f;
        if (i < 7) m.tri(at(a, .02f * s), at(b, .02f * s), at(upper[i], 0), pale);
        if (i > 1) m.tri(at(a, .02f * s), at(upper[i], 0), at(upper[i - 1], 0), pale);
        if (i > 1) m.tri(at(lower[i - 1], 0), at(b, .02f * s), at(a, .02f * s), shade);
        m.tri(at(lower[i - 1], 0), at(lower[i], 0), at(b, .02f * s), shade);
    }
}

}  // namespace

// The dimensional logo. Origin at its centre on the wall, facing +z; `height` is the tile height.
void wordmark(Mesh& m, float height, float depth, V left, V right, float glow, bool detailed) {
    const float tile = height, scale = height * .00108f;
    float width = tile * 1.22f;
    const auto advance = [](char c) -> const outline::Glyph& {
        switch (c) {
            case 'p': return outline::p;
            case 'i': return outline::i;
            case 'e': return outline::e;
            case 'd': return outline::d;
            default: return outline::r;
        }
    };
    constexpr char text[] = "piedpiper";
    for (int i = 0; i < 9; ++i) width += advance(text[i]).advance * scale;
    const float start = -width / 2;
    {
        const auto icon = m.at({start + tile / 2, 0, 0});
        const Paint teal = Paint(V{.02f, .40f, .37f}).lit(glow * .55f);
        m.bevel({0, 0, depth / 2}, {tile, tile, depth}, tile * .06f, teal, detailed ? All : South);
        flute(m, tile, depth + .002f, Paint(V{.96f, 1.f, .97f}).lit(glow), Paint(V{.62f, .86f, .78f}).lit(glow * .8f));
    }
    float x = start + tile * 1.22f;
    for (int i = 0; i < 9; ++i) {
        const V c = i < 4 ? left : right;
        const auto base = m.at({0, -tile * .27f, 0});
        letter(m, advance(text[i]), x, scale, depth, Paint(c).lit(glow), Paint(c * .55f).lit(glow * .4f), detailed);
        x += advance(text[i]).advance * scale;
    }
}

// Vertical oak fins over dark felt with a lit slot at the ceiling and a shelf-height rail. Origin at
// the middle of the wall's foot, facing +z. The felt itself is a light-mapped plane at z = 0.
void featureWall(Mesh& m, V s) {
    const float bay = .0935f;
    const int fins = static_cast<int>(s.x / bay);
    for (int i = 0; i <= fins; ++i) {
        const float x = -s.x / 2 + i * (s.x / fins);
        const bool sign = std::abs(x) < 1.78f;
        const Paint oak = kOak.tinted(V{.84f + .07f * ((i * 7) % 5) * .8f});
        const auto fin = [&](float low, float high, int pieces) {
            if (m.lean()) pieces = 1;
            for (int k = 0; k < pieces; ++k) {
                const float a = glm::mix(low, high, static_cast<float>(k) / pieces), b = glm::mix(low, high, static_cast<float>(k + 1) / pieces);
                m.box({x, (a + b) / 2, .032f}, {.036f, b - a, .064f}, oak, m.coarse() ? South | East : South | East | West | (k == pieces - 1 ? Top : 0u));
            }
        };
        if (sign) {
            fin(.10f, 1.40f, 3);
            fin(2.26f, s.y - .12f, 2);
        } else {
            fin(.10f, s.y - .12f, 6);
        }
    }
    for (float y : {1.40f, 2.26f}) {
        m.bevel({0, y, .036f}, {3.62f, .034f, .072f}, .006f, kOak.tinted(V{.85f}), All);
        m.box({0, y + (y < 2 ? .020f : -.020f), .046f}, {3.50f, .008f, .012f}, Paint(V{.45f, 1.f, .74f}).lit(1.7f), All);
        m.strip({-1.75f, y + (y < 2 ? .024f : -.024f), .046f}, {3.5f, 0, 0}, {0, 0, y < 2 ? -.02f : .02f}, 6.f, Accent);
    }
    m.box({0, .05f, .035f}, {s.x, .10f, .07f}, kBlackMetal, South | Top);
    m.box({0, s.y - .06f, .05f}, {s.x, .12f, .10f}, kBlackMetal, South | Bottom);
    m.box({0, s.y - .125f, .055f}, {s.x - .1f, .006f, .02f}, Paint(V{1.f, .82f, .55f}).lit(1.9f), Bottom);
    m.strip({-s.x / 2 + .05f, s.y - .13f, .07f}, {s.x - .1f, 0, 0}, {0, 0, .02f}, 15.f, Lamps);
}

// Invisible-source halo behind the wall letters.
void ledHalo(Mesh& m, float width, float height) {
    m.strip({-width / 2, -height / 2, .012f}, {0, height, 0}, {width, 0, 0}, 1.15f, Accent);
}

}  // namespace team07::hq
