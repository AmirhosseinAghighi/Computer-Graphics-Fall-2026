#pragma once

#include "Geometry.h"
#include "ScrantonOffice.h"

namespace team07 {

struct Finishes {
    GLuint signs{}, panoramas{}, wallpaper{}, panels{}, lights{}, concrete{};
    GLuint carpet{}, wood{}, ceiling{}, marble{}, code{};
    void init(citylab::Context& ctx, const ScrantonOffice& office);
};

// panoramas.png stacks three horizontally repeating strips: v range of each.
struct Strip {
    float low, span;
};
inline constexpr Strip kMoonStrip{0.7075f, 0.3125f}, kDistrictStrip{0.4228f, 0.3110f}, kSkylineStrip{0.0010f, 0.4195f};

inline constexpr float kPodium = 2.94f;
inline constexpr float kPlazaFront = 36.0f;
inline constexpr bool themed(int level) {
    return level >= 2 && level <= 6;
}

void drawLevel(const Finishes& f, int level, double time, const glm::vec3& eye);
void addLevelColliders(citylab::Context& ctx, int level, const glm::vec3& origin);
void drawSign(GLuint atlas, int index, glm::vec3 center, float width, float angle = 0.0f);
void drawPodium(const citylab::Context& ctx, const Finishes& f);
void addPodiumColliders(citylab::Context& ctx);

}  // namespace team07
