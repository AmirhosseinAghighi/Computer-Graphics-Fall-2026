#include "models/Models.h"

namespace team07::hq {

// A drum of felt with a piped rim, light enough to drag to wherever the argument is.
void pouf(Mesh& m, V fabric, float r) {
    const Paint cloth{fabric, mat::felt};
    m.lathe({0, 0, 0}, {{r * .90f, .015f}, {r * .99f, .06f}, {r, .20f}, {r * .97f, .34f}}, cloth.tinted(V{.88f}), 16);
    m.lathe({0, 0, 0}, {{r * .97f, .34f}, {r * .99f, .355f}, {r * .93f, .375f}, {r * .55f, .392f}, {0, .396f}}, cloth, 16);
    std::vector<V> rim;
    for (int i = 0; i <= 16; ++i) rim.push_back({r * .985f * std::cos(kPi * i / 8), .345f, r * .985f * std::sin(kPi * i / 8)});
    m.path(rim, .008f, cloth.tinted(V{.6f}), 4);
}

}  // namespace team07::hq
