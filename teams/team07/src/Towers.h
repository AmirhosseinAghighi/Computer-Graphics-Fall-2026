#pragma once

#include <citylab/CityLab.h>

#include "Interiors.h"
#include "Headquarters.h"

namespace team07 {
inline constexpr float kTowerHalfWidth = 8.0f;

struct Tower {
    glm::vec3 position;
    bool north;
    ScrantonOffice scranton{};
};

bool insideHeadquarters(const Tower& tower, const glm::vec3& eye);
void drawTower(const Tower& tower, const citylab::Frame& frame, const Finishes& finishes,
               const Headquarters& headquarters, bool useDistantOffice = false);
glm::vec3 headquartersOrigin(const Tower& tower);
void addTowerColliders(citylab::Context& ctx, const Tower& tower);

}  // namespace team07
