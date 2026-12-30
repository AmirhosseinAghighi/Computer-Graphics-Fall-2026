#include "models/Models.h"
#include "hq/Layout.h"
#include "hq/Scene.h"

namespace team07::hq {
namespace {

// Each person's half-metre of civilisation. Origin on the desk top at the middle of the seat's half,
// the sitter at +z looking at -z.
struct Workplace {
    Mesh& big;    // screens, chair, anything with a silhouette
    Mesh& small;  // close-up detail, dropped with distance
    int id;

    void screen(Show show, V at, float yaw, const ScreenStyle& style, float phase = 0) const {
        const auto p = big.at(at, yaw);
        monitor(big, show, style, phase, id);
    }
    template <class Model>
    void put(V at, float yaw, Model model) const {
        const auto p = small.at(at, yaw);
        model(small);
    }
    template <class Model>
    void onFloor(V at, float yaw, Model model) const {
        const auto p = big.at(at + V{0, -kDeskY, 0}, yaw);
        model(big);
    }
};

void nameplate(Mesh& m, const Region& art) {
    m.bevel({0, .022f, 0}, {.17f, .044f, .012f}, .003f, kBlackMetal);
    m.quad({-.082f, .002f, .0065f}, {.164f, 0, 0}, {0, .040f, 0}, print(art));
}

void gilfoyle(const Workplace& w) {
    w.screen(Show::Anton, {-.02f, 0, -.16f}, 2, {.56f, .60f, kBlack, true}, 0);
    w.screen(Show::Log, {.50f, 0, -.10f}, -24, {.50f, .60f, kBlack, true}, .4f);
    {
        const auto p = w.big.at({-.02f, .37f, -.16f}, 2);
        monitor(w.big, Show::Btc, {.50f, .44f, kBlack, true}, 0, w.id);
    }
    w.put({.02f, 0, .17f}, 1, [](Mesh& m) { keyboard(m, {.05f, .05f, .055f}, true); });
    w.put({.30f, 0, .19f}, -6, [](Mesh& m) {
        m.slab({0, .0015f, -.01f}, .20f, .22f, .003f, .015f, Paint(V{.045f}), Paint(V{.03f}), 2);
        const auto on = m.at({0, .003f, 0});
        mouse(m, {.08f, .08f, .085f});
    });
    w.put({-.50f, 0, .15f}, 0, chessSet);
    w.put({-.62f, 0, -.21f}, 10, antonNode);
    w.put({.60f, 0, .20f}, -30, [](Mesh& m) { headphones(m, {.07f, .07f, .075f}); });
    w.put({.245f, 0, -.02f}, 0, [](Mesh& m) { mug(m, {.06f, .06f, .065f}, true); });
    w.put({-.23f, 0, .335f}, 0, [](Mesh& m) { nameplate(m, art::gil); });
    w.put({-.43f, 0, -.25f}, 0, [](Mesh& m) {
        // Black candles. For the servers.
        for (int i = 0; i < 3; ++i) {
            const V at{i * .045f, 0, (i % 2) * .03f};
            m.lathe(at, {{.019f, 0}, {.018f, .03f + i * .022f}, {.012f, .032f + i * .022f}, {0, .029f + i * .022f}}, Paint(V{.06f, .05f, .055f}).shine(), 8);
            m.led(at + V{0, .046f + i * .022f, 0}, {.004f, 0, 0}, {0, .010f, 0}, {1.f, .62f, .20f}, 5.f + i, i * .4f);
        }
    });
    w.onFloor({-.52f, 0, -.05f}, 0, [](Mesh& m) { desktopTower(m, false); });
    w.onFloor({.0f, 0, .74f}, -14, [](Mesh& m) { taskChair(m, {.085f, .088f, .095f}, true); });
}

void dinesh(const Workplace& w) {
    {
        const auto p = w.big.at({-.06f, 0, -.13f}, 3);
        monitor(w.big, Show::Code, {.88f, .42f, {.62f, .63f, .65f}, false}, .2f, w.id);
        w.big.box({0, .535f, .005f}, {.46f, .016f, .035f}, Paint(V{1.f, .93f, .80f}).lit(1.3f), All);  // monitor light bar
        w.big.lamp({0, .52f, .04f}, .10f, Lamps, {0, -1, .5f});
    }
    w.screen(Show::Chat, {.56f, 0, -.08f}, -26, {.46f, .60f, {.62f, .63f, .65f}, true}, 0);
    w.put({-.05f, 0, .18f}, 0, [](Mesh& m) {
        m.slab({.10f, .0015f, 0}, .80f, .29f, .003f, .02f, Paint(V{.42f, .10f, .16f}, mat::felt), Paint(V{.3f, .07f, .1f}), 2);
        const auto on = m.at({0, .003f, 0});
        keyboard(m, {.86f, .85f, .82f}, false);
        const auto beside = m.at({.30f, 0, .02f}, -8);
        mouse(m, {.90f, .89f, .87f});
    });
    w.put({-.63f, 0, .02f}, 24, goldChain);
    w.put({-.60f, 0, .24f}, 32, [](Mesh& m) {
        const auto lean = m.at({0, .055f, 0}, 0, -12);
        m.bevel({0, 0, 0}, {.10f, .11f, .010f}, .003f, Paint(V{.86f, .64f, .28f}).shine());
        m.quad({-.043f, -.047f, .0055f}, {.086f, 0, 0}, {0, .094f, 0}, print(art::photo));
    });
    w.put({.63f, 0, .21f}, -40, [](Mesh& m) { headphones(m, {.62f, .07f, .11f}); });
    w.put({-.66f, 0, -.22f}, 0, [](Mesh& m) { deskLamp(m, {.72f, .10f, .12f}); });
    w.put({-.44f, 0, .335f}, 0, [](Mesh& m) { nameplate(m, art::dinesh); });
    w.put({.44f, 0, .31f}, 15, [](Mesh& m) { mug(m, {.82f, .30f, .20f}, true); });
    w.onFloor({.52f, 0, -.05f}, 0, [](Mesh& m) { desktopTower(m, true); });
    w.onFloor({.02f, 0, .78f}, 16, racingChair);
}

// Laptop person with a sticker problem.
void stickerFan(const Workplace& w) {
    w.screen(Show::Diff, {.24f, 0, -.12f}, -8, {.56f}, .3f);
    w.put({-.34f, 0, .02f}, 22, [&](Mesh& m) { laptop(m, Show::Code, true, .6f, w.id); });
    w.put({.20f, 0, .19f}, -4, [](Mesh& m) { keyboard(m, {.70f, .71f, .72f}, false); });
    w.put({.44f, 0, .19f}, 0, [](Mesh& m) { mouse(m, {.85f, .85f, .85f}); });
    w.put({.60f, 0, .02f}, 0, [](Mesh& m) { beverageCan(m, {.50f, .75f, .20f}); });
    w.put({.66f, 0, -.06f}, 0, [](Mesh& m) { beverageCan(m, {.50f, .75f, .20f}); });
    w.put({-.62f, 0, .22f}, 15, [](Mesh& m) { stickyNotes(m, 5, 2); });
    w.onFloor({.10f, 0, .80f}, 26, [](Mesh& m) { taskChair(m, {.30f, .40f, .42f}, false); });
}

// Vertical monitor, horizontal lifestyle: last night's dinner is still here.
void nightShift(const Workplace& w) {
    ScreenStyle tall{.60f, .58f};
    tall.portrait = true;
    w.screen(Show::Log, {-.34f, 0, -.12f}, 12, tall, .7f);
    w.screen(Show::Code, {.20f, 0, -.15f}, -5, {.58f}, .1f);
    w.put({.08f, 0, .19f}, 3, [](Mesh& m) { keyboard(m, {.12f, .12f, .13f}, false); });
    w.put({.33f, 0, .19f}, 0, [](Mesh& m) { mouse(m, {.12f, .12f, .13f}); });
    w.put({.60f, 0, .16f}, -62, takeaway);
    w.put({-.55f, 0, .20f}, 0, [](Mesh& m) { mug(m, {.88f, .86f, .78f}, true); });
    w.put({-.42f, 0, .25f}, 0, [](Mesh& m) { mug(m, {.32f, .42f, .55f}, false); });
    w.onFloor({-.06f, 0, .72f}, -24, [](Mesh& m) {
        taskChair(m, {.15f, .16f, .17f}, false);
        const auto over = m.at({0, 1.10f, .275f});
        hoodie(m, {.80f, .36f, .22f});
    });
    w.onFloor({.55f, 0, .12f}, 24, [](Mesh& m) { backpack(m, {.20f, .24f, .34f}); });
}

void minimalist(const Workplace& w) {
    w.screen(Show::Wallpaper, {0, 0, -.12f}, 0, {.66f, .56f, {.80f, .81f, .82f}}, 0);
    w.put({0, 0, .18f}, 0, [](Mesh& m) { keyboard(m, {.88f, .88f, .87f}, false); });
    w.put({.26f, 0, .18f}, 0, [](Mesh& m) { mouse(m, {.93f, .93f, .92f}); });
    w.put({-.58f, 0, -.12f}, 0, deskPlant);
    w.put({.56f, 0, .02f}, 0, [](Mesh& m) { paperStack(m, art::paper, 4); });
    w.put({.60f, 0, -.22f}, 180, [](Mesh& m) {  // Jared's corner of positivity
        const auto lean = m.at({0, .10f, 0}, 180, -10);
        framedPrint(m, art::jared, .22f, .18f, V{.80f, .66f, .42f});
    });
    w.put({-.40f, 0, -.20f}, 0, penCup);
    w.onFloor({0, 0, .70f}, 0, [](Mesh& m) { taskChair(m, {.62f, .60f, .52f}, false); });
    w.onFloor({-.52f, 0, -.02f}, 0, drawerPedestal);
}

// Jian-Yang's vision lab. The classifier listens to nobody.
void visionLab(const Workplace& w) {
    w.screen(Show::Code, {-.36f, 0, -.12f}, 16, {.52f}, .55f);
    w.put({.20f, 0, -.02f}, -10, [&](Mesh& m) {  // the demo tablet on its stand
        m.slab({0, .006f, 0}, .16f, .14f, .012f, .02f, kChrome, kChrome, 2);
        m.tube({0, .01f, -.03f}, {0, .12f, -.05f}, .010f, .010f, kChrome, 6);
        const auto face = m.at({0, .165f, -.02f}, 0, -14);
        m.bevel({0, 0, -.005f}, {.37f, .26f, .012f}, .005f, Paint(kBlack).shine(), All);
        m.display(Show::SeeFood, {-.172f, -.117f, .0018f}, {.344f, 0, 0}, {0, .234f, 0}, 0, w.id);
    });
    w.put({.20f, 0, .22f}, 0, [](Mesh& m) {  // training data
        m.lathe({0, 0, 0}, {{.06f, 0}, {.095f, .012f}, {.092f, .014f}, {.055f, .005f}, {0, .005f}}, Paint(kIvory).shine(), 14);
        m.puff({0, .026f, 0}, {.165f, .040f, .058f}, Paint(V{.80f, .53f, .25f}), .8f, 10, 6);
        m.puff({0, .038f, 0}, {.180f, .032f, .030f}, Paint(V{.62f, .20f, .11f}).shine(), .7f, 10, 6);
        std::vector<V> mustard;
        for (int i = 0; i <= 12; ++i) mustard.push_back({-.07f + i * .0117f, .056f, .006f * std::sin(i * 1.7f)});
        m.path(mustard, .0032f, Paint(V{.95f, .75f, .10f}), 4);
    });
    w.put({-.34f, 0, .20f}, 6, [](Mesh& m) { keyboard(m, {.16f, .16f, .17f}, false); });
    w.put({.58f, 0, .10f}, -20, [](Mesh& m) { snackBox(m, 6, {.11f, .19f, .05f}); });
    w.put({.62f, 0, .26f}, 8, [](Mesh& m) { stickyNotes(m, 3, 1); });
    w.onFloor({-.12f, 0, .84f}, 34, [](Mesh& m) { taskChair(m, {.44f, .26f, .20f}, false); });
    w.onFloor({.55f, 0, -.02f}, 0, drawerPedestal);
}

void coolHeaded(const Workplace& w) {
    w.screen(Show::Weissman, {-.28f, 0, -.12f}, 9, {.54f}, 0);
    w.screen(Show::Net, {.30f, 0, -.12f}, -9, {.54f}, .5f);
    w.put({-.02f, 0, .19f}, 0, [](Mesh& m) { keyboard(m, {.24f, .25f, .26f}, false); });
    w.put({.24f, 0, .19f}, 0, [](Mesh& m) { mouse(m, {.24f, .25f, .26f}); });
    w.put({-.63f, 0, .06f}, 38, deskFan);
    w.put({.63f, 0, .14f}, 0, [](Mesh& m) { bottle(m, {.22f, .55f, .60f}, .24f, .035f, nullptr); });
    w.put({-.42f, 0, .24f}, -20, [](Mesh& m) { stickyNotes(m, 7, 4); });
    w.put({.50f, 0, .26f}, 0, [](Mesh& m) { penCup(m); });
    w.onFloor({.08f, 0, .76f}, -30, [](Mesh& m) { taskChair(m, {.24f, .33f, .28f}, false); });
}

void mapMaker(const Workplace& w) {
    w.screen(Show::Net, {.05f, 0, -.13f}, -2, {.74f, .54f}, .2f);
    w.put({-.50f, 0, -.02f}, 34, [&](Mesh& m) { laptop(m, Show::Diff, false, .8f, w.id, 116); });
    w.put({.06f, 0, .19f}, 0, [](Mesh& m) { keyboard(m, {.80f, .80f, .78f}, false); });
    w.put({.32f, 0, .19f}, 0, [](Mesh& m) { mouse(m, {.80f, .80f, .78f}); });
    w.put({.60f, 0, -.05f}, 0, deskPlant);
    w.put({.56f, 0, .20f}, 0, [](Mesh& m) { headphones(m, {.90f, .55f, .20f}); });
    w.put({-.50f, 0, .26f}, 0, [](Mesh& m) { mug(m, {.90f, .72f, .30f}, true); });
    w.put({.36f, 0, -.24f}, 0, [](Mesh& m) { bookRow(m, .24f, .19f, 0); });
    w.onFloor({-.10f, 0, .72f}, 12, [](Mesh& m) { taskChair(m, {.33f, .36f, .40f}, false); });
    w.onFloor({-.50f, 0, .16f}, -20, [](Mesh& m) { backpack(m, {.58f, .30f, .16f}); });
}

void debugBench(Scene& s) {
    Mesh& m = s.chunk("debug bench", 0, true);
    const auto place = m.at({kBench.center.x, 0, kBench.center.z});
    standingDesk(m, kBench.size.x, kBench.size.z, kBench.size.y);
    Mesh& d = s.chunk("debug detail", 6.5f);
    const auto top = d.at({kBench.center.x, kBench.size.y, kBench.center.z});
    const auto put = [&](V at, float yaw, auto model) {
        const auto p = d.at(at, yaw);
        model(d);
    };
    put({-.18f, 0, .12f}, 4, debugBoard);
    put({.44f, 0, -.16f}, -8, oscilloscope);
    put({-.86f, 0, -.10f}, 14, [](Mesh& x) { monitor(x, Show::Log, {.54f}, .25f, 8); });
    put({-.84f, 0, .20f}, 8, [](Mesh& x) { keyboard(x, {.20f, .20f, .21f}, false); });
    put({-.36f, 0, -.22f}, 0, [](Mesh& x) { deskLamp(x, {.92f, .72f, .16f}); });
    put({.86f, 0, .06f}, 20, [](Mesh& x) { hooliBox(x); });
    put({1.16f, 0, -.16f}, 0, penCup);
    put({.72f, 0, .24f}, -14, [](Mesh& x) { paperStack(x, art::notebook, 3); });
    const auto stool = m.at({.10f, 0, .72f}, 20);
    counterStool(m);
}

}  // namespace

void buildEngineering(Scene& s) {
    using Owner = void (*)(const Workplace&);
    constexpr std::array<Owner, 8> owners{gilfoyle, dinesh, stickerFan, nightShift, minimalist, visionLab, coolHeaded, mapMaker};
    for (size_t i = 0; i < kIslands.size(); ++i) {
        const Island& island = kIslands[i];
        const bool dark = i == 0;
        {
            Mesh& m = s.chunk(dark ? "island south" : "island north", 0, true);
            const auto place = m.at({island.center.x, 0, island.center.y});
            benchDesk(m, island.width, island.depth, dark);
        }
        s.top({island.center.x, kDeskY, island.center.y}, island.width, island.depth, .03f, dark ? kWalnut.tinted(V{.88f}) : kOak);
        for (int k = 0; k < 4; ++k) {
            const int id = static_cast<int>(i) * 4 + k;
            const Seat place = seat(id);
            Mesh& big = s.chunk("desk " + std::to_string(id), 0, true);
            Mesh& small = s.chunk("desk detail " + std::to_string(id), id < 2 ? 7.f : 5.f);
            const V origin{place.desk.x, kDeskY + .001f, place.desk.y};
            const auto a = big.at(origin, place.yaw);
            const auto b = small.at(origin, place.yaw);
            owners[id]({big, small, id});
        }
        Mesh& lamps = s.chunk(dark ? "island lamps south" : "island lamps north", 0, true);
        for (float x : {-.80f, .80f}) {
            const auto p = lamps.at({island.center.x + x, kCeiling, island.center.y});
            pendant(lamps, .94f, .21f, {.12f, .13f, .135f}, 1.0f);
        }
    }
    debugBench(s);
    {
        Mesh& m = s.chunk("gong", 0, true);
        const auto place = m.at({kGong.x, 0, kGong.y}, 90);
        gongFrame(m);
    }
    Mesh& back = s.chunk("back wall", 0, true);
    {
        const auto door = back.at({.18f, 0, -kInner});
        hamelinDoor(back);
    }
    {
        const auto rack = back.at({kRack.center.x, 0, kRack.center.z});
        serverRack(back, kRack.size);
    }
    {
        const auto kiosk = back.at({kKiosk.center.x, 0, kKiosk.center.z});
        deploymentKiosk(back);
    }
    // Things pinned to the concrete columns.
    Mesh& boards = s.chunk("aisle boards", 9);
    {
        const auto p = boards.at({kColumns[0].x, 1.72f, kColumns[0].y + .184f});
        kanbanBoard(boards, .34f, .56f);
    }
    const auto p = boards.at({kColumns[2].x, 1.70f, kColumns[2].y + .184f});
    framedPrint(boards, art::alwaysblue, .28f, .24f, V{.12f});
}

}  // namespace team07::hq
