#include "models/Models.h"

namespace team07::hq {

// Origin at the centre of the picture on the wall, facing +z.
void framedPrint(Mesh& m, const Region& art, float w, float h, V frame) {
    m.bevel({0, 0, .012f}, {w + .07f, h + .07f, .024f}, .006f, Paint(frame), All);
    m.quad({-w / 2 - .02f, -h / 2 - .02f, .0245f}, {w + .04f, 0, 0}, {0, h + .04f, 0}, Paint(V{.93f, .92f, .88f}));
    m.quad({-w / 2, -h / 2, .0252f}, {w, 0, 0}, {0, h, 0}, print(art));
}

void whiteboard(Mesh& m, const Region& art, float w, float h, bool legs) {
    m.bevel({0, 0, .012f}, {w + .05f, h + .05f, .022f}, .006f, kChrome, All);
    m.quad({-w / 2, -h / 2, .0236f}, {w, 0, 0}, {0, h, 0}, print(art));
    m.bevel({0, -h / 2 - .02f, .055f}, {w * .55f, .016f, .08f}, .005f, kChrome, All);
    const std::array<V, 4> inks{V{.75f, .12f, .10f}, V{.08f, .40f, .34f}, V{.08f, .09f, .10f}, V{.10f, .22f, .60f}};
    for (int i = 0; i < 4; ++i) m.tube({-.20f + i * .13f, -h / 2 - .004f, .050f + (i % 2) * .018f}, {-.09f + i * .13f, -h / 2 - .004f, .056f}, .008f, .008f, Paint(inks[i]), 6, true, true);
    m.bevel({w * .22f, -h / 2 + .002f, .058f}, {.11f, .028f, .045f}, .006f, Paint(V{.16f, .20f, .22f}));
    if (!legs) return;
    for (float x : {-w / 2 + .05f, w / 2 - .05f}) {
        m.tube({x, -h / 2 - .02f, .0f}, {x, -1.44f, .0f}, .014f, .014f, kChrome, 7);
        m.tube({x, -1.44f, -.24f}, {x, -1.44f, .24f}, .013f, .013f, kBlackMetal, 7, true, true);
        for (float z : {-.22f, .22f}) m.tube({x - .010f, -1.468f, z}, {x + .010f, -1.468f, z}, .026f, .026f, Paint(kBlack), 7, true, true);
    }
}

void kanbanBoard(Mesh& m, float w, float h) {
    m.bevel({0, 0, .010f}, {w + .05f, h + .05f, .020f}, .006f, kOak.tinted(V{.8f}), All);
    const int panels = 3;
    for (int i = 0; i < panels; ++i) m.quad({-w / 2 + i * w / panels, -h / 2, .0206f}, {w / panels, 0, 0}, {0, h, 0}, Paint(V{1.f}, mat::notes));
}

void bookRow(Mesh& m, float width, float height, int variant) {
    const Region all = mat::books;
    static std::array<Region, 4> parts;
    parts[variant] = {all.origin + glm::vec2{all.span.x * .25f * variant, 0}, {all.span.x * .25f, all.span.y * .90f}, all.tone};
    m.box({0, height / 2, 0}, {width, height, .16f}, Paint(V{.80f, .77f, .68f}), Top | East | West);
    m.quad({-width / 2, 0, .0805f}, {width, 0, 0}, {0, height, 0}, Paint(V{1.f}, parts[variant]));
}

void stickyNotes(Mesh& m, int count, int seed) {
    const std::array<V, 5> tones{V{.98f, .88f, .42f}, V{.96f, .58f, .50f}, V{.58f, .82f, .70f}, V{.58f, .76f, .90f}, V{.98f, .74f, .36f}};
    for (int i = 0; i < count; ++i) {
        const float a = seed * 1.7f + i * 2.399f;
        const auto note = m.at({.055f * i * std::cos(a), .0012f + i * .0012f, .045f * i * std::sin(a)}, std::sin(a * 3) * 24);
        m.quad({-.036f, 0, .036f}, {.072f, 0, 0}, {0, 0, -.072f}, Paint(tones[(i + seed) % 5]));
        for (int k = 0; k < 3; ++k) m.quad({-.026f, .0006f, .018f - k * .015f}, {.030f + .008f * ((k + i) % 3), 0, 0}, {0, 0, -.003f}, Paint(V{.22f, .22f, .26f}));
    }
}

void paperStack(Mesh& m, const Region& art, int sheets) {
    for (int i = 0; i < sheets; ++i) {
        const auto page = m.at({.004f * std::sin(i * 2.f), .001f + i * .0022f, .004f * std::cos(i * 3.f)}, 7 * std::sin(i * 1.9f));
        if (i == sheets - 1) m.quad({-.105f, 0, .148f}, {.21f, 0, 0}, {0, 0, -.297f}, print(art));
        else m.quad({-.105f, 0, .148f}, {.21f, 0, 0}, {0, 0, -.297f}, Paint(V{.90f - .02f * (i % 3)}));
    }
}

// The slow avalanche on Richard's desk.
void paperChaos(Mesh& m) {
    for (int i = 0; i < 9; ++i) {
        const auto page = m.at({.17f * std::sin(i * 2.1f), .0015f + i * .0018f, .10f * std::cos(i * 1.7f)}, i * 41.f);
        m.surface(2, 1, [&](float u, float v) { return V{(u - .5f) * .21f, (i > 5 ? .020f : .003f) * std::abs(u - .5f) * 2, (.5f - v) * .297f}; }, i % 3 == 2 ? print(art::paper) : Paint(V{.93f - .02f * (i % 4)}));
    }
    // One draft that did not make it.
    m.puff({.30f, .030f, .12f}, {.065f, .058f, .062f}, Paint(V{.92f}), 1.3f, 8, 6);
}

}  // namespace team07::hq
