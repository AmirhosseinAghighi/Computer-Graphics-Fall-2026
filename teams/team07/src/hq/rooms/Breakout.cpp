#include "models/Models.h"
#include "hq/Layout.h"
#include "hq/Scene.h"

namespace team07::hq {
namespace {

void mural(Scene& s) {
    const V lo = kMural.center - kMural.size * .5f, hi = kMural.center + kMural.size * .5f;
    const int wall = s.plane({lo.x, 0, hi.z}, {hi.x - lo.x, 0, 0}, {0, hi.y, 0}, 15.f);
    s.tile(wall, {{0, 0}, {hi.x - lo.x, hi.y}}, print(art::mural), 1);
    Mesh& m = s.chunk("mural relief", 0, true);
    m.box({lo.x - .012f, hi.y / 2, kMural.center.z + .02f}, {.03f, hi.y, .30f}, kBirch.tinted(V{.8f}), West | South | East);
    {
        const auto field = m.at({3.95f, 1.16f, hi.z});
        acousticBaffles(m, 2.0f, 1.72f);
    }
    m.box({kMural.center.x, hi.y - .10f, hi.z + .05f}, {kMural.size.x, .05f, .08f}, kBlackMetal, All);
    m.box({kMural.center.x, hi.y - .128f, hi.z + .05f}, {kMural.size.x - .1f, .006f, .03f}, Paint(V{1.f, .86f, .62f}).lit(1.8f), Bottom);
    m.strip({lo.x + .05f, hi.y - .14f, hi.z + .07f}, {kMural.size.x - .1f, 0, 0}, {0, 0, .03f}, 14.f, Lamps);
    const auto screen = m.at({2.72f, 2.06f, hi.z});
    wallDisplay(m, Show::Net, 1.50f, .86f);
}

void seats(Scene& s) {
    Mesh& m = s.chunk("tiered seating", 0, true);
    tieredSeating(m);
    for (int i = 0; i < 2; ++i) {  // light-mapped treads catch the glow from the riser above
        const Block& t = kTiers[i];
        const V lo = t.center - t.size * .5f, hi = t.center + t.size * .5f;
        const float back = i == 0 ? kTiers[1].center.z + kTiers[1].size.z / 2 : lo.z;
        const int id = s.plane({lo.x, hi.y + .0015f, hi.z}, {t.size.x, 0, 0}, {0, 0, back - hi.z}, 22.f);
        s.tile(id, {{0, 0}, {t.size.x, hi.z - back}}, kBirch.tinted(V{1.02f}), 1);
    }
    Mesh& soft = s.chunk("breakout cushions", 0, true);
    struct Pad { V at; float yaw; V tone; };
    for (const Pad& p : {Pad{{2.55f, .425f, -6.02f}, 3, {.20f, .46f, .36f}}, Pad{{3.42f, .425f, -6.04f}, -4, {.84f, .82f, .70f}}, Pad{{5.55f, .425f, -6.01f}, 5, {.80f, .42f, .18f}},
                         Pad{{6.62f, .425f, -6.05f}, -8, {.20f, .46f, .36f}}, Pad{{5.10f, .805f, -6.72f}, 4, {.36f, .46f, .27f}}, Pad{{6.90f, .805f, -6.76f}, -5, {.84f, .82f, .70f}}}) {
        const auto place = soft.at(p.at, p.yaw);
        soft.puff({0, 0, 0}, {.62f, .09f, .52f}, Paint(p.tone, mat::felt), .32f, 14, 5);
    }
    for (const Pad& p : {Pad{{6.35f, .99f, -7.36f}, 6, {.80f, .42f, .18f}}, Pad{{4.86f, .99f, -7.38f}, -10, {.20f, .46f, .36f}}}) {
        const auto place = soft.at(p.at, p.yaw, -18);
        soft.puff({0, 0, 0}, {.44f, .40f, .14f}, Paint(p.tone, mat::fabric), .48f, 12, 6);
    }
    int i = 0;
    for (const glm::vec3& p : {glm::vec3{4.22f, -4.62f, .27f}, glm::vec3{6.22f, -4.86f, .29f}, glm::vec3{5.38f, -4.02f, .24f}}) {
        const auto place = soft.at({p.x, 0, p.y}, i * 40.f);
        pouf(soft, std::array{V{.24f, .50f, .40f}, V{.80f, .42f, .18f}, V{.82f, .79f, .66f}}[i++], p.z);
    }
}

}  // namespace

void buildBreakout(Scene& s) {
    mural(s);
    seats(s);
    Mesh& table = s.chunk("breakout table", 0, true);
    {
        const auto place = table.at({kLowTable.center.x, 0, kLowTable.center.z}, -8);
        coffeeTable(table, kLowTable.size.x, kLowTable.size.z);
    }
    Mesh& d = s.chunk("breakout detail", 7);
    {
        const auto top = d.at({kLowTable.center.x, .382f, kLowTable.center.z}, -8);
        const auto put = [&](V at, float yaw, auto model) {
            const auto p = d.at(at, yaw);
            model(d);
        };
        put({-.12f, 0, .02f}, 14, [](Mesh& x) { laptop(x, Show::Diff, true, .5f, 11, 110); });
        put({.30f, 0, -.14f}, 0, [](Mesh& x) { mug(x, {.86f, .84f, .78f}, true); });
        put({.24f, 0, .16f}, 30, [](Mesh& x) { stickyNotes(x, 4, 3); });
    }
    {  // company memorabilia on the top step
        const auto shelf = d.at({2.10f, kTiers[2].center.y + kTiers[2].size.y / 2 + .002f, -7.30f});
        {
            const auto p = d.at({0, 0, 0}, 24);
            rat(d);
        }
        {
            const auto p = d.at({.52f, 0, .02f}, -6);
            trophy(d);
        }
        const auto p = d.at({1.05f, .145f, -.10f}, 4, -8);
        framedPrint(d, art::plate, .40f, .20f, V{.12f});
    }
    s.top({kLowTable.center.x, .3815f, kLowTable.center.z}, kLowTable.size.x, kLowTable.size.z, kLowTable.size.z * .46f, kWalnut.tinted(V{1.2f}), -8);
    const auto metres = [](float x, float z) { return glm::vec2{x + kInner, kInner - z}; };
    s.polygon(s.floor, {metres(3.86f, -3.98f), metres(6.70f, -3.80f), metres(6.82f, -5.46f), metres(3.98f, -5.64f)}, Paint(V{1.f, .98f, .92f}, mat::rug), 2, .012f);

    Mesh& green = s.chunk("breakout plants", 0, true);
    {
        const auto place = green.at({kPlants[3].x, 0, kPlants[3].y}, 40);
        fiddleLeafFig(green, 1.82f, {.80f, .78f, .70f});
    }
    {
        const auto place = green.at({kPlants[4].x, 0, kPlants[4].y});
        snakePlant(green, 1.0f, {.20f, .23f, .23f});
    }
    Mesh& lamps = s.chunk("breakout lamps", 0, true);
    for (float x : {4.25f, 6.0f}) {
        const auto place = lamps.at({x, kCeiling, -4.95f});
        pendant(lamps, .80f, .25f, {.10f, .30f, .25f}, .95f);
    }
}

}  // namespace team07::hq
