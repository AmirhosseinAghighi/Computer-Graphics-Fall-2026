#pragma once

#include <string>
#include <vector>

#include "hq/Mesh.h"

namespace team07::hq {

// A flat surface whose light is stored per texel in the shared light map.
struct Plane {
    V origin, u, v;  // full extents; the lit side is cross(u, v)
    int width, height;
    int x = 0, y = 0;  // position in the light map, set by Scene::pack()
};

// Painted area on a plane. Rugs share the floor's light and sit a little above it.
struct PlanePatch {
    int plane;
    std::vector<glm::vec2> at;  // 0..1 across the plane
    std::vector<glm::vec2> uv;
    V tint;
    V albedo;
    float lift;
    Sheet sheet;
    int layer;  // 0 = the reflective floor, 1 = walls and tops, 2 = rugs
};

struct Chunk {
    std::string name;
    Mesh mesh;
    float range;      // metres from the eye beyond which it is not worth drawing; 0 = always
    bool outside;     // visible through the facade windows from the plaza
    V low{0.f}, high{0.f};
};

class Scene {
public:
    explicit Scene(float quality = 1) : quality_(quality) {}

    static constexpr int kMapWidth = 1024, kMapHeight = 512;

    Mesh& chunk(const std::string& name, float range = 0, bool outside = false);
    int plane(V origin, V u, V v, float texelsPerMetre);
    // Tiles a rectangle given in metres on the plane, leaving out `holes`.
    struct Rect {
        glm::vec2 low, high;
    };
    void tile(int plane, Rect area, const Paint& paint, int layer, const std::vector<Rect>& holes = {});
    void polygon(int plane, const std::vector<glm::vec2>& metres, const Paint& paint, int layer, float lift = 0);
    // A light-mapped, rounded table top.
    int top(V center, float width, float depth, float corner, const Paint& paint, float yaw = 0, float texelsPerMetre = 26);

    void finish();  // packs the light map and measures the chunks

    std::vector<Plane> planes;
    std::vector<PlanePatch> patches;
    std::vector<Chunk> chunks;
    int floor = 0;

private:
    float quality_;
};

// The rooms; each adds its furniture, lamps and surfaces. Defined in hq/rooms/.
void buildShell(Scene& scene);
void buildLounge(Scene& scene);
void buildEngineering(Scene& scene);
void buildRichardsOffice(Scene& scene);
void buildConference(Scene& scene);
void buildKitchen(Scene& scene);
void buildBreakout(Scene& scene);

Scene buildScene(float quality = 1);

}  // namespace team07::hq
