#include "models/Models.h"
#include "hq/Layout.h"
#include "hq/Scene.h"

namespace team07::hq {
namespace {

// Window openings on the inside wall of one side, in wall metres measured from its left as seen indoors.
std::vector<Scene::Rect> openings(int side) {
    std::vector<Scene::Rect> holes;
    visitWindows([&](const Window& w) {
        if (w.side == side) holes.push_back({{kInner - w.center - w.half, kSill}, {kInner - w.center + w.half, kLintel}});
    });
    return holes;
}

void walls(Scene& s) {
    const V up{0, kCeiling, 0};
    const Paint white{V{.90f, .88f, .82f}, mat::plaster, 3.2f}, brick{V{1.05f}, mat::brick, 1.05f};
    const Paint slate{V{.34f, .40f, .38f}, mat::plaster, 3.2f}, felt{V{.115f, .15f, .14f}, mat::felt, 1.0f};
    const Paint tileWork{V{.98f}, mat::subway, .92f}, green{V{.24f, .42f, .35f}, mat::plaster, 3.2f};
    for (int side = 0; side < 4; ++side) {
        const V left = facePoint(side, kInner, 0, kInner), right = facePoint(side, -kInner, 0, kInner);
        const int id = s.plane(left, right - left, up, 13.f);
        const auto holes = openings(side);
        const auto area = [&](float from, float to, float low, float high, const Paint& p) {  // along-coordinates
            s.tile(id, {{kInner - to, low}, {kInner - from, high}}, p, 1, holes);
        };
        if (side == 0) {
            const float a = kFeature.center.x - kFeature.size.x / 2, b = kFeature.center.x + kFeature.size.x / 2;
            area(-kInner, a, 0, kCeiling, slate);
            area(a, b, 0, kCeiling, felt);
            area(b, kInner, 0, kCeiling, white);
        } else if (side == 1) {  // east; along = -z
            const float kitchen = -2.50f;
            area(-kInner, kitchen, 0, .95f, slate);
            area(-kInner, kitchen, .95f, 1.41f, tileWork);
            area(-kInner, kitchen, 1.41f, kCeiling, brick);
            area(kitchen, kInner, 0, kCeiling, white);
        } else if (side == 2) {  // back; along = -x
            area(-kInner, -1.55f, 0, kCeiling, white);
            area(-1.55f, 3.63f, 0, kCeiling, white);
            area(3.63f, kInner, 0, kCeiling, green);
        } else {
            area(-kInner, kInner, 0, kCeiling, brick);
        }
    }
}

void floorAndCeiling(Scene& s) {
    const float w = 2 * kInner;
    // Six 2.6 m saw-cut concrete slabs each way.
    s.floor = s.plane({-kInner, .007f, kInner}, {w, 0, 0}, {0, 0, -w}, 21.f);
    const Scene::Rect hole{{kHoleLeft + kInner, kInner - kHoleFront}, {kHoleRight + kInner, kInner - kHoleBack}};
    s.tile(s.floor, {{0, 0}, {w, w}}, Paint(V{.92f, .91f, .89f}, mat::concrete, w / 6), 0, {hole});
    const int ceiling = s.plane({-kInner, kCeiling, -kInner}, {w, 0, 0}, {0, 0, w}, 9.f);
    const Scene::Rect shaft{{kHoleLeft + kInner, kHoleBack + kInner}, {kHoleRight + kInner, kHoleFront + kInner}};
    s.tile(ceiling, {{0, 0}, {w, w}}, Paint(V{.60f, .57f, .53f}, mat::concrete, 3.9f), 1, {shaft});
}

void windows(Scene& s) {
    Mesh& m = s.chunk("windows", 0, true);
    visitWindows([&](const Window& w) {
        const auto place = m.at(facePoint(w.side, w.center, 0, kInner), w.side * 90.f);
        windowFrame(m, w.half, kSill, kLintel, .19f);
    });
    // Skirting, broken by the two doors in the wall line.
    Mesh& trim = s.chunk("skirting");
    for (int side = 0; side < 4; ++side) {
        const auto place = trim.at(V{0.f}, side * 90.f);
        for (int i = 0; i < 12; ++i) trim.box({-kInner + (i + .5f) * kInner / 6, .05f, kInner - .010f}, {kInner / 6, .10f, .020f}, Paint(kCharcoal), North | Top);
    }
}

void stairGuard(Scene& s) {
    Mesh& m = s.chunk("balustrade");
    {
        const auto east = m.at({kHoleRight, 0, kHoleFront}, 90);
        balustrade(m, kHoleFront - kHoleBack);
    }
    {
        const auto west = m.at({kHoleLeft, 0, kHoleBack}, -90);
        balustrade(m, kHoleFront - kHoleBack);
    }
    const auto back = m.at({kHoleRight, 0, kHoleBack}, 180);
    balustrade(m, kHoleRight - kHoleLeft);
}

}  // namespace

void buildShell(Scene& s) {
    floorAndCeiling(s);
    walls(s);
    windows(s);
    Mesh& joists = s.chunk("ceiling structure");
    ceilingStructure(joists, kCeiling);
    ventilation(s.chunk("ventilation"));
    Mesh& posts = s.chunk("columns", 0, true);
    for (size_t i = 0; i < kColumns.size(); ++i) {
        const auto place = posts.at({kColumns[i].x, 0, kColumns[i].y});
        column(posts, i % 2 == 1, kCeiling);
    }
    stairGuard(s);
}

}  // namespace team07::hq
