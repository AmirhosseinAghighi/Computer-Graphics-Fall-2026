#include "models/Models.h"
#include "hq/Layout.h"
#include "hq/Scene.h"
#include "hq/rooms/GlassWalls.h"

namespace team07::hq {

// The PiperNet war room, seen in full from the main aisle through its glass.
void buildConference(Scene& s) {
    Mesh& glass = s.chunk("conference glass frames", 0, true);
    for (int i : {0, 1, 2}) buildGlassRun(glass, i);
    buildGlassDoor(glass, 0);
    const auto metres = [](float x, float z) { return glm::vec2{x + kInner, kInner - z}; };
    s.tile(s.floor, {metres(kConWest + .02f, kConSouth - .02f), metres(kInner, kConNorth + .02f)}, Paint(V{1.15f, 1.25f, 1.20f}, mat::carpet, 1.3f), 2);

    Mesh& table = s.chunk("conference table", 0, true);
    {
        const auto place = table.at({kConferenceTable.center.x, 0, kConferenceTable.center.z});
        conferenceTable(table, kConferenceTable.size);
    }
    s.top({kConferenceTable.center.x, kConferenceTable.size.y + .001f, kConferenceTable.center.z}, kConferenceTable.size.x, kConferenceTable.size.z, .16f, kWalnut.tinted(V{1.1f}));
    for (size_t i = 0; i < kConferenceChairs.size(); ++i) {
        Mesh& chairs = s.chunk("conference chair " + std::to_string(i), 0, true);
        const auto place = chairs.at({kConferenceChairs[i].at.x, 0, kConferenceChairs[i].at.y}, kConferenceChairs[i].yaw);
        conferenceChair(chairs, i == 6 ? V{.70f, .40f, .18f} : V{.40f, .52f, .22f});
    }

    Mesh& d = s.chunk("conference detail", 6.5f);
    {
        const auto top = d.at({kConferenceTable.center.x, kConferenceTable.size.y + .003f, kConferenceTable.center.z});
        const auto put = [&](V at, float yaw, auto model) {
            const auto p = d.at(at, yaw);
            model(d);
        };
        put({0, 0, -.12f}, 20, conferenceSpeaker);
        put({-.36f, 0, -.86f}, 98, [](Mesh& x) { paperStack(x, art::paper, 5); });
        put({.36f, 0, .02f}, -78, [](Mesh& x) { paperStack(x, art::notebook, 2); });  // somebody left in a hurry
        put({.30f, 0, -.80f}, 0, [](Mesh& x) { bottle(x, {.55f, .72f, .76f}, .25f, .033f, &art::plate); });
        put({-.30f, 0, .30f}, 0, [](Mesh& x) { bottle(x, {.55f, .72f, .76f}, .25f, .033f, &art::plate); });
        put({.14f, 0, .92f}, 0, [](Mesh& x) { bottle(x, {.55f, .72f, .76f}, .25f, .033f, &art::plate); });
        put({-.40f, 0, .86f}, 64, [](Mesh& x) { mug(x, {.80f, .38f, .24f}, true); });
        put({.38f, 0, .64f}, 190, [](Mesh& x) { laptop(x, Show::Chat, false, .1f, 10, 104); });
    }

    // Presentation wall: ribbed felt with the big screen and its glow.
    Mesh& wall = s.chunk("conference screen", 0, true);
    {
        const auto place = wall.at({kPresenter.center.x, 0, kPresenter.center.z});
        const Paint felt{V{.13f, .20f, .18f}, mat::felt, .9f};
        for (int i = 0; i < 9; ++i) wall.bevel({-1.20f + i * .30f, 1.35f, 0}, {.285f, 2.66f, .07f}, .012f, felt.tinted(V{.92f + .05f * (i % 3)}));
        const auto screen = wall.at({0, 1.62f, .035f});
        wallDisplay(wall, Show::Presentation, 2.06f, 1.18f);
    }
    {
        const auto board = wall.at({kInner, 1.60f, 1.66f}, -90);
        whiteboard(wall, art::middleout, .78f, .62f, false);
    }
    {
        const auto sign = wall.at({kConWest - .032f, 1.56f, kConDoor - .34f}, -90);
        wall.bevel({0, 0, .006f}, {.30f, .25f, .012f}, .003f, kBlackMetal, All);
        wall.quad({-.14f, -.115f, .0125f}, {.28f, 0, 0}, {0, .23f, 0}, print(art::conference));
    }
    // A floating acoustic raft carries the lamps over the table.
    Mesh& lamps = s.chunk("conference lamps", 0, true);
    lamps.bevel({5.72f, 2.86f, -.95f}, {1.25f, .06f, 2.7f}, .02f, Paint(V{.22f, .40f, .33f}, mat::felt, 1.f), All);
    for (float x : {5.2f, 6.24f})
        for (float z : {-2.1f, .2f}) lamps.tube({x, 2.88f, z}, {x, kCeiling, z}, .005f, .005f, kChrome, 4);
    for (float z : {-1.70f, -.20f}) {
        const auto place = lamps.at({5.72f, 2.83f, z});
        pendant(lamps, .62f, .22f, {.80f, .46f, .10f}, .85f);
    }
}

}  // namespace team07::hq
