#include "models/Models.h"

namespace team07::hq {

// Tempered-glass tower with a lit water loop, or a plain black workstation. Front is +z.
void desktopTower(Mesh& m, bool glassSide) {
    constexpr float w = .21f, h = .46f, d = .44f;
    m.bevel({0, h / 2 + .015f, 0}, {w, h, d}, .008f, kBlackMetal, glassSide ? NoBottom & ~East : NoBottom);
    m.quad({-w / 2 + .02f, .04f, d / 2 + .001f}, {w - .04f, 0, 0}, {0, h - .06f, 0}, Paint(V{.9f}, mat::perforated));
    if (!glassSide) {
        m.led({0, h - .02f, d / 2 + .002f}, {.012f, 0, 0}, {0, .002f, 0}, {.8f, .9f, 1.f});
        return;
    }
    const float x = w / 2 - .02f;
    m.quad({x - .10f, .04f, d / 2 - .02f}, {0, 0, -d + .04f}, {0, h - .06f, 0}, Paint(V{.05f, .06f, .065f}));
    m.box({x - .07f, .30f, -.05f}, {.05f, .11f, .11f}, kBlackMetal, East | Top | South);
    m.box({x - .05f, .175f, .0f}, {.09f, .035f, .30f}, Paint(V{.20f, .22f, .24f}).shine(), East | Top | South);
    m.box({x - .004f, .175f, .0f}, {.003f, .010f, .22f}, Paint(V{.35f, 1.f, .7f}).lit(1.6f), East);
    for (int i = 0; i < 3; ++i) {
        std::vector<V> ring;
        for (int k = 0; k <= 12; ++k) ring.push_back({x - .06f, .115f + i * .125f + .05f * std::sin(kPi * k / 6), .155f + .05f * std::cos(kPi * k / 6)});
        m.path(ring, .0045f, Paint(V{.30f, 1.f, .68f}).lit(1.7f), 4);
    }
    m.curve({{x - .045f, .33f, -.07f}, {x - .02f, .37f, -.02f}, {x - .02f, .40f, .06f}, {x - .05f, .40f, .12f}}, 3, .007f, Paint(V{.85f, .16f, .12f}).lit(1.2f), 5);
    m.strip({x, .06f, d / 2 - .03f}, {0, 0, -d + .06f}, {0, h - .10f, 0}, .5f, Accent);
}

// Gilfoyle's desktop shrine to Son of Anton: a small finned box with a red eye.
void antonNode(Mesh& m) {
    m.bevel({0, .10f, 0}, {.19f, .19f, .24f}, .010f, kBlackMetal);
    for (int i = 0; i < 7; ++i) m.box({-.078f + i * .026f, .205f, 0}, {.006f, .024f, .21f}, kBlackMetal);
    m.quad({-.085f, .015f, .1205f}, {.17f, 0, 0}, {0, .055f, 0}, Paint(V{1.f}, mat::vent));
    for (int i = 0; i < 8; ++i) m.led({-.070f + i * .012f, .095f, .1206f}, {.0035f, 0, 0}, {0, .0035f, 0}, i % 3 ? V{.30f, 1.f, .60f} : V{1.f, .65f, .20f}, 2.3f + i * .71f, i * .37f);
    m.tube({.055f, .145f, .119f}, {.055f, .145f, .126f}, .022f, .020f, kChrome, 12);
    m.led({.055f, .145f, .1265f}, {.012f, 0, 0}, {0, .012f, 0}, {1.f, .10f, .06f}, .45f, 0);
}

// Open-front network rack with patch leads. Front is +z.
void serverRack(Mesh& m, V s) {
    m.box({0, s.y / 2, -.02f}, {s.x, s.y, s.z - .06f}, kBlackMetal, Sides | Top);
    for (float x : {-1.f, 1.f}) m.box({x * (s.x / 2 - .025f), s.y / 2, s.z / 2 - .04f}, {.05f, s.y, .07f}, kBlackMetal, Sides | Top);
    m.box({0, s.y - .04f, s.z / 2 - .04f}, {s.x, .08f, .07f}, kBlackMetal, All);
    m.box({0, .05f, s.z / 2 - .04f}, {s.x, .10f, .07f}, kBlackMetal, Sides);
    m.quad({-s.x / 2 + .05f, .10f, s.z / 2 - .049f}, {s.x - .10f, 0, 0}, {0, s.y - .18f, 0}, Paint(V{1.25f}, mat::server));
    for (int i = 0; i < 34; ++i) {
        const float x = -s.x / 2 + .10f + (i * 7 % 11) * .038f, y = .17f + (i * 5 % 16) * (s.y - .32f) / 16;
        const V c = i % 7 == 0 ? V{1.f, .55f, .15f} : i % 5 == 0 ? V{.35f, .65f, 1.f} : V{.25f, 1.f, .55f};
        m.led({x, y, s.z / 2 - .047f}, {.0055f, 0, 0}, {0, .0045f, 0}, c, 1.1f + (i * 13 % 7) * .83f, i * .29f);
    }
    const std::array<V, 3> leads{V{.10f, .52f, .38f}, V{.85f, .45f, .10f}, V{.15f, .30f, .62f}};
    for (int i = 0; i < 9; ++i) {
        const float y = 1.05f + (i % 5) * .17f, x = -.16f + i * .038f, z = s.z / 2 - .046f;
        m.curve({{x, y, z}, {x + .02f, y - .05f, z + .06f}, {x + .05f, y - .19f, z + .05f}, {x + .07f, y - .28f, z}}, 3, .0045f, Paint(leads[i % 3]), 4);
    }
    // In memoriam.
    m.bevel({0, s.y - .04f, s.z / 2 - .001f}, {.13f, .062f, .006f}, .002f, Paint(V{.75f, .58f, .30f}).shine());
    m.quad({-.062f, s.y - .069f, s.z / 2 + .0025f}, {.124f, 0, 0}, {0, .058f, 0}, print(art::rip));
    m.strip({-s.x / 2 + .06f, .12f, s.z / 2 - .03f}, {s.x - .12f, 0, 0}, {0, s.y - .24f, 0}, .25f, Accent);
}

void hooliBox(Mesh& m) {
    m.bevel({0, .11f, 0}, {.32f, .22f, .24f}, .022f, Paint(V{.80f, .81f, .84f}).shine());
    m.quad({-.13f, .03f, .1206f}, {.26f, 0, 0}, {0, .16f, 0}, print(art::hooli));
    m.led({.13f, .035f, .1212f}, {.005f, 0, 0}, {0, .005f, 0}, {.65f, .35f, 1.f}, .3f, 0);
}

}  // namespace team07::hq
