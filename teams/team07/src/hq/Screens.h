#pragma once

#include <citylab/CityLab.h>

#include "hq/Mesh.h"
#include "hq/Story.h"

namespace team07::hq {

struct ScreenClock {
    float time;   // seconds, wraps never
    float hour;   // of the city day
    int day;
    V eye;
};

// Draws one live screen. Expects the screens-and-prints sheet to be bound, unlit, with blending on.
void drawScreen(const Display& display, const Story& story, const ScreenClock& now);
// The whole picture as a single quad, for screens too far away to read.
void drawThumbnail(const Display& display, const Story& story);
// Colour a screen throws on polished surfaces.
V screenColor(const Display& display, const Story& story);

}  // namespace team07::hq
