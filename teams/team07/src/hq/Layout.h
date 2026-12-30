#pragma once

#include <array>
#include <cmath>
#include <vector>

#include "Geometry.h"

// The one place that knows where things stand on the headquarters floor. Rendering, light baking,
// collision, interaction and the tower facade all read these numbers.
//
// Office space: metres, floor at y = 0, +z towards the plaza, +x east (kitchen side).
namespace team07::hq {

using V = glm::vec3;

inline constexpr float kInner = 7.80f;         // inside face of the outer walls
inline constexpr float kCeiling = 3.14f;       // underside of the deck above
inline constexpr float kSill = .55f, kLintel = 2.62f;
inline constexpr float kDeskY = .74f;

// Stair opening shared with Towers.cpp.
inline constexpr float kHoleLeft = -6.61f, kHoleRight = -2.71f, kHoleBack = -2.68f, kHoleFront = 2.235f;

struct Window {
    int side;      // 0 front, 1 east, 2 back, 3 west: the face index used by the tower facade
    float center;  // along the face, in the face's own left-to-right coordinate
    float half;
};
inline constexpr std::array<Window, 8> kWindows{{
    {0, -6.80f, .72f},
    {0, .35f, 1.45f},
    {0, 3.62f, 1.38f},
    {1, .75f, 1.90f},
    {1, 5.35f, 1.20f},
    {2, 5.70f, 1.35f},
    {2, 1.95f, 1.30f},
    {3, -.20f, 1.90f},
}};
inline constexpr Window kLoungeWindow{3, 5.70f, 1.45f};
// Face coordinates to office coordinates; `out` is the distance from the tower axis.
inline V facePoint(int side, float along, float y, float out) {
    switch (side) {
        case 0: return {along, y, out};
        case 1: return {out, y, -along};
        case 2: return {-along, y, -out};
        default: return {-out, y, along};
    }
}
template <class Visit>
void visitWindows(Visit visit) {
    for (const Window& w : kWindows) visit(w);
    visit(kLoungeWindow);
}

inline constexpr std::array<glm::vec2, 4> kColumns{{{-2.05f, 2.72f}, {1.84f, 2.72f}, {-2.05f, -2.27f}, {1.84f, -2.27f}}};

// Two four-seat islands with a cross aisle between them.
struct Island {
    glm::vec2 center;
    float width, depth;
};
inline constexpr std::array<Island, 2> kIslands{{{{-.16f, -.12f}, 3.12f, 1.52f}, {{-.16f, -4.32f}, 3.12f, 1.52f}}};
struct Seat {
    glm::vec2 desk;  // centre of the seat's half of the desk edge
    float yaw;       // 0 looks north (-z)
};
inline Seat seat(int id) {
    const Island& island = kIslands[id / 4];
    const float x = (id % 2 ? .78f : -.78f);
    const bool north = id % 4 >= 2;
    return {island.center + glm::vec2{x, north ? -island.depth / 4 : island.depth / 4}, north ? 180.f : 0.f};
}

// Glass rooms.
inline constexpr float kConWest = 3.65f, kConNorth = -3.67f, kConSouth = 2.18f, kConDoor = .62f;
inline constexpr float kCeoEast = -3.63f, kCeoSouth = -4.07f, kCeoDoor = -5.55f;
inline constexpr float kGlassTop = 2.70f;

inline constexpr Block kConferenceTable{{5.72f, .37f, -.95f}, {1.16f, .74f, 2.72f}};
inline constexpr Block kRichardDesk{{-5.55f, .37f, -6.45f}, {1.78f, .74f, .80f}};
inline constexpr Block kSideboard{{-6.02f, .37f, -4.36f}, {1.70f, .74f, .42f}};
inline constexpr Block kKitchenRun{{7.44f, .46f, 5.47f}, {.70f, .92f, 4.10f}};
inline constexpr Block kFridge{{7.40f, .97f, 3.00f}, {.78f, 1.94f, .72f}};
inline constexpr Block kKitchenIsland{{5.16f, .53f, 5.60f}, {.86f, 1.06f, 2.66f}};
inline constexpr Block kMural{{4.72f, 1.55f, -7.66f}, {6.10f, 3.10f, .22f}};
inline constexpr std::array<Block, 3> kTiers{{
    {{4.72f, .19f, -6.62f}, {6.02f, .38f, 1.86f}},
    {{4.72f, .57f, -6.98f}, {6.02f, .38f, 1.14f}},
    {{3.10f, .95f, -7.27f}, {2.78f, .38f, .56f}},
}};
inline constexpr Block kLowTable{{5.20f, .19f, -4.72f}, {1.10f, .38f, .62f}};
inline constexpr Block kFeature{{-3.72f, 1.55f, 7.70f}, {4.36f, 3.10f, .20f}};
inline constexpr Block kSofa{{-3.86f, .40f, 6.98f}, {2.50f, .80f, .92f}};
inline constexpr Block kSofaReturn{{-5.52f, .40f, 6.40f}, {.92f, .80f, 2.08f}};
inline constexpr Block kLoungeTable{{-3.60f, .19f, 5.62f}, {1.24f, .38f, .70f}};
inline constexpr Block kArmchair{{-1.72f, .40f, 6.20f}, {.80f, .80f, .80f}};
inline constexpr Block kPingPong{{1.30f, .38f, 5.72f}, {2.30f, .76f, 1.28f}};
inline constexpr Block kBench{{-1.92f, .46f, -7.40f}, {2.70f, .92f, .70f}};
inline constexpr Block kRack{{1.18f, 1.02f, -7.36f}, {.62f, 2.04f, .76f}};
inline constexpr Block kKiosk{{2.22f, .55f, 3.02f}, {.52f, 1.10f, .40f}};
inline constexpr Block kDisplayCase{{-7.45f, .55f, 3.05f}, {.60f, 1.10f, 1.10f}};

inline constexpr Block kPresenter{{5.75f, 1.35f, -3.58f}, {2.70f, 2.70f, .08f}};  // felt wall behind the conference screen
inline constexpr glm::vec2 kRichardChair{-5.50f, -7.12f}, kGuestChair{-5.30f, -5.52f};
inline constexpr glm::vec2 kBins{5.62f, 7.56f}, kGong{-2.98f, -3.42f};
inline constexpr std::array<glm::vec2, 4> kStools{{{4.42f, 4.66f}, {4.40f, 5.30f}, {4.44f, 5.93f}, {4.34f, 6.58f}}};
inline constexpr std::array<glm::vec3, 6> kPlants{{  // x, z, radius
    {-2.12f, 7.18f, .20f}, {-6.86f, 7.20f, .20f}, {-1.36f, 7.36f, .16f}, {7.32f, -4.10f, .20f}, {1.95f, -5.42f, .16f}, {-7.42f, -4.48f, .16f}}};

struct Chair {
    glm::vec2 at;
    float yaw;
};
inline constexpr std::array<Chair, 7> kConferenceChairs{{
    {{4.80f, -1.82f}, -84}, {{4.72f, -.93f}, -97}, {{4.86f, -.06f}, -90}, {{6.64f, -1.80f}, 92}, {{6.76f, -.98f}, 74}, {{6.62f, -.10f}, 88}, {{5.52f, .98f}, 14}}};

struct Pane {
    V start, end;
    int bays;
};
inline constexpr std::array<Pane, 5> kPanes{{
    {{kConWest, 0, kConDoor}, {kConWest, 0, kConNorth}, 4},
    {{kConWest, 0, kConSouth}, {kInner, 0, kConSouth}, 4},
    {{kInner, 0, kConNorth}, {kConWest, 0, kConNorth}, 4},
    {{kCeoEast, 0, kCeoDoor}, {kCeoEast, 0, -kInner}, 2},
    {{-kInner, 0, kCeoSouth}, {kCeoEast, 0, kCeoSouth}, 4},
}};
// Doors stand open: hinge position, heading of the leaf in degrees, leaf length.
struct Leaf {
    V hinge;
    float yaw, width;
};
inline constexpr std::array<Leaf, 2> kDoors{{{{kConWest + .05f, 0, kConSouth - .10f}, 5, 1.44f}, {{kCeoEast - .05f, 0, kCeoSouth - .10f}, 176, 1.38f}}};

enum class Room { Outside, Floor, Richard, Conference };
Room roomAt(V position);

std::vector<Block> colliders();

}  // namespace team07::hq
