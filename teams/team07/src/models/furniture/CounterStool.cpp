#include "models/Models.h"

namespace team07::hq {

// A bent-walnut counter stool with a leather pad. The sitter faces -z.
void counterStool(Mesh& m) {
    const Paint ply = kWalnut.tinted(V{1.45f, 1.30f, 1.15f});
    constexpr float seat = .72f;
    for (float x : {-1.f, 1.f})
        for (float z : {-1.f, 1.f}) m.tube({x * .20f, 0, z * .19f}, {x * .13f, seat - .02f, z * .12f}, .013f, .018f, ply, 6);
    for (float z : {-1.f, 1.f}) m.tube({-.183f, .24f, z * .173f}, {.183f, .24f, z * .173f}, .009f, .009f, kBlackMetal, 5);
    for (float x : {-1.f, 1.f}) m.tube({x * .183f, .24f, -.173f}, {x * .183f, .24f, .173f}, .009f, .009f, kBlackMetal, 5);
    m.puff({0, seat + .02f, -.02f}, {.42f, .055f, .40f}, Paint(V{.10f, .095f, .09f}, mat::leather), .55f, 12, 4);
    const auto wing = [](float u, float v) {
        const float x = u * 2 - 1, spread = glm::mix(.09f, .235f, std::sin(v * kPi / 2));
        return V{x * spread, seat + .01f + v * .30f - .05f * x * x * v, .14f + .10f * v - .10f * x * x * v};
    };
    m.surface(7, 5, wing, ply);
    m.surface(7, 5, [&](float u, float v) { return wing(1 - u, v) + V{0, 0, .012f}; }, ply.tinted(V{.72f}));
}

}  // namespace team07::hq
