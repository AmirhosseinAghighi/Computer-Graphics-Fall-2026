#include "models/Models.h"

namespace team07::hq {

// The ship-it gong: an ash frame on two feet. The bronze disc is drawn live so it can swing.
void gongFrame(Mesh& m) {
    const Paint ash = kWalnut.tinted(V{.9f, .85f, .8f});
    for (float x : {-.40f, .40f}) {
        m.bevel({x, .60f, 0}, {.05f, 1.16f, .05f}, .008f, ash);
        m.bevel({x, .025f, 0}, {.06f, .05f, .40f}, .010f, ash);
    }
    m.bevel({0, 1.17f, 0}, {.96f, .055f, .055f}, .010f, ash, All);
    m.bevel({0, .20f, 0}, {.76f, .04f, .035f}, .006f, ash, All);
    // The mallet hangs where a hand will find it.
    m.tube({.435f, 1.02f, .03f}, {.435f, .70f, .05f}, .010f, .010f, kBirch, 6, true);
    m.puff({.435f, 1.05f, .03f}, {.075f, .085f, .075f}, Paint(V{.62f, .16f, .10f}, mat::felt), .9f, 9, 5);
    m.quad({-.13f, .222f, .019f}, {.26f, 0, 0}, {0, .055f, 0}, Paint(V{.82f, .62f, .30f}).shine());
}

// Origin at the hanging point, facing +z.
void gongDisc(Mesh& m) {
    const Paint bronze = Paint(V{.86f, .60f, .24f}, mat::brushed, .5f).shine();
    for (float x : {-.13f, .13f}) m.tube({x, 0, 0}, {x * .9f, -.12f, 0}, .004f, .004f, Paint(kBlack), 4);
    const auto face = m.at({0, -.40f, 0}, 0, 90);
    m.lathe({0, 0, 0}, {{.30f, -.045f}, {.31f, -.010f}, {.295f, .008f}, {.20f, .012f}, {.10f, .014f}, {.085f, .036f}, {0, .044f}}, bronze, 28);
    m.lathe({0, -.004f, 0}, {{0, 0}, {.30f, 0}}, bronze.tinted(V{.55f}), 20);
}

// Tres Comas, for emergencies. Origin at the back centre on the wall.
void breakGlassTequila(Mesh& m) {
    m.box({0, 0, .01f}, {.30f, .46f, .02f}, Paint(V{.62f, .08f, .06f}), Sides);
    for (float x : {-.142f, .142f}) m.box({x, 0, .07f}, {.016f, .46f, .13f}, Paint(V{.66f, .09f, .07f}), All);
    for (float y : {-.222f, .222f}) m.box({0, y, .07f}, {.30f, .016f, .13f}, Paint(V{.66f, .09f, .07f}), All);
    const auto shelf = m.at({0, -.212f, .07f});
    bottle(m, V{.80f, .55f, .20f}, .30f, .044f, &art::tres);
    m.quad({-.13f, .325f, .0f}, {.26f, 0, 0}, {0, .10f, 0}, print(art::breakglass));
    m.lamp({0, .40f, .03f}, .05f, Lamps);
}

}  // namespace team07::hq
