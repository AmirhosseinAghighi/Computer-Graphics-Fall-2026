#include "hq/Mood.h"

#include <algorithm>
#include <cmath>

namespace team07::hq {

Mood moodFor(float day, float hour, float time, const Story& story) {
    day = glm::smoothstep(0.f, 1.f, day);
    const float dusk = 4 * day * (1 - day), evening = hour > 12 ? 1.f : .6f;
    V sky = glm::mix(V{.24f, .33f, .56f}, V{5.0f, 5.05f, 5.1f}, day) + V{.8f, .28f, -.08f} * dusk * evening;
    float lamps = glm::mix(1.f, .34f, day), screens = glm::mix(1.f, .45f, day), signs = glm::mix(1.f, .55f, day);
    V warm{4.3f, 3.05f, 1.85f}, blue{.95f, 1.65f, 2.5f}, brand{.55f, 2.7f, 1.45f}, task{4.4f, 3.0f, 1.65f};
    const float t = story.clock;
    const float flicker = std::fmod(time * 7.3f, 1.f) < .5f || std::fmod(time * 2.9f, 1.f) < .55f ? 1.f : .62f;
    switch (story.act) {
        case Act::Building:  // the building leans in
            lamps *= 1 - .40f * glm::smoothstep(0.f, 9.f, t);
            screens *= 1 + .5f * glm::smoothstep(2.f, 12.f, t);
            signs *= 1 + .9f * glm::smoothstep(4.f, 20.f, t) * (.85f + .15f * std::sin(t * 2.4f));
            break;
        case Act::Warning:
            lamps *= .60f * flicker;
            screens *= 1.4f;
            brand = glm::mix(brand, V{3.2f, 1.5f, .25f}, glm::smoothstep(0.f, 3.f, t));
            signs *= 1.7f;
            break;
        case Act::Anton: {
            const float pulse = .70f + .30f * std::sin(t * 1.9f), in = glm::smoothstep(0.f, 1.2f, t);
            warm = glm::mix(warm, V{4.2f, .62f, .30f}, in);
            blue = glm::mix(blue, V{2.7f, .5f, .3f}, in);
            brand = glm::mix(V{3.2f, 1.5f, .25f}, V{3.7f, .32f, .15f}, in);
            lamps = glm::mix(lamps * .6f, .36f * pulse, in);
            screens *= 1.5f, signs = 1.9f * pulse;
            sky *= 1 - .45f * in;
            break;
        }
        case Act::Killed: {  // everything off, then the lamps come back one breath at a time
            const float back = glm::smoothstep(2.4f, 6.5f, t);
            lamps *= .02f + .98f * back * (t < 5 ? flicker : 1.f);
            screens *= .05f + .95f * glm::smoothstep(3.f, 8.f, t);
            signs *= back;
            break;
        }
        case Act::Restored: {
            const float glow = glm::smoothstep(0.f, 1.5f, t) * (1 - glm::smoothstep(14.f, 19.f, t));
            signs = glm::mix(signs, 2.6f, glow);
            screens = glm::mix(screens, 1.3f, glow);
            warm = glm::mix(warm, V{3.7f, 3.4f, 2.1f}, glow);
            break;
        }
        case Act::Burgers:
            warm = V{4.7f, 2.8f, 1.2f};
            break;
        default: break;
    }
    return {{sky, warm * lamps, blue * screens, brand * signs, task * (story.lampOn ? 1.f : 0.f)}, lamps, signs};
}

float difference(const Mood& a, const Mood& b) {
    float most = std::max(std::abs(a.lamps - b.lamps), std::abs(a.signs - b.signs)) * .6f;
    for (int k = 0; k < kChannels; ++k) {
        const V d = glm::abs(a.color[k] - b.color[k]);
        most = std::max({most, d.x, d.y, d.z});
    }
    return most;
}

}  // namespace team07::hq
