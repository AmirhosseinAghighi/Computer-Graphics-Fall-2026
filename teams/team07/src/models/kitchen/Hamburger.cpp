#include "models/Models.h"

namespace team07::hq {

// One of four thousand pounds. Stands on y = 0.
void hamburger(Mesh& m) {
    const Paint bun = Paint(V{.84f, .52f, .22f}).shine(), beef{V{.27f, .13f, .07f}}, lettuce{V{.38f, .66f, .18f}}, cheese{V{1.f, .70f, .14f}};
    if (m.coarse()) {
        m.lathe({0, 0, 0}, {{.056f, 0}, {.060f, .024f}}, bun, 8);
        m.lathe({0, .024f, 0}, {{.064f, 0}, {.062f, .022f}}, beef, 8);
        m.lathe({0, .046f, 0}, {{.066f, 0}, {.060f, .012f}}, cheese, 8);
        return m.lathe({0, .058f, 0}, {{.060f, 0}, {.048f, .032f}, {0, .047f}}, bun, 8);
    }
    m.lathe({0, 0, 0}, {{.052f, 0}, {.060f, .010f}, {.058f, .024f}, {0, .024f}}, bun, 12);
    m.lathe({0, .024f, 0}, {{.062f, 0}, {.064f, .010f}, {.060f, .020f}, {0, .020f}}, beef, 12);
    {
        const auto turned = m.at({0, .046f, 0}, 32);
        m.box({0, 0, 0}, {.104f, .004f, .104f}, cheese, All);
    }
    m.lathe({0, .049f, 0}, {{.058f, 0}, {.067f, .004f}, {.056f, .009f}, {0, .009f}}, lettuce, 12);
    m.lathe({0, .057f, 0}, {{.058f, 0}, {.061f, .012f}, {.052f, .030f}, {.031f, .043f}, {0, .048f}}, bun, 12);
    if (m.lean()) return;
    for (int i = 0; i < 9; ++i) {
        const float a = i * 2.4f, r = .012f + .0035f * i;
        m.puff({r * std::cos(a), .104f - 9.f * r * r, r * std::sin(a)}, {.007f, .004f, .005f}, Paint(V{.98f, .92f, .74f}), 1.f, 4, 3);
    }
}

}  // namespace team07::hq
