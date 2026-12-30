#include "models/Models.h"
#include "hq/Layout.h"
#include "hq/Scene.h"
#include "hq/rooms/GlassWalls.h"

namespace team07::hq {
namespace {

// A programmer who accidentally became a chief executive. He sits with his back to the window,
// looking at the door, in case he has to leave through it.
void desk(Scene& s) {
    Mesh& m = s.chunk("founder desk", 0, true);
    {
        const auto place = m.at({kRichardDesk.center.x, 0, kRichardDesk.center.z}, 180);
        executiveDesk(m, kRichardDesk.size);
    }
    {
        const auto place = m.at({kRichardChair.x, 0, kRichardChair.y}, 172);
        taskChair(m, {.16f, .20f, .27f}, true);
        const auto over = m.at({0, 1.10f, .275f});
        hoodie(m, {.34f, .36f, .40f});
    }
    {
        const auto place = m.at({kGuestChair.x, 0, kGuestChair.y}, -14);
        conferenceChair(m, {.62f, .56f, .42f});
    }
    s.top({kRichardDesk.center.x, kDeskY + .001f, kRichardDesk.center.z}, kRichardDesk.size.x, kRichardDesk.size.z, .05f, kWalnut);

    Mesh& d = s.chunk("founder desk detail", 7);
    const auto top = d.at({kRichardDesk.center.x, kDeskY + .003f, kRichardDesk.center.z}, 180);
    const auto put = [&](V at, float yaw, auto model) {
        const auto p = d.at(at, yaw);
        model(d);
    };
    put({.02f, 0, .10f}, 4, [](Mesh& x) { laptop(x, Show::Weissman, true, .3f, 9, 112); });
    put({-.66f, 0, -.20f}, 28, [](Mesh& x) { deskLamp(x, {.10f, .30f, .25f}, Task); });
    put({-.44f, 0, .12f}, 0, paperChaos);
    put({.40f, 0, .16f}, -12, [](Mesh& x) { paperStack(x, art::notebook, 2); });
    put({.58f, 0, -.22f}, 10, deskPhone);
    put({.70f, 0, .20f}, -20, [](Mesh& x) { mug(x, {.86f, .84f, .78f}, true); });
    put({.36f, 0, -.24f}, 0, penCup);
    put({-.24f, 0, -.30f}, 180, [](Mesh& x) {
        const auto lean = x.at({0, .075f, 0}, 0, -12);
        framedPrint(x, art::hostel, .13f, .12f, V{.42f, .27f, .15f});
    });
}

void storage(Scene& s) {
    Mesh& m = s.chunk("founder sideboard", 0, true);
    {
        const auto place = m.at({kSideboard.center.x, 0, kSideboard.center.z}, 180);
        sideboard(m, kSideboard.size);
    }
    s.top({kSideboard.center.x, kSideboard.size.y + .002f, kSideboard.center.z}, kSideboard.size.x, kSideboard.size.z, .02f, kWalnut);
    Mesh& d = s.chunk("founder sideboard detail", 8);
    const auto top = d.at({kSideboard.center.x, kSideboard.size.y + .003f, kSideboard.center.z}, 180);
    const auto put = [&](V at, float yaw, auto model) {
        const auto p = d.at(at, yaw);
        model(d);
    };
    put({-.62f, 0, -.02f}, 0, trophy);
    put({.05f, 0, -.05f}, 0, [](Mesh& x) { bookRow(x, .44f, .25f, 1); });
    put({.48f, 0, 0}, 4, [](Mesh& x) { bookRow(x, .26f, .22f, 2); });
    put({.72f, 0, .02f}, 0, deskPlant);
    put({-.36f, 0, .03f}, 12, [](Mesh& x) { paperStack(x, art::paper, 6); });
}

void walls(Scene& s) {
    Mesh& m = s.chunk("founder walls", 13, true);
    {
        const auto place = m.at({-kInner, 1.52f, -6.12f}, 90);
        whiteboard(m, art::middleout, 1.72f, .97f, false);
    }
    {  // the other diagram, parked where investors will not see it first
        const auto place = m.at({-4.22f, 1.48f, -7.28f}, -28);
        whiteboard(m, art::tip, .92f, .56f, true);
    }
    {
        const auto place = m.at({-kInner, 1.62f, -4.62f}, 90);
        framedPrint(m, art::article, .34f, .34f, V{.10f});
    }
    const auto sign = m.at({kCeoEast + .032f, 1.56f, kCeoDoor - .30f}, 90);
    m.bevel({0, 0, .006f}, {.30f, .25f, .012f}, .003f, kBlackMetal, All);
    m.quad({-.14f, -.115f, .0125f}, {.28f, 0, 0}, {0, .23f, 0}, print(art::richard));
}

}  // namespace

void buildRichardsOffice(Scene& s) {
    Mesh& glass = s.chunk("founder glass frames", 0, true);
    for (int i : {3, 4}) buildGlassRun(glass, i);
    buildGlassDoor(glass, 1);
    const auto metres = [](float x, float z) { return glm::vec2{x + kInner, kInner - z}; };
    s.tile(s.floor, {metres(-kInner, kCeoSouth - .02f), metres(kCeoEast - .02f, -kInner)}, Paint(V{1.35f, 1.25f, 1.15f}, mat::carpet, 1.3f), 2);
    desk(s);
    storage(s);
    walls(s);
    Mesh& decor = s.chunk("founder plant", 0, true);
    {
        const auto place = decor.at({kPlants[5].x, 0, kPlants[5].y});
        snakePlant(decor, .92f, {.80f, .78f, .72f});
    }
    const auto lamp = decor.at({-5.35f, kCeiling, -5.95f});
    pendant(decor, .72f, .20f, {.76f, .74f, .68f}, .62f);
}

}  // namespace team07::hq
