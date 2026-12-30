#pragma once

#include <array>

#include "hq/Mesh.h"
#include "hq/Story.h"

namespace team07::hq {

// The colour of every light channel at this moment, and how strongly lamps and signs shine by themselves.
struct Mood {
    std::array<V, kChannels> color;
    float lamps, signs;

    V light(const std::array<float, kChannels>& amount) const {
        V sum{0.f};
        for (int k = 0; k < kChannels; ++k) sum += color[k] * amount[k];
        return expose(sum);
    }
    // Film-like shoulder: bright pools roll off instead of clipping.
    static V expose(V sum) { return V{1.f} - glm::exp(sum * -2.9f); }
};

Mood moodFor(float daylight, float hour, float time, const Story& story);
float difference(const Mood& a, const Mood& b);

}  // namespace team07::hq
