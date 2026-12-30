#include "hq/Layout.h"

namespace team07::hq {

Room roomAt(V p) {
    if (std::abs(p.x) > kInner + .1f || std::abs(p.z) > kInner + .1f) return Room::Outside;
    if (p.x < kCeoEast && p.z < kCeoSouth) return Room::Richard;
    if (p.x > kConWest && p.z > kConNorth && p.z < kConSouth) return Room::Conference;
    return Room::Floor;
}

// The plot shares 400 boxes, so furniture that visitors cannot squeeze between shares one.
std::vector<Block> colliders() {
    std::vector<Block> boxes;
    const auto add = [&](float west, float east, float north, float south, float height, float base = 0) {
        boxes.push_back({{(west + east) / 2, (base + height) / 2, (north + south) / 2}, {east - west, height - base, south - north}});
    };
    const auto solid = [&](const Block& b, float height) {
        add(b.center.x - b.size.x / 2, b.center.x + b.size.x / 2, b.center.z - b.size.z / 2, b.center.z + b.size.z / 2, height, height > b.size.y + .3f ? 0 : b.center.y - b.size.y / 2);
    };
    for (const Pane& p : kPanes)
        add(std::min(p.start.x, p.end.x) - .03f, std::max(p.start.x, p.end.x) + .03f, std::min(p.start.z, p.end.z) - .03f, std::max(p.start.z, p.end.z) + .03f, kGlassTop);
    for (size_t i = 0; i < kColumns.size(); ++i) {
        const float r = i % 2 ? .09f : .18f;
        if (i == 1) add(1.75f, 2.48f, 2.63f, 3.22f, 1.10f);  // with the deployment kiosk beside it
        else add(kColumns[i].x - r, kColumns[i].x + r, kColumns[i].y - r, kColumns[i].y + r, 3);
    }
    for (const Island& i : kIslands) {
        solid({{i.center.x, 0, i.center.y}, {i.width, 0, i.depth}}, 1.05f);
        solid({{i.center.x, 0, i.center.y}, {2.02f, 0, 2.62f}}, 1.05f);  // chairs on both sides
    }
    add(4.58f, 6.88f, -2.31f, .41f, 1.0f);  // conference table and the chairs along it
    add(5.31f, 5.73f, .77f, 1.19f, 1.0f);
    add(-6.44f, -4.66f, -7.34f, -6.05f, 1.0f);  // Richard's desk and chair
    solid(kSideboard, .74f);
    solid({{kGuestChair.x, 0, kGuestChair.y}, {.44f, 0, .44f}}, 1.f);
    add(7.02f, 7.80f, 2.64f, 7.55f, 1.94f);  // refrigerator and kitchen run
    solid(kKitchenIsland, 1.06f);
    add(4.22f, 4.60f, 4.46f, 6.78f, .9f);  // stools
    solid({{kBins.x, 0, kBins.y}, {1.02f, 0, .40f}}, .7f);
    for (const Block& b : kTiers) solid(b, b.center.y + b.size.y / 2);
    solid(kLowTable, .62f);  // taller than a step, so nobody ends up standing on the laptop
    add(-5.11f, -1.18f, 6.52f, 7.80f, .9f);  // sofa and the plants at its end
    solid(kSofaReturn, .9f);
    solid(kLoungeTable, .62f);
    solid(kArmchair, .9f);
    solid(kPingPong, .92f);
    solid(kBench, 1.3f);
    solid(kRack, 2.04f);
    solid(kDisplayCase, 1.1f);
    solid({{kGong.x, 0, kGong.y}, {.40f, 0, .96f}}, 1.2f);
    return boxes;
}

}  // namespace team07::hq
