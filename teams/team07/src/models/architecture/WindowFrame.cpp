#include "models/Models.h"

namespace team07::hq {

// The inside of a steel window: plastered reveal, timber sill, slim mullions. Origin at floor level in
// the middle of the opening; the room is on the -z side and the glass `depth` metres outwards.
void windowFrame(Mesh& m, float half, float sill, float lintel, float depth) {
    const Paint reveal{V{.93f, .92f, .87f}}, steel = Paint(V{.12f, .135f, .14f}).shine();
    const float h = lintel - sill, mid = (sill + lintel) / 2;
    m.quad({-half, sill, 0}, {0, 0, depth}, {0, h, 0}, reveal);
    m.quad({half, sill, depth}, {0, 0, -depth}, {0, h, 0}, reveal);
    m.quad({-half, lintel, depth}, {2 * half, 0, 0}, {0, 0, -depth}, reveal);
    m.bevel({0, sill - .008f, depth / 2 - .045f}, {2 * half + .10f, .036f, depth + .09f}, .008f, kOak, All);
    const float z = depth - .035f;
    for (float x : {-half + .022f, half - .022f}) m.box({x, mid, z}, {.044f, h, .05f}, steel, Sides);
    for (float y : {sill + .024f, lintel - .022f}) m.box({0, y, z}, {2 * half, .044f, .05f}, steel, All);
    const int bays = half > 1.6f ? 4 : half > 1.0f ? 3 : 2;
    for (int i = 1; i < bays; ++i) m.box({-half + 2 * half * i / bays, mid, z}, {.030f, h, .045f}, steel, Sides);
    m.box({0, sill + h * .74f, z}, {2 * half, .026f, .040f}, steel, All);
}

}  // namespace team07::hq
