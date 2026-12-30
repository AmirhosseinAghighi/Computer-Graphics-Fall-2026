#include "models/Models.h"

namespace team07::hq {

// Steel posts, stretched cables and an oak handrail with a line of light under it. Runs along +x;
// +z is the office side.
void balustrade(Mesh& m, float length) {
    const int posts = std::max(1, static_cast<int>(length / 1.15f + .5f));
    for (int i = 0; i <= posts; ++i) m.box({length * i / posts, .47f, 0}, {.038f, .94f, .012f}, kBlackMetal, Sides);
    for (int i = 0; i < 6; ++i) m.tube({0, .14f + i * .125f, 0}, {length, .14f + i * .125f, 0}, .0045f, .0045f, kChrome, 4);
    m.bevel({length / 2, .965f, 0}, {length + .05f, .042f, .066f}, .012f, kOak, All);
    m.box({length / 2, .938f, 0}, {length, .012f, .022f}, Paint(V{.55f, 1.f, .80f}).lit(1.2f), Bottom | North | South);
    m.box({length / 2, .02f, 0}, {length, .10f, .02f}, kBlackMetal, Sides | Top);
    m.strip({0, .93f, .012f}, {0, 0, -.024f}, {length, 0, 0}, 2.2f, Accent);
}

}  // namespace team07::hq
