#include "models/Models.h"

namespace team07::hq {

void keyboard(Mesh& m, V body, bool backlit) {
    const auto tilt = m.at({0, .012f, 0}, 0, 3);
    m.slab({0, 0, 0}, .345f, .130f, .018f, .010f, Paint(body), Paint(body * .8f), 2);
    if (backlit) m.quad({-.168f, .0096f, .061f}, {.336f, 0, 0}, {0, 0, -.122f}, Paint(V{.25f, .95f, .65f}).lit(.7f));
    m.quad({-.164f, .0105f, .058f}, {.328f, 0, 0}, {0, 0, -.116f}, Paint(V{1.f} * (glm::length(body) > .9f ? 1.5f : 1.f), mat::keyboard));
    m.curve({{.05f, 0, -.065f}, {.07f, -.004f, -.13f}, {.02f, -.005f, -.20f}, {.05f, -.006f, -.28f}}, 3, .003f, Paint(kBlack), 4);
}

void mouse(Mesh& m, V body) {
    m.puff({0, .014f, 0}, {.062f, .038f, .108f}, Paint(body).shine(), .75f, 10, 6);
    m.box({0, .031f, -.026f}, {.007f, .006f, .020f}, Paint(kBlack));
}

// Folded over-ear headphones lying on the desk.
void headphones(Mesh& m, V cups) {
    for (float s : {-1.f, 1.f}) {
        const auto cup = m.at({s * .078f, .040f, 0}, s * 68, 12);
        m.puff({0, 0, 0}, {.078f, .090f, .036f}, Paint(cups).shine(), .8f, 10, 6);
        m.puff({0, 0, -s * .0f - .016f}, {.070f, .080f, .024f}, Paint(V{.07f}, mat::leather), .8f, 10, 5);
    }
    std::vector<V> band;
    for (int i = 0; i <= 10; ++i) {
        const float a = kPi * i / 10;
        band.push_back({.084f * std::cos(a), .055f + .016f * std::sin(a), -.112f * std::sin(a) - .004f});
    }
    m.path(band, .0085f, Paint(kBlack), 6);
}

void deskPhone(Mesh& m) {
    m.bevel({0, .025f, 0}, {.17f, .05f, .19f}, .012f, Paint(kBlack));
    m.bevel({-.055f, .062f, 0}, {.045f, .028f, .19f}, .010f, kBlackMetal);
}

void conferenceSpeaker(Mesh& m) {
    for (int i = 0; i < 3; ++i) {
        const auto arm = m.at({0, 0, 0}, i * 120.f);
        m.slab({0, .012f, .075f}, .062f, .16f, .024f, .03f, Paint(V{.16f}, mat::perforated, .3f), kBlackMetal, 3);
    }
    m.lathe({0, 0, 0}, {{.075f, 0}, {.072f, .022f}, {.050f, .032f}, {0, .034f}}, kBlackMetal, 14);
    m.tube({0, .033f, 0}, {0, .035f, 0}, .026f, .026f, Paint(V{.2f}), 12, true);
    for (int i = 0; i < 3; ++i) {
        const float a = kPi / 180 * (i * 120 + 60);
        m.led({.056f * std::sin(a), .0322f, .056f * std::cos(a)}, {.007f * std::cos(a), 0, -.007f * std::sin(a)}, {-.002f * std::sin(a), 0, -.002f * std::cos(a)}, {.3f, 1.f, .5f}, .5f, 0);
    }
}

// The thumb drive. Everything that matters, in 11 grams of orange plastic.
void usbDrive(Mesh& m) {
    m.bevel({0, .006f, 0}, {.022f, .011f, .046f}, .003f, Paint(V{1.f, .40f, .05f}).lit(.25f));
    m.box({0, .006f, .030f}, {.013f, .006f, .015f}, kChrome);
    m.tube({0, .006f, -.024f}, {0, .006f, -.030f}, .004f, .004f, kChrome, 6, true);
}

void deskFan(Mesh& m) {
    m.lathe({0, 0, 0}, {{.075f, 0}, {.072f, .012f}, {.018f, .026f}, {.012f, .035f}, {.012f, .14f}}, Paint(V{.80f, .84f, .82f}).shine(), 12);
    for (float r : {.095f, .066f, .034f})
        for (float z : {-.018f, .026f}) {
            std::vector<V> ring;
            for (int i = 0; i <= 14; ++i) ring.push_back({r * std::cos(2 * kPi * i / 14), .22f + r * std::sin(2 * kPi * i / 14), z + (r < .08f && z > 0 ? .008f : 0)});
            m.path(ring, .0018f, kChrome, 3);
        }
    m.tube({0, .22f, -.055f}, {0, .22f, -.004f}, .022f, .028f, Paint(V{.80f, .84f, .82f}).shine(), 9, false, true);
    m.tube({0, .15f, -.030f}, {0, .21f, -.040f}, .011f, .011f, kChrome, 6);
}

}  // namespace team07::hq
