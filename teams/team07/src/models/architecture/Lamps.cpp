#include "models/Models.h"

namespace team07::hq {

// An enamelled factory pendant. The origin is the ceiling; `drop` is how far the rim hangs below it.
void pendant(Mesh& m, float drop, float radius, V shade, float power) {
    const Paint enamel = Paint(shade).shine(), inside = Paint(V{1.f, .86f, .62f}).lit(1.1f);
    m.tube({0, -.02f, 0}, {0, -drop + radius * 1.25f, 0}, .006f, .006f, kBlack, 4);
    m.tube({0, 0, 0}, {0, -.03f, 0}, .05f, .045f, kBlackMetal, 8, true);
    m.lathe({0, -drop, 0}, {{radius, 0}, {radius * .97f, radius * .16f}, {radius * .72f, radius * .55f}, {radius * .34f, radius * .80f},
                            {radius * .20f, radius * .92f}, {radius * .20f, radius * 1.25f}, {0, radius * 1.30f}}, enamel, 14);
    m.lathe({0, -drop, 0}, {{0, radius * .66f}, {radius * .40f, radius * .62f}, {radius * .95f, .004f}}, inside, 14);
    m.puff({0, -drop + radius * .30f, 0}, V{radius * .52f}, Paint(V{1.f, .93f, .78f}).lit(1.8f), 1.f, 8, 5);
    m.lamp({0, -drop - .01f, 0}, power, Lamps, {0, -1, 0});
}

// Woven globes: a lit core seen through crossing hoops.
void wickerGlobe(Mesh& m, float drop, float r, float power) {
    m.tube({0, 0, 0}, {0, -drop + r, 0}, .007f, .007f, kBlack, 4);
    m.puff({0, -drop, 0}, V{r * 1.72f}, Paint(V{1.f, .80f, .50f}).lit(.62f), 1.f, 14, 9);
    for (int i = 0; i < 9; ++i) {
        const auto tilt = m.at({0, -drop, 0}, i * 40.f, 20.f + 17.f * (i % 5));
        std::vector<V> hoop;
        const int bends = m.lean() ? 5 : 16;  // short enough that the mesh keeps every point
        if (m.lean()) {
            for (int part = 0; part < 3; ++part) {
                hoop.clear();
                for (int k = 0; k < bends; ++k) hoop.push_back({r * std::cos(2 * kPi * (part * 4 + k) / 12), r * std::sin(2 * kPi * (part * 4 + k) / 12), 0});
                m.path(hoop, .0063f, Paint(V{.20f, .13f, .08f}), 3);
            }
            continue;
        }
        for (int k = 0; k <= bends; ++k) hoop.push_back({r * std::cos(kPi * k / 8), r * std::sin(kPi * k / 8), 0});
        m.path(hoop, .0055f, Paint(V{.20f, .13f, .08f}), 3);
    }
    m.lamp({0, -drop, 0}, power, Lamps);
}

// Black track with cylindrical spots, running along x from the origin on the ceiling.
void trackLight(Mesh& m, float length, int heads) {
    m.box({length / 2, -.02f, 0}, {length, .04f, .036f}, kBlackMetal, All);
    for (int i = 0; i < heads; ++i) {
        const float x = length * (i + .5f) / heads;
        m.tube({x, -.04f, 0}, {x, -.09f, 0}, .008f, .008f, kBlackMetal, 5);
        const V top{x, -.085f, -.03f}, rim{x, -.20f, .035f};
        m.tube(top, rim, .036f, .040f, kBlackMetal, 9, false, true);
        m.tube(rim - (rim - top) * .05f, rim - (rim - top) * .02f, .035f, .035f, Paint(V{1.f, .90f, .70f}).lit(1.7f), 9, true);
        m.lamp(rim, 1.0f, Lamps, rim - top);
    }
}

}  // namespace team07::hq
