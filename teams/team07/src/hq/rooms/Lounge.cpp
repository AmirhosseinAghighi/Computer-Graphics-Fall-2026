#include "models/Models.h"
#include "hq/Layout.h"
#include "hq/Scene.h"

namespace team07::hq {
namespace {

// The establishing shot: what a visitor sees when the stairs deliver them, facing the plaza.
void signWall(Scene& s) {
    Mesh& m = s.chunk("feature wall", 0, true);
    const auto wall = m.at({kFeature.center.x, 0, kInner}, 180);
    featureWall(m, kFeature.size);
    ledHalo(m, 3.05f, .30f);
    // The steel studs the letters float on.
    for (int i = 0; i < 6; ++i) m.tube({-1.25f + i * .5f, 1.83f, 0}, {-1.25f + i * .5f, 1.83f, .055f}, .008f, .008f, kChrome, 4);
    const auto sign = m.at({0, 1.83f, .055f});
    wordmark(m, .56f, .045f, {.93f, .95f, .92f}, {.42f, .92f, .78f}, .55f);
}

void seating(Scene& s) {
    Mesh& m = s.chunk("lounge seating", 0, true);
    const V moss{.36f, .44f, .22f}, charcoal{.20f, .225f, .235f};
    {
        const auto place = m.at({kSofa.center.x, 0, kSofa.center.z}, 180);
        sofa(m, kSofa.size.x, kSofa.size.z, 3, moss, true, false);
    }
    {
        const auto place = m.at({kSofaReturn.center.x, 0, kSofaReturn.center.z}, 90);
        sofa(m, kSofaReturn.size.z, kSofaReturn.size.x, 2, charcoal, false, true);
    }
    {
        const auto place = m.at({kArmchair.center.x, 0, kArmchair.center.z}, -112);
        armchair(m, {.34f, .19f, .10f});
    }
    const auto cushion = [&](V at, float yaw, V tone, const Region& weave) {
        const auto place = m.at(at, yaw, -22, 6);
        m.puff({0, 0, 0}, {.42f, .40f, .15f}, Paint(tone, weave), .48f, 12, 6);
    };
    cushion({-4.62f, .60f, 7.06f}, 172, {.80f, .36f, .18f}, mat::fabric);
    cushion({-3.02f, .60f, 7.05f}, 190, {.88f, .84f, .72f}, mat::fabric);
    cushion({-5.62f, .60f, 5.86f}, 84, {.22f, .50f, .40f}, mat::felt);
}

void tableTop(Scene& s) {
    Mesh& m = s.chunk("lounge table", 9);
    const auto place = m.at({kLoungeTable.center.x, 0, kLoungeTable.center.z}, 6);
    coffeeTable(m, kLoungeTable.size.x, kLoungeTable.size.z);
    const auto top = m.at({0, .381f, 0});
    {
        const auto mags = m.at({-.30f, 0, .06f}, 24);
        for (int i = 0; i < 3; ++i) {
            const auto issue = m.at({.012f * i, .005f + i * .009f, -.010f * i}, i * 13.f);
            m.box({0, 0, 0}, {.21f, .008f, .27f}, Paint(V{.90f, .89f, .85f}));
            if (i == 2) m.quad({-.105f, .0045f, .135f}, {.21f, 0, 0}, {0, 0, -.27f}, print(art::article));
        }
    }
    {
        const auto plant = m.at({.40f, 0, -.10f});
        deskPlant(m);
    }
    {
        const auto drink = m.at({.12f, 0, .17f}, 40);
        mug(m, {.12f, .40f, .33f}, true);
    }
    {
        const auto pass = m.at({.08f, .002f, -.14f}, -18);
        m.quad({-.045f, 0, .055f}, {.09f, 0, 0}, {0, 0, -.11f}, print(art::badge));
        m.curve({{0, .001f, -.055f}, {.06f, .003f, -.12f}, {.15f, .002f, -.07f}, {.10f, .002f, .02f}, {.02f, .003f, -.05f}}, 4, .003f, Paint(V{.10f, .45f, .36f}), 4);
    }
    const auto shelf = m.at({.06f, -.205f, 0}, 90);
    bookRow(m, .30f, .20f, 3);
}

void greenery(Scene& s) {
    Mesh& m = s.chunk("lounge plants", 0, true);
    {
        const auto place = m.at({-2.12f, 0, 7.18f}, 20);
        fiddleLeafFig(m, 1.92f, {.84f, .82f, .76f});
    }
    {
        const auto place = m.at({-6.86f, 0, 7.20f}, 100);
        fiddleLeafFig(m, 1.62f, {.20f, .23f, .23f});
    }
    const auto place = m.at({-1.36f, 0, 7.36f}, 0);
    snakePlant(m, .98f, {.72f, .38f, .22f});
}

// Company archaeology along the brick wall.
void history(Scene& s) {
    Mesh& m = s.chunk("history wall", 9);
    const auto hang = [&](float z, float y, const Region& art, float w, float h, V frame) {
        const auto place = m.at({-kInner, y, z}, 90);
        framedPrint(m, art, w, h, frame);
    };
    hang(3.48f, 1.92f, art::hostel, .44f, .50f, V{.10f});
    hang(2.90f, 1.92f, art::valuation, .44f, .50f, V{.55f, .38f, .18f});
    hang(-2.55f, 1.62f, art::triangles, .52f, .58f, V{.10f});
    hang(-3.30f, 1.62f, art::russfest, .52f, .58f, V{.40f, .24f, .12f});
    {
        const auto place = m.at({kDisplayCase.center.x, 0, kDisplayCase.center.z}, 90);
        displayCase(m, {kDisplayCase.size.z, kDisplayCase.size.y, kDisplayCase.size.x});
        {
            const auto box = m.at({-.27f, .49f, 0}, 14);
            hooliBox(m);
        }
        {
            const auto aviato = m.at({.20f, .49f, -.08f}, -8);
            m.bevel({0, .13f, 0}, {.36f, .26f, .02f}, .004f, Paint(V{.92f}));
            m.quad({-.17f, .012f, .0105f}, {.34f, 0, 0}, {0, .24f, 0}, print(art::aviato));
        }
        // A modem from 1999 with a message still waiting in it.
        const auto modem = m.at({.24f, .492f, .13f}, 0, -38);
        m.bevel({0, .055f, 0}, {.26f, .15f, .055f}, .010f, Paint(V{.80f, .76f, .64f}));
        m.box({0, .060f, .0275f}, {.215f, .112f, .003f}, Paint(V{.03f}), South);
        m.display(Show::NewInternet, {-.100f, .009f, .0300f}, {.200f, 0, 0}, {0, .102f, 0});
        for (int i = 0; i < 5; ++i) m.led({-.09f + i * .016f, -.008f, .0282f}, {.004f, 0, 0}, {0, .003f, 0}, {1.f, .35f, .12f}, 1.7f + i * .6f, i * .2f);
    }
    const auto bike = m.at({-7.60f, 0, -.22f}, 90);
    standingBike(m, {.30f, .72f, .16f});
}

}  // namespace

void buildLounge(Scene& s) {
    signWall(s);
    seating(s);
    tableTop(s);
    greenery(s);
    history(s);
    // The rug lies a few degrees off the wall, like a rug somebody actually moved.
    const auto metres = [](float x, float z) { return glm::vec2{x + kInner, kInner - z}; };
    s.polygon(s.floor, {metres(-5.22f, 6.62f), metres(-1.94f, 6.86f), metres(-1.78f, 4.72f), metres(-5.06f, 4.48f)}, Paint(V{1.02f}, mat::rug), 2, .012f);
    Mesh& lamps = s.chunk("lounge lamps", 0, true);
    for (float x : {-4.35f, -2.75f}) {
        const auto place = lamps.at({x, kCeiling, 5.55f});
        pendant(lamps, .86f, .27f, {.10f, .30f, .25f}, 1.25f);
    }
}

}  // namespace team07::hq
