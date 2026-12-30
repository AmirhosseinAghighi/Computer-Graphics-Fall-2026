#include "hq/rooms/GlassWalls.h"

#include "models/Models.h"
#include "hq/Layout.h"

namespace team07::hq {

void buildGlassRun(Mesh& m, int index) {
    const Pane& p = kPanes[index];
    const V run = p.end - p.start;
    const auto place = m.at(p.start, glm::degrees(std::atan2(-run.z, run.x)));
    glassFrame(m, glm::length(run), p.bays, kGlassTop);
}

void buildGlassDoor(Mesh& m, int door) {
    {
        const auto leaf = m.at(kDoors[door].hinge, kDoors[door].yaw);
        glassDoor(m, kDoors[door].width);
    }
    // The empty frame the leaf belongs to.
    const float x = door ? kCeoEast : kConWest, a = door ? kCeoDoor : kConDoor, b = door ? kCeoSouth : kConSouth;
    const Paint frame = Paint(V{.10f, .11f, .115f}).shine();
    m.box({x, kGlassTop - .52f, (a + b) / 2}, {.055f, .05f, b - a}, frame, All);
    m.box({x, kGlassTop - .025f, (a + b) / 2}, {.055f, .05f, b - a}, frame, All);
    m.box({x, kGlassTop + .16f, (a + b) / 2}, {.06f, .32f, b - a}, Paint(V{.80f, .80f, .76f}), Sides | Bottom);
    m.box({x, .004f, (a + b) / 2}, {.09f, .008f, b - a}, kChrome, Top | East | West);
}

}  // namespace team07::hq
