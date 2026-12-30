#include "models/Models.h"

namespace team07::hq {

// The wall run, seen from +z, spanning +x from the origin. The stone top is a light-mapped plane.
void kitchenCounter(Mesh& m, float length, float depth, float height) {
    const Paint door{V{.23f, .33f, .30f}}, drawer = door.tinted(V{1.12f}), stone{V{.88f, .87f, .84f}, mat::plaster, 1.6f};
    m.box({length / 2, .05f, -.03f}, {length, .10f, depth - .06f}, Paint(kBlack), Sides);
    m.box({length / 2, (height + .06f) / 2, -.012f}, {length, height - .14f, depth - .03f}, Paint(kBlack), Sides);
    const int bays = static_cast<int>(length / .60f + .5f);
    const float w = length / bays;
    for (int i = 0; i < bays; ++i) {
        const float x = (i + .5f) * w, z = depth / 2 - .004f;
        if (i % 3 == 1) {
            for (int k = 0; k < 3; ++k) {
                const float h = (height - .16f) / 3, y = .11f + (k + .5f) * h;
                m.bevel({x, y, z}, {w - .007f, h - .007f, .022f}, .004f, drawer);
                m.box({x, y + h * .30f, z + .020f}, {w * .55f, .012f, .016f}, Paint(V{.78f, .58f, .30f}).shine(), All);
            }
        } else {
            m.bevel({x, (.11f + height - .05f) / 2, z}, {w - .007f, height - .17f, .022f}, .004f, door);
            m.box({x + (i % 2 ? -1 : 1) * w * .38f, height * .66f, z + .020f}, {.012f, .20f, .016f}, Paint(V{.78f, .58f, .30f}).shine(), All);
        }
    }
    m.bevel({length / 2, height - .022f, .012f}, {length + .02f, .044f, depth + .03f}, .006f, stone, Sides | Top);
    m.box({length / 2, height + .035f, -depth / 2 + .012f}, {length, .07f, .02f}, stone, South | Top | East | West);
}

// Three oak shelves on black brackets with warm LED profiles underneath. Same frame as the counter.
void kitchenShelves(Mesh& m, float length) {
    for (float y : {1.42f, 1.84f, 2.26f}) {
        m.bevel({length / 2, y, .02f}, {length, .036f, .27f}, .006f, kOak, All);
        for (int i = 0; i < 4 && !m.coarse(); ++i) {
            const float x = .14f + i * (length - .28f) / 3;
            m.box({x, y - .024f, .02f}, {.022f, .014f, .25f}, kBlackMetal, All);
            m.box({x, y - .10f, -.105f}, {.022f, .16f, .012f}, kBlackMetal, Sides);
        }
        m.box({length / 2, y - .022f, .11f}, {length - .1f, .008f, .014f}, Paint(V{1.f, .80f, .50f}).lit(1.9f), Bottom | South | North);
        m.strip({.05f, y - .028f, .10f}, {length - .1f, 0, 0}, {0, 0, .016f}, y < 1.5f ? 16.f : 7.f, Lamps);
    }
}

// Breakfast bar: slatted oak front, stone waterfall ends. +x is the stool side.
void kitchenIsland(Mesh& m, V s) {
    const Paint stone{V{.90f, .89f, .86f}, mat::plaster, 1.6f};
    m.box({-.10f, s.y / 2, 0}, {s.x - .26f, s.y - .06f, s.z - .12f}, Paint(V{.23f, .33f, .30f}), Sides);
    m.box({-.10f, .04f, 0}, {s.x - .30f, .08f, s.z - .14f}, Paint(kBlack), Sides);
    const int slats = static_cast<int>((s.z - .12f) / .055f);
    for (int i = 0; i < slats; ++i) {
        const float z = -(s.z - .12f) / 2 + (i + .5f) * (s.z - .12f) / slats;
        m.box({s.x / 2 - .218f, s.y / 2 + .02f, z}, {.022f, s.y - .13f, .034f}, kOak.tinted(V{.86f + .07f * ((i * 5) % 4)}), South | North | East);
    }
    for (float z : {-1.f, 1.f}) m.bevel({0, (s.y - .05f) / 2, z * (s.z / 2 - .025f)}, {s.x, s.y - .05f, .05f}, .005f, stone, Sides);
    m.bevel({0, s.y - .025f, 0}, {s.x, .05f, s.z}, .008f, stone, All);
    m.box({s.x / 2 - .205f, s.y - .058f, 0}, {.012f, .010f, s.z - .2f}, Paint(V{1.f, .80f, .50f}).lit(1.8f), Bottom | East);
    m.strip({s.x / 2 - .20f, s.y - .06f, -s.z / 2 + .1f}, {.015f, 0, 0}, {0, 0, s.z - .2f}, 9.f, Lamps);
    m.tube({s.x / 2 - .12f, .19f, -s.z / 2 + .06f}, {s.x / 2 - .12f, .19f, s.z / 2 - .06f}, .016f, .016f, Paint(V{.78f, .58f, .30f}).shine(), 8);
}

void faucetAndSink(Mesh& m) {
    const Paint steel = Paint(V{.70f, .72f, .73f}, mat::brushed, .6f).shine();
    m.slab({0, .002f, 0}, .56f, .40f, .004f, .03f, steel, steel, 2);
    m.slab({0, .0045f, 0}, .50f, .34f, .002f, .03f, Paint(V{.17f, .18f, .185f}).shine(), Paint(V{.2f}), 2);
    m.slab({-.02f, .0058f, .02f}, .40f, .24f, .001f, .05f, Paint(V{.33f, .35f, .36f}).shine(), Paint(V{.2f}), 3);
    m.tube({0, .006f, .02f}, {0, .009f, .02f}, .022f, .022f, kChrome, 9, true);
    const Paint brass = Paint(V{.86f, .65f, .35f}).shine();
    m.lathe({0, 0, -.185f}, {{.026f, 0}, {.026f, .012f}, {.015f, .020f}, {.014f, .06f}}, brass, 10);
    m.curve({{0, .05f, -.185f}, {0, .26f, -.185f}, {0, .36f, -.12f}, {0, .33f, -.02f}, {0, .25f, .0f}}, 5, .0115f, brass, 8);
    m.tube({.014f, .055f, -.185f}, {.075f, .080f, -.185f}, .006f, .005f, brass, 6, true);
}

void recyclingBins(Mesh& m) {
    const std::array<V, 3> tones{V{.13f, .20f, .42f}, V{.16f, .40f, .28f}, V{.16f, .165f, .17f}};
    for (int i = 0; i < 3; ++i) {
        const float x = (i - 1) * .33f;
        m.bevel({x, .31f, 0}, {.31f, .60f, .34f}, .022f, Paint(tones[i]));
        m.bevel({x, .625f, 0}, {.32f, .035f, .35f}, .012f, Paint(tones[i] * .7f));
        if (i == 0) m.tube({x, .636f, 0}, {x, .646f, 0}, .075f, .075f, Paint(V{.02f}), 12, true);
        else m.box({x, .644f, 0}, {.20f, .006f, .05f}, Paint(V{.02f}));
        m.box({x, .44f, .171f}, {.10f, .10f, .003f}, Paint(V{.85f, .88f, .85f}), South);
    }
}

}  // namespace team07::hq
