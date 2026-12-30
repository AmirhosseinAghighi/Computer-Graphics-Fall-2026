#include "models/Models.h"
#include "hq/Layout.h"
#include "hq/Scene.h"

namespace team07::hq {
namespace {

const float kRunStart = kKitchenRun.center.z - kKitchenRun.size.z / 2;

// Everything on the wall run is placed in the run's own frame: +x along the wall, +z into the room.
void wallRun(Scene& s) {
    const float length = kKitchenRun.size.z, top = kKitchenRun.size.y;
    const V origin{kKitchenRun.center.x, 0, kRunStart};
    {
        Mesh& m = s.chunk("kitchen run", 0, true);
        const auto frame = m.at(origin, -90);
        kitchenCounter(m, length, kKitchenRun.size.x, top);
        const auto wall = m.at({0, 0, -.22f});
        kitchenShelves(m, length);
        const auto sign = m.at({length * .54f, 2.70f, .02f});
        eatSign(m);
        m.strip({-.40f, -.13f, .06f}, {.80f, 0, 0}, {0, .26f, 0}, 2.4f, Lamps);
    }
    s.top({kKitchenRun.center.x - .012f, top + .001f, kKitchenRun.center.z}, length + .02f, kKitchenRun.size.x + .03f, .01f, Paint(V{.88f, .87f, .84f}, mat::plaster), 90);
    {
        Mesh& m = s.chunk("kitchen machines", 0, true);
        const auto frame = m.at(origin + V{0, top + .003f, 0}, -90);
        const auto put = [&](V at, float yaw, auto model) {
            const auto p = m.at(at, yaw);
            model(m);
        };
        put({1.02f, 0, .02f}, 0, espressoMachine);
        put({1.62f, 0, -.04f}, 0, coffeeGrinder);
        put({.34f, 0, -.10f}, 6, microwave);
    }
    Mesh& d = s.chunk("kitchen counter detail", 7.5f);
    const auto frame = d.at(origin + V{0, top + .003f, 0}, -90);
    const auto put = [&](V at, float yaw, auto model) {
        const auto p = d.at(at, yaw);
        model(d);
    };
    put({2.62f, 0, .02f}, 0, faucetAndSink);
    put({2.10f, 0, -.12f}, 0, paperTowels);
    put({3.42f, 0, -.10f}, 0, cerealDispensers);
    put({3.86f, 0, .06f}, -20, fruitBowl);
    put({1.84f, 0, .12f}, 12, [](Mesh& m) { snackBox(m, 5, {.13f, .21f, .07f}); });  // the beans
    put({1.50f, 0, .20f}, 30, [](Mesh& m) { mug(m, {.18f, .42f, .36f}, false); });
}

void shelves(Scene& s) {
    const V origin{kInner - .13f, 0, kRunStart};
    Mesh& m = s.chunk("kitchen shelf goods", 11, true);
    const auto frame = m.at(origin, -90);
    const auto put = [&](float x, int shelf, float yaw, auto model) {
        const auto p = m.at({x, std::array{1.439f, 1.859f, 2.279f}[shelf], .02f}, yaw);
        model(m);
    };
    const std::array<V, 5> glaze{V{.86f, .85f, .79f}, V{.18f, .42f, .36f}, V{.80f, .40f, .20f}, V{.20f, .23f, .25f}, V{.52f, .62f, .58f}};
    for (int i = 0; i < 7; ++i) put(.18f + i * .115f, 0, i * 53.f, [&](Mesh& x) { mug(x, glaze[(i * 3) % 5], false); });
    for (int i = 0; i < 4; ++i) put(.21f + i * .13f, 0, i * 71.f, [&](Mesh& x) {  // a second storey of mugs
        const auto up = x.at({0, .091f, 0});
        mug(x, glaze[(i * 2 + 1) % 5], false);
    });
    for (int i = 0; i < 9; ++i) put(1.18f + i * .155f, 0, (i * 37 % 11) - 5.f, [&](Mesh& x) { snackBox(x, i % 8, {.125f, .19f + .02f * (i % 3), .07f}); });
    for (int i = 0; i < 5; ++i) put(2.76f + i * .12f, 0, 0, [&](Mesh& x) { bottle(x, std::array{V{.20f, .42f, .26f}, V{.62f, .36f, .14f}, V{.60f, .72f, .74f}}[i % 3], .26f + .02f * (i % 2), .038f, nullptr); });
    put(3.50f, 0, 0, [](Mesh& x) { bottle(x, {.80f, .55f, .20f}, .31f, .046f, nullptr); });
    for (int i = 0; i < 4; ++i) put(3.68f + i * .10f, 0, i * 20.f, [&](Mesh& x) { beverageCan(x, glaze[(i + 1) % 5]); });
    for (int i = 0; i < 12; ++i) put(.22f + i * .16f, 1, (i * 29 % 9) - 4.f, [&](Mesh& x) { snackBox(x, (i * 5 + 2) % 8, {.13f, .20f + .025f * (i % 3), .07f}); });
    put(2.38f, 1, 0, deskPlant);
    put(2.62f, 1, 0, [](Mesh& x) { bookRow(x, .28f, .22f, 0); });
    for (int i = 0; i < 8; ++i) put(2.92f + i * .13f, 1, i * 11.f, [&](Mesh& x) { bottle(x, std::array{V{.62f, .36f, .14f}, V{.20f, .42f, .26f}, V{.72f, .20f, .14f}}[i % 3], .22f + .03f * (i % 3), .034f, nullptr); });
    // Top shelf: things nobody can reach but everybody ordered.
    for (int i = 0; i < 3; ++i) put(.24f + i * .11f, 2, 14.f - i * 9, [](Mesh& x) { bottle(x, {.80f, .55f, .20f}, .27f, .040f, &art::tres); });  // three commas
    for (int i = 0; i < 6; ++i) put(3.0f + i * .17f, 2, (i * 17 % 7) - 3.f, [&](Mesh& x) { snackBox(x, (i * 3 + 1) % 8, {.15f, .22f, .09f}); });
}

void island(Scene& s) {
    Mesh& m = s.chunk("kitchen island", 0, true);
    {
        const auto place = m.at({kKitchenIsland.center.x, 0, kKitchenIsland.center.z}, 180);
        kitchenIsland(m, kKitchenIsland.size);
    }
    s.top({kKitchenIsland.center.x, kKitchenIsland.size.y + .001f, kKitchenIsland.center.z}, kKitchenIsland.size.z, kKitchenIsland.size.x, .02f, Paint(V{.90f, .89f, .86f}, mat::plaster), 90);
    for (size_t i = 0; i < kStools.size(); ++i) {
        const auto place = m.at({kStools[i].x, 0, kStools[i].y}, -90 + std::array{4.f, -9.f, 6.f, 38.f}[i]);
        counterStool(m);
    }
    Mesh& d = s.chunk("kitchen island detail", 7);
    const auto top = d.at({kKitchenIsland.center.x, kKitchenIsland.size.y + .003f, kKitchenIsland.center.z});
    const auto put = [&](V at, float yaw, auto model) {
        const auto p = d.at(at, yaw);
        model(d);
    };
    put({-.12f, 0, -.72f}, 96, takeaway);
    put({.10f, 0, .72f}, 0, fruitBowl);
    put({-.16f, 0, -.12f}, 60, [](Mesh& x) { mug(x, {.80f, .40f, .20f}, true); });
    put({-.10f, 0, .28f}, -80, [](Mesh& x) { paperStack(x, art::article, 1); });
    put({.20f, 0, -.30f}, 0, [](Mesh& x) { bottle(x, {.60f, .72f, .74f}, .27f, .036f, nullptr); });
}

}  // namespace

void buildKitchen(Scene& s) {
    wallRun(s);
    shelves(s);
    island(s);
    Mesh& m = s.chunk("kitchen fridge and bins", 0, true);
    {
        const auto place = m.at({kFridge.center.x, 0, kFridge.center.z}, -90);
        refrigerator(m, {kFridge.size.z, kFridge.size.y, kFridge.size.x});
    }
    {
        const auto place = m.at({kBins.x, 0, kBins.y}, 180);
        recyclingBins(m);
    }
    {
        const auto place = m.at({5.75f, 1.62f, kInner}, 180);
        breakGlassTequila(m);
    }
    Mesh& lamps = s.chunk("kitchen lamps", 0, true);
    int i = 0;
    for (float z : {4.72f, 5.58f, 6.44f}) {
        const auto place = lamps.at({kKitchenIsland.center.x - .05f, kCeiling, z});
        wickerGlobe(lamps, std::array{.74f, .92f, .80f}[i], std::array{.20f, .23f, .19f}[i], .78f);
        ++i;
    }
    // Ping-pong, the traditional use of venture capital.
    Mesh& play = s.chunk("ping pong", 0, true);
    {
        const auto place = play.at({kPingPong.center.x, 0, kPingPong.center.z}, 0);
        pingPongTable(play, kPingPong.size);
    }
    for (float x : {.72f, 1.88f}) {
        const auto place = play.at({x, kCeiling, kPingPong.center.z});
        pendant(play, .78f, .24f, {.62f, .20f, .10f}, .85f);
    }
}

}  // namespace team07::hq
