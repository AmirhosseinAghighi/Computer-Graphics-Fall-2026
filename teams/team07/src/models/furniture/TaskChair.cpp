#include "models/Models.h"

namespace team07::hq {
namespace {

// Five-spoke base with twin-wheel casters and gas lift. The seat pivots at y = .44.
void casterBase(Mesh& m) {
    if (m.coarse()) {  // a star on a stem
        m.box({0, .25f, 0}, {.045f, .36f, .045f}, kBlackMetal, Sides);
        for (int i = 0; i < 3; ++i) {
            const auto turn = m.at({0, 0, 0}, i * 60.f);
            m.box({0, .065f, 0}, {.045f, .07f, .62f}, kBlackMetal, East | West | Top);
        }
        return;
    }
    m.lathe({0, 0, 0}, {{.055f, .085f}, {.050f, .115f}, {.030f, .135f}, {.026f, .29f}, {.020f, .30f}, {.020f, .43f}}, kBlackMetal, 8);
    for (int i = 0; i < 5; ++i) {
        const auto spoke = m.at({0, 0, 0}, i * 72.f + 9);
        m.surface(1, 3, [](float u, float v) {
            const float half = glm::mix(.034f, .017f, v);
            return V{(u - .5f) * 2 * half, glm::mix(.125f, .080f, v), .03f + v * .265f};
        }, kBlackMetal);
        for (float x : {-1.f, 1.f})
            m.quad({x > 0 ? .034f : -.017f, x > 0 ? .095f : .062f, x > 0 ? .03f : .295f}, {x > 0 ? -.017f : -.017f, x > 0 ? -.033f : .033f, x > 0 ? .265f : -.265f},
                   {0, .028f, 0}, kBlackMetal);
        m.tube({-.026f, .031f, .29f}, {.026f, .031f, .29f}, .031f, .031f, Paint(kBlack), 8, true, true);
    }
}

void arms(Mesh& m) {
    if (m.coarse()) {
        for (float s : {-1.f, 1.f}) m.box({s * .283f, .655f, .02f}, {.07f, .035f, .25f}, Paint(kBlack));
        return;
    }
    for (float s : {-1.f, 1.f}) {
        m.path({{s * .14f, .425f, .02f}, {s * .265f, .435f, .02f}, {s * .285f, .50f, .015f}, {s * .285f, .645f, .0f}}, .015f, kBlackMetal, 5);
        m.slab({s * .283f, .660f, .02f}, .072f, .25f, .030f, .030f, Paint(kBlack), Paint(kBlack), 2);
    }
}

}  // namespace

// An ergonomic mesh chair; the sitter faces -z.
void taskChair(Mesh& m, V fabric, bool headrest) {
    casterBase(m);
    m.slab({0, .428f, 0}, .30f, .28f, .034f, .06f, kBlackMetal, kBlackMetal, 2);
    m.puff({0, .482f, -.01f}, {.52f, .10f, .50f}, Paint(fabric, mat::fabric), .42f, 14, 5);
    const auto back = [](float u, float v) {
        const float x = u * 2 - 1, half = .20f + .055f * std::sin(kPi * std::min(1.f, v * .9f + .15f));
        const float lumbar = .035f * std::cos((v - .28f) * 5.f);
        return V{x * half * (1 - .10f * v * v), .56f + v * .54f + .015f * (1 - x * x) * v, .245f - lumbar + .055f * v - .055f * x * x};
    };
    m.surface(6, 6, back, Paint(fabric * 1.05f, mat::fabric));
    m.surface(6, 6, [&](float u, float v) { return back(1 - u, v) + V{0, 0, .016f}; }, Paint(fabric * .55f, mat::fabric));
    std::vector<V> rim;
    for (int i = 0; i <= 5; ++i) rim.push_back(back(0, i / 5.f) + V{0, 0, .008f});
    for (int i = 1; i <= 4; ++i) rim.push_back(back(i / 4.f, 1) + V{0, 0, .008f});
    for (int i = 4; i >= 0; --i) rim.push_back(back(1, i / 5.f) + V{0, 0, .008f});
    rim.push_back(back(.5f, 0) + V{0, 0, .008f});
    rim.push_back(rim.front());
    m.path(rim, .013f, kBlackMetal, 5);
    m.path({{0, .42f, .10f}, {0, .44f, .24f}, {0, .60f, .300f}, {0, .86f, .315f}}, .020f, kBlackMetal, 5);
    arms(m);
    if (headrest) {
        m.path({{0, 1.02f, .32f}, {0, 1.16f, .325f}}, .012f, kBlackMetal, 5);
        m.puff({0, 1.22f, .295f}, {.29f, .15f, .06f}, Paint(fabric, mat::leather), .5f, 10, 5);
    }
}

// Dinesh's bucket seat with red piping.
void racingChair(Mesh& m) {
    casterBase(m);
    const Paint leather{V{.105f, .105f, .115f}, mat::leather}, red{V{.72f, .06f, .10f}, mat::leather};
    m.slab({0, .428f, 0}, .32f, .30f, .034f, .05f, kBlackMetal, kBlackMetal, 2);
    m.puff({0, .480f, -.01f}, {.40f, .11f, .50f}, leather, .40f, 12, 5);
    for (float s : {-1.f, 1.f}) m.puff({s * .225f, .505f, -.01f}, {.11f, .14f, .48f}, red, .45f, 10, 5);
    const auto shell = [](float u, float v) {
        const float x = u * 2 - 1;
        const float shoulder = v < .62f ? .235f + .035f * std::sin(v / .62f * kPi) : glm::mix(.235f, .135f, (v - .62f) / .38f);
        const float wing = .10f * std::pow(std::abs(x), 2.4f);
        return V{x * shoulder, .53f + v * .80f + .02f * (1 - x * x) * v, .215f + .12f * v - wing};
    };
    m.surface(8, 8, shell, leather);
    m.surface(8, 6, [&](float u, float v) { return shell(1 - u, v) + V{0, .004f, .045f}; }, leather.tinted(V{.7f}));
    for (float s : {0.f, 1.f}) {
        std::vector<V> trim;
        for (int i = 0; i <= 8; ++i) trim.push_back(shell(s, i / 8.f) + V{0, 0, .018f});
        m.path(trim, .020f, red, 6);
    }
    std::vector<V> crown;
    for (int i = 0; i <= 4; ++i) crown.push_back(shell(i / 4.f, 1) + V{0, 0, .018f});
    m.path(crown, .020f, leather, 6);
    m.puff({0, .72f, .195f}, {.30f, .15f, .08f}, red, .45f, 10, 5);
    m.puff({0, 1.20f, .285f}, {.24f, .12f, .07f}, red, .45f, 10, 5);
    m.path({{0, .42f, .10f}, {0, .45f, .24f}, {0, .62f, .285f}}, .024f, kBlackMetal, 5);
    arms(m);
}

// High-backed shell chairs; the sitter faces -z.
void conferenceChair(Mesh& m, V fabric) {
    casterBase(m);
    const Paint cloth{fabric, mat::fabric};
    m.puff({0, .475f, -.01f}, {.50f, .085f, .50f}, cloth, .40f, 12, 4);
    const auto shell = [](float u, float v) {
        const float x = u * 2 - 1, half = glm::mix(.245f, .185f, v) + .02f * std::sin(kPi * v);
        return V{x * half, .47f + v * .62f - .035f * x * x * v * v, .225f - .05f * (1 - v) * (1 - v) + .10f * v - .075f * x * x * (1 - .45f * v)};
    };
    m.surface(6, 7, shell, cloth);
    m.surface(6, 7, [&](float u, float v) { return shell(1 - u, v) + V{0, .003f, .030f}; }, cloth.tinted(V{.62f}));
    std::vector<V> rim;
    for (int i = 0; i <= 5; ++i) rim.push_back(shell(0, i / 5.f) + V{0, 0, .015f});
    for (int i = 1; i <= 4; ++i) rim.push_back(shell(i / 4.f, 1) + V{0, 0, .015f});
    for (int i = 4; i >= 0; --i) rim.push_back(shell(1, i / 5.f) + V{0, 0, .015f});
    m.path(rim, .015f, cloth.tinted(V{.75f}), 5);
    for (float s : {-1.f, 1.f}) m.path({{s * .22f, .46f, .10f}, {s * .275f, .50f, .10f}, {s * .275f, .655f, .02f}, {s * .275f, .655f, -.16f}, {s * .25f, .60f, -.18f}}, .013f, kChrome, 5);
}

}  // namespace team07::hq
