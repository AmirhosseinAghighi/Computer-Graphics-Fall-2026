#include "models/Models.h"

namespace team07::hq {

// A thin-bezel monitor standing on its desk. The picture is a live Display on the +z side.
void monitor(Mesh& m, Show show, const ScreenStyle& style, float phase, int station) {
    float w = style.width, h = w * style.aspect;
    if (style.portrait) std::swap(w, h);
    const Paint shell = Paint(style.shell).shine();
    const float mid = style.arm ? .30f + h * .16f : .14f + h / 2;
    if (style.arm) {
        m.tube({0, 0, -.19f}, {0, mid - .02f, -.19f}, .016f, .016f, kChrome, 8, true);
        m.lathe({0, 0, -.19f}, {{.05f, 0}, {.05f, .012f}, {.022f, .020f}}, kBlackMetal, 10);
        m.path({{0, mid - .05f, -.19f}, {.10f, mid - .03f, -.14f}, {.02f, mid, -.05f}}, .014f, kChrome, 6);
    } else {
        m.slab({0, .006f, -.05f}, .24f, .17f, .012f, .03f, shell, shell, 2);
        m.surface(1, 3, [&](float u, float v) { return V{(u - .5f) * .07f, .01f + v * mid, -.10f + .06f * v * v}; }, shell);
        m.surface(1, 3, [&](float u, float v) { return V{(.5f - u) * .07f, .01f + v * mid, -.112f + .06f * v * v}; }, shell);
    }
    m.bevel({0, mid, -.012f}, {w, h, .022f}, .006f, shell, All);
    if (!m.coarse()) m.bevel({0, mid - .02f, -.034f}, {w * .52f, h * .50f, .030f}, .012f, shell, All);
    if (!m.coarse()) m.quad({w * .16f, mid + h * .05f, -.0495f}, {-w * .32f, 0, 0}, {0, h * .10f, 0}, Paint(V{.5f}, mat::vent));
    m.quad({-w / 2 + .004f, mid - h / 2 + .004f, -.0002f}, {w - .008f, 0, 0}, {0, h - .008f, 0}, Paint(V{.02f}));
    const float edge = .008f;
    m.display(show, {-w / 2 + edge, mid - h / 2 + edge + .010f, .0015f}, {w - 2 * edge, 0, 0}, {0, h - 2 * edge - .010f, 0}, phase, station);
    m.led({w / 2 - .03f, mid - h / 2 + .009f, .0018f}, {.006f, 0, 0}, {0, .0018f, 0}, {.35f, .95f, .75f});
}

void laptop(Mesh& m, Show show, bool stickers, float phase, int station, float open) {
    const Paint alloy = Paint(V{.66f, .67f, .68f}, mat::brushed, .5f).shine();
    m.slab({0, .008f, 0}, .325f, .225f, .014f, .014f, alloy, alloy, 2);
    m.quad({-.142f, .0157f, .018f}, {.284f, 0, 0}, {0, 0, -.105f}, Paint(V{1.f}, mat::keyboard));
    m.quad({-.052f, .0157f, .102f}, {.104f, 0, 0}, {0, 0, -.068f}, alloy.tinted(V{.86f}));
    const auto lid = m.at({0, .015f, -.108f}, 0, 90 - open);
    m.bevel({0, .108f, -.004f}, {.325f, .216f, .008f}, .003f, alloy, All);
    m.quad({-.158f, .006f, .0004f}, {.316f, 0, 0}, {0, .206f, 0}, Paint(V{.02f}));
    m.display(show, {-.152f, .012f, .0014f}, {.304f, 0, 0}, {0, .194f, 0}, phase, station);
    if (stickers) m.quad({.15f, .010f, -.0085f}, {-.30f, 0, 0}, {0, .198f, 0}, Paint(V{1.f}, mat::stickers));
    else m.quad({.018f, .092f, -.0085f}, {-.036f, 0, 0}, {0, .036f, 0}, Paint(V{.9f, 1.f, .95f}).lit(.6f));
}

void wallDisplay(Mesh& m, Show show, float width, float height) {
    m.bevel({0, 0, .03f}, {width, height, .05f}, .008f, kBlackMetal, All);
    m.display(show, {-width / 2 + .015f, -height / 2 + .02f, .0565f}, {width - .03f, 0, 0}, {0, height - .035f, 0}, 0, -1);
    m.box({0, -height / 2 - .035f, .035f}, {width * .62f, .045f, .05f}, Paint(V{.10f}, mat::perforated, .4f), All);
}

// A steel lectern at the head of the main aisle: the console for the last build.
void deploymentKiosk(Mesh& m) {
    m.bevel({0, .012f, 0}, {.50f, .024f, .38f}, .006f, kBlackMetal);
    m.bevel({0, .50f, -.02f}, {.13f, .96f, .10f}, .012f, kBlackMetal);
    m.box({0, .55f, .032f}, {.012f, .82f, .004f}, Paint(V{.45f, 1.f, .75f}).lit(1.f), South);
    const auto head = m.at({0, 1.06f, 0}, 0, -32);
    m.bevel({0, 0, 0}, {.52f, .33f, .035f}, .010f, kBlackMetal, All);
    m.display(Show::Kiosk, {-.245f, -.150f, .0185f}, {.49f, 0, 0}, {0, .30f, 0}, 0, -1);
    // The oversized button Jared insisted on.
    m.tube({0, -.20f, .012f}, {0, -.20f, .035f}, .050f, .046f, kChrome, 14, true);
}

}  // namespace team07::hq
