#include "models/Models.h"

namespace team07::hq {

void deskLamp(Mesh& m, V color, Channel channel) {
    const Paint enamel = Paint(color).shine();
    m.lathe({0, 0, 0}, {{.080f, 0}, {.078f, .012f}, {.020f, .022f}, {.012f, .035f}}, enamel, 14);
    m.tube({0, .03f, 0}, {-.05f, .26f, -.06f}, .0065f, .0065f, kChrome, 6);
    m.puff({-.05f, .265f, -.06f}, V{.030f}, enamel, .9f, 8, 5);
    m.tube({-.05f, .265f, -.06f}, {.10f, .43f, .04f}, .0065f, .0065f, kChrome, 6);
    const V head{.10f, .43f, .04f}, axis = glm::normalize(V{.28f, -.90f, .30f});
    m.tube(head - axis * .02f, head + axis * .05f, .024f, .034f, enamel, 10, false, true);
    m.tube(head + axis * .05f, head + axis * .12f, .034f, .074f, enamel, 12);
    m.tube(head + axis * .085f, head + axis * .088f, .046f, .046f, Paint(V{1.f, .90f, .68f}).lit(1.9f), 10, true);
    m.lamp(head + axis * .10f, channel == Task ? .62f : .34f, channel, axis);
}

// Gilfoyle against anyone who walks past, mid-game. The pieces that move are drawn live.
void chessSet(Mesh& m) {
    m.bevel({0, .012f, 0}, {.36f, .024f, .36f}, .005f, kWalnut.tinted(V{.8f}));
    m.quad({-.168f, .0245f, .168f}, {.336f, 0, 0}, {0, 0, -.336f}, print(art::chess));
    struct Piece { int file, rank, kind; bool white; };  // kind: 0 pawn, 1 rook, 2 bishop, 3 queen, 4 king
    constexpr std::array<Piece, 15> game{{{6, 0, 4, true}, {3, 1, 3, true}, {5, 0, 1, true}, {5, 1, 0, true}, {6, 1, 0, true}, {7, 2, 0, true}, {4, 3, 0, true}, {2, 3, 2, true},
                                          {6, 7, 4, false}, {3, 6, 3, false}, {4, 7, 1, false}, {5, 6, 0, false}, {6, 5, 0, false}, {7, 6, 0, false}, {3, 4, 0, false}}};
    for (const Piece& p : game) {
        const V foot{(p.file - 3.5f) * .038f, .0246f, (3.5f - p.rank) * .038f};
        const Paint tone = Paint(p.white ? V{.90f, .84f, .68f} : V{.13f, .115f, .11f}).shine();
        const float h = std::array{.030f, .034f, .042f, .049f, .053f}[p.kind];
        if (m.coarse()) {
            m.box(foot + V{0, h / 2, 0}, {.015f, h, .015f}, tone);
            continue;
        }
        m.lathe(foot, {{.0125f, 0}, {.0115f, .005f}, {.0060f, .010f}, {.0048f, h * .68f}, {p.kind == 1 ? .0085f : .0068f, h * .76f}, {p.kind == 1 ? .0085f : .0055f, h * .94f}, {0, h}}, tone, 7);
        if (p.kind == 4 && !m.lean()) m.box(foot + V{0, h + .005f, 0}, {.008f, .003f, .003f}, tone, All), m.box(foot + V{0, h + .005f, 0}, {.003f, .012f, .003f}, tone, All);
    }
    // The chess clock, stopped out of politeness.
    const auto clock = m.at({.26f, 0, 0}, 90);
    m.bevel({0, .035f, 0}, {.16f, .07f, .06f}, .008f, kWalnut);
    for (float x : {-.038f, .038f}) {
        m.tube({x, .036f, .030f}, {x, .036f, .032f}, .024f, .024f, Paint(V{.92f}), 12, true);
        m.box({x, .045f, .0328f}, {.002f, .018f, .001f}, Paint(kBlack), South);
        m.tube({x, .070f, 0}, {x, x < 0 ? .078f : .073f, 0}, .008f, .008f, kChrome, 7, true);
    }
}

// Thrown over a chair back (origin: top centre of the backrest, chair facing -z).
void hoodie(Mesh& m, V fabric) {
    const Paint cloth{fabric, mat::felt};
    const auto drape = [](float u, float v) {
        const float x = u * 2 - 1, s = v * 2 - 1;  // s < 0 hangs in front, s > 0 behind
        const float fold = .012f * std::sin(x * 9 + s * 2) * std::abs(s);
        const float drop = std::abs(s) * (s > 0 ? .52f : .26f);
        return V{x * (.245f + .03f * std::abs(s)), .035f - drop - .035f * x * x, (s > 0 ? .055f : -.04f) * std::min(1.f, std::abs(s) * 4) + fold + .018f};
    };
    m.surface(8, 10, drape, cloth);
    for (float side : {-1.f, 1.f})
        m.curve({{side * .235f, -.03f, .04f}, {side * .285f, -.16f, .055f}, {side * .270f, -.32f, .045f}, {side * .285f, -.44f, .06f}}, 3, .034f, cloth.tinted(V{.88f}), 6);
    m.puff({0, -.045f, .080f}, {.27f, .19f, .075f}, cloth.tinted(V{.92f}), .7f, 10, 6);
    for (float x : {-.03f, .035f}) m.curve({{x, -.02f, -.030f}, {x * 1.2f, -.09f, -.050f}, {x * 1.1f, -.15f, -.048f}}, 3, .003f, Paint(V{.90f}), 4);
}

void backpack(Mesh& m, V fabric) {
    const Paint nylon{fabric, mat::fabric};
    const auto lean = m.at({0, 0, 0}, 0, -9);
    m.puff({0, .21f, 0}, {.31f, .43f, .19f}, nylon, .38f, 14, 7);
    m.puff({0, .135f, .085f}, {.24f, .21f, .09f}, nylon.tinted(V{.86f}), .36f, 12, 6);
    m.path({{-.13f, .22f, .105f}, {-.11f, .355f, .09f}, {0, .40f, .080f}, {.11f, .355f, .09f}, {.13f, .22f, .105f}}, .004f, kChrome, 4);
    m.curve({{-.04f, .41f, -.02f}, {-.03f, .46f, -.02f}, {.03f, .46f, -.02f}, {.04f, .41f, -.02f}}, 3, .008f, Paint(kBlack), 5);
    for (float x : {-.09f, .09f}) m.curve({{x, .39f, -.08f}, {x * 1.3f, .24f, -.15f}, {x * 1.2f, .05f, -.10f}}, 4, .013f, nylon.tinted(V{.7f}), 5);
}

void penCup(Mesh& m) {
    m.lathe({0, 0, 0}, {{.032f, 0}, {.036f, .09f}, {.032f, .09f}, {.030f, .02f}}, Paint(V{.16f, .17f, .18f}, mat::perforated), 10);
    const std::array<V, 5> tones{V{.85f, .65f, .15f}, V{.10f, .25f, .60f}, V{.75f, .12f, .10f}, V{.10f}, V{.15f, .50f, .38f}};
    for (int i = 0; i < 5; ++i) {
        const float a = i * 1.256f;
        m.tube({.010f * std::cos(a), .02f, .010f * std::sin(a)}, {.027f * std::cos(a), .145f + .012f * (i % 3), .027f * std::sin(a)}, .0036f, .0036f, Paint(tones[i]), 5, true);
    }
}

// Dinesh's chain. Heavier than it looks, and it looks heavy.
void goldChain(Mesh& m) {
    m.lathe({0, 0, 0}, {{.052f, 0}, {.050f, .012f}, {.018f, .020f}, {.018f, .07f}}, Paint(V{.10f}).shine(), 12);
    m.puff({0, .125f, 0}, {.13f, .14f, .075f}, Paint(V{.11f, .055f, .13f}, mat::felt), .8f, 12, 7);
    const Paint gold = Paint(V{1.f, .72f, .20f}).shine();
    for (int i = 0; i < 17; ++i) {
        const float a = kPi * (1.06f * i / 16 - .03f);
        const V p{.056f * std::cos(a), .165f - .070f * std::sin(a), .034f + .016f * std::sin(a)};
        const auto link = m.at(p, 0, i % 2 ? 40.f : -30.f, glm::degrees(a));
        m.puff({0, 0, 0}, {.011f, .015f, .007f}, gold, .9f, 6, 4);
    }
    m.bevel({0, .078f, .053f}, {.022f, .026f, .006f}, .003f, gold, All);
}

// "Best Startup, eventually."
void trophy(Mesh& m) {
    const Paint gold = Paint(V{.92f, .68f, .28f}).shine();
    m.bevel({0, .03f, 0}, {.12f, .06f, .12f}, .006f, kWalnut.tinted(V{.6f}));
    m.lathe({0, .06f, 0}, {{.040f, 0}, {.036f, .012f}, {.011f, .035f}, {.010f, .075f}, {.030f, .10f}, {.060f, .15f}, {.064f, .20f}, {.058f, .20f}, {.050f, .15f}, {0, .11f}}, gold, 14);
    for (float s : {-1.f, 1.f}) m.curve({{s * .061f, .245f, 0}, {s * .105f, .235f, 0}, {s * .098f, .185f, 0}, {s * .045f, .175f, 0}}, 3, .006f, gold, 5);
}

// The company bicycle. Stands along x.
void standingBike(Mesh& m, V frame) {
    const Paint tube = Paint(frame).shine();
    for (float x : {-.50f, .50f}) {
        std::vector<V> tyre, rim;
        for (int i = 0; i <= 18; ++i) {
            const float a = kPi * i / 9;
            tyre.push_back({x + .315f * std::cos(a), .33f + .315f * std::sin(a), 0});
            rim.push_back({x + .290f * std::cos(a), .33f + .290f * std::sin(a), 0});
        }
        m.path(tyre, .019f, Paint(kBlack), 5);
        m.path(rim, .009f, tube, 4);
        for (int i = 0; i < 7; ++i) {
            const float a = kPi * i / 7;
            m.tube({x - .28f * std::cos(a), .33f - .28f * std::sin(a), 0}, {x + .28f * std::cos(a), .33f + .28f * std::sin(a), 0}, .0016f, .0016f, kChrome, 3);
        }
        m.tube({x, .33f, -.05f}, {x, .33f, .05f}, .024f, .024f, kChrome, 8, true, true);
    }
    const V crank{-.08f, .30f, 0}, saddle{-.22f, .78f, 0}, head{.36f, .78f, 0};
    for (const auto& [a, b, r] : {std::tuple{crank, saddle, .017f}, std::tuple{crank, V{.38f, .70f, 0}, .021f}, std::tuple{saddle - V{-.02f, .06f, 0}, head - V{0, .02f, 0}, .015f},
                                  std::tuple{V{.34f, .88f, 0}, V{.40f, .62f, 0}, .020f}})
        m.tube(a, b, r, r, tube, 7);
    for (float z : {-.045f, .045f}) {
        m.tube(V{-.50f, .33f, z}, crank + V{0, 0, z * .5f}, .009f, .009f, tube, 5);
        m.tube(V{-.50f, .33f, z}, saddle + V{.02f, -.10f, z * .4f}, .007f, .007f, tube, 5);
        m.tube(V{.50f, .33f, z}, V{.40f, .62f, z * .5f}, .010f, .013f, tube, 5);
    }
    m.tube(saddle, saddle + V{-.03f, .12f, 0}, .012f, .012f, kChrome, 6);
    m.puff(saddle + V{-.03f, .14f, 0}, {.26f, .05f, .14f}, Paint(kBlack, mat::leather), .8f, 10, 5);
    m.path({{.34f, .88f, 0}, {.33f, .96f, 0}}, .012f, kChrome, 6);
    m.curve({{.27f, .97f, -.27f}, {.36f, .98f, -.12f}, {.36f, .98f, .12f}, {.27f, .97f, .27f}}, 3, .012f, Paint(kBlack), 5);
    m.tube(crank + V{0, 0, .045f}, crank + V{0, 0, .055f}, .085f, .085f, kChrome, 14, true, true);
    m.path({crank + V{0, 0, .06f}, crank + V{.12f, -.11f, .06f}, crank + V{.12f, -.11f, .15f}}, .009f, kChrome, 5);
}

}  // namespace team07::hq
