#include "models/Models.h"

namespace team07::hq {

// A foam ball with a pressed seam. Origin at its centre.
void alwaysBlueBall(Mesh& m, V color) {
    constexpr float r = .065f;
    m.puff({0, 0, 0}, V{2 * r}, Paint(color), 1.f, 16, 10);
    std::vector<V> seam;
    for (int i = 0; i <= 20; ++i) {
        const float a = 2 * kPi * i / 20, b = .35f * std::sin(2 * a);
        seam.push_back(1.004f * r * V{std::cos(a) * std::cos(b), std::sin(b), std::sin(a) * std::cos(b)});
    }
    m.path(seam, .0018f, Paint(color * .55f), 3);
}

}  // namespace team07::hq
