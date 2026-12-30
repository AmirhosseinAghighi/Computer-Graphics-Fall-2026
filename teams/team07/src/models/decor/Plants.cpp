#include "models/Models.h"

namespace team07::hq {
namespace {

void leaf(Mesh& m, V root, float yaw, float lift, float length, float width, float droop, const Region& texture, V tint) {
    const auto twist = m.at(root, yaw);
    const float rise = std::sin(glm::radians(lift)), reach = std::cos(glm::radians(lift));
    const auto spine = [&](float t) { return V{0, length * (rise * t - droop * t * t), length * reach * (t - .12f * t * t)}; };
    const Paint p{tint, texture};
    m.surface(1, 2, [&](float u, float v) { return spine(v) + V{(u - .5f) * width, 0, 0}; }, p);
}

void planter(Mesh& m, float r, float h, V pot) {
    m.lathe({0, 0, 0}, {{r * .76f, 0}, {r * .80f, .01f}, {r, h}, {r * .93f, h}, {r * .90f, h - .03f}}, Paint(pot, mat::plaster), 14);
    m.tube({0, h - .035f, 0}, {0, h - .030f, 0}, r * .92f, r * .92f, Paint(V{.10f, .075f, .05f}, mat::fabric), 12, true);
}

}  // namespace

// Broad leathery leaves on two leaning trunks.
void fiddleLeafFig(Mesh& m, float height, V pot) {
    planter(m, .21f, .36f, pot);
    const Paint bark{V{.36f, .28f, .20f}};
    for (int t = 0; t < 2; ++t) {
        const float side = t ? 1.f : -1.f, top = height * (t ? .80f : 1.f);
        const auto trunk = [&](float k) { return V{side * (.03f + .11f * k * k), .32f + (top - .42f) * k, side * .05f * std::sin(k * 3)}; };
        m.path({trunk(0), trunk(.35f), trunk(.7f), trunk(1)}, .013f, bark, 5);
        const int leaves = t ? 11 : 15;
        for (int i = 0; i < leaves; ++i) {
            const float k = .30f + .70f * i / (leaves - 1);
            const float tint = .72f + .36f * ((i * 5) % 7) / 7.f;
            leaf(m, trunk(k), i * 137.5f + t * 60, 18 + 50 * k, .30f + .05f * ((i * 3) % 4), .20f, .28f - .12f * k, mat::leaf, V{tint * 1.02f, tint * 1.1f, tint * .9f});
        }
    }
}

void snakePlant(Mesh& m, float height, V pot) {
    planter(m, .17f, .30f, pot);
    for (int i = 0; i < 11; ++i) {
        const float tint = .70f + .3f * ((i * 3) % 5) / 5.f, a = i * 2.4f, r = .02f + .009f * i;
        leaf(m, {r * std::cos(a), .27f, r * std::sin(a)}, glm::degrees(a), 84 - i * 1.7f, (height - .3f) * (1.f - .045f * i), .10f, .02f, mat::blade, V{tint, tint * 1.08f, tint * .82f});
    }
}

void deskPlant(Mesh& m) {
    m.lathe({0, 0, 0}, {{.035f, 0}, {.048f, .06f}, {.043f, .06f}, {.040f, .05f}, {0, .048f}}, Paint(V{.86f, .82f, .74f}, mat::plaster), 9);
    for (int i = 0; i < 7; ++i) leaf(m, {0, .05f, 0}, i * 137.5f, 40 + (i * 23) % 35, .11f + .02f * (i % 3), .045f, .22f, mat::blade, V{.9f, 1.1f, .7f} * (.8f + .05f * (i % 5)));
}

}  // namespace team07::hq
