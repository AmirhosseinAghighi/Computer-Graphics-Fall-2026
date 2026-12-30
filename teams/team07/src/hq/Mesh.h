#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "hq/AtlasRegions.h"

// A CPU-side mesh with the shape vocabulary of the office models. Models append triangles here at
// start-up; the renderer lights the vertices and compiles them into display lists.
namespace team07::hq {

using V = glm::vec3;
inline constexpr float kPi = 3.14159265f;

enum class Sheet { Materials, Screens };

struct Vertex {
    V position, normal;
    glm::vec2 uv;
    V color;     // albedo tint, multiplied by the texture
    V albedo;    // average surface colour for bounced light
    float glow;  // share of the colour that shines by itself when the lamps are on
};

// How a surface looks: a tint, an atlas region, and how many metres the region's width spans
// (0 stretches the whole region over each face).
struct Paint {
    V color{1.f};
    const Region* region = &mat::white;
    float metres = 0;
    float glow = 0;
    bool metal = false;
    Sheet sheet = Sheet::Materials;

    Paint(V tint = V{1.f}) : color(tint) {}
    Paint(V tint, const Region& area, float width = 0) : color(tint), region(&area), metres(width) {}
    Paint shine() const { Paint p = *this; p.metal = true; return p; }
    Paint lit(float amount = 1) const { Paint p = *this; p.glow = amount; return p; }
    Paint tinted(V tint) const { Paint p = *this; p.color *= tint; return p; }
};
// A picture from the screens-and-prints sheet, stretched over the face.
Paint print(const Region& area, V tint = V{1.f});

enum Face : unsigned { East = 1, West = 2, Top = 4, Bottom = 8, South = 16, North = 32, Sides = 51, NoBottom = 55, All = 63 };

// Light is baked per channel so the running office can mix day, night and the deployment event.
enum Channel { Sky, Lamps, Glow, Accent, Task, kChannels };  // daylight, warm lamps, monitors, green brand light, Richard's lamp

struct Emitter {
    V position, u{0.f}, v{0.f};  // a point when u and v are zero, otherwise a parallelogram facing cross(u, v)
    float power;                 // radiant exitance for areas, intensity for points
    Channel channel;
    V axis{0.f};                 // pendants and desk lamps throw light around this axis
};

enum class Show {
    Code, Log, Diff, Anton, Btc, Chat, Net, Weissman, SeeFood, Wallpaper, Kiosk, Fridge, NewInternet, Clock,
    Presentation, Espresso, Off, Tablet
};
// A live screen; `corner` is its lower left as seen from the front.
struct Display {
    Show show;
    V corner, u, v;
    float phase;
    int station;  // desk id, or -1
};
struct Led {
    V position;
    V u, v;      // half extents
    V color;
    float rate;  // 0 = steady
    float phase;
};

class Mesh {
public:
    // Places everything drawn during its lifetime.
    class Scope {
    public:
        explicit Scope(Mesh& mesh, const glm::mat4& local) : mesh_(mesh), saved_(mesh.frame_) { mesh.frame_ = saved_ * local; }
        ~Scope() { mesh_.frame_ = saved_; }
        Scope(const Scope&) = delete;
        Scope& operator=(const Scope&) = delete;
    private:
        Mesh& mesh_;
        glm::mat4 saved_;
    };
    // `quality` below 1 builds the same models from fewer segments, for use at a distance.
    explicit Mesh(float quality = 1) : quality_(quality) {}

    bool lean() const { return quality_ < 1; }
    bool coarse() const { return quality_ < .4f; }

    [[nodiscard]] Scope at(V position, float yaw = 0, float pitch = 0, float roll = 0);
    [[nodiscard]] Scope scaled(V factor);

    void quad(V corner, V across, V up, const Paint& paint);
    void tri(V a, V b, V c, const Paint& paint);
    void polygon(const std::vector<V>& points, const Paint& paint);  // convex fan
    void box(V center, V size, const Paint& paint, unsigned faces = NoBottom);
    void bevel(V center, V size, float edge, const Paint& paint, unsigned faces = NoBottom);
    void slab(V center, float width, float depth, float height, float corner, const Paint& top, const Paint& side, int segments = 3);
    void tube(V a, V b, float r0, float r1, const Paint& paint, int sides = 8, bool capEnd = false, bool capStart = false);
    void path(const std::vector<V>& points, float radius, const Paint& paint, int sides = 5);
    void curve(const std::vector<V>& controls, int steps, float radius, const Paint& paint, int sides = 5);
    void lathe(V base, const std::vector<glm::vec2>& profile, const Paint& paint, int sides = 12);
    void puff(V center, V size, const Paint& paint, float softness = .45f, int slices = 12, int stacks = 6);
    void surface(int columns, int rows, const std::function<V(float, float)>& shape, const Paint& paint);

    // Things that live in the model but are lit or animated elsewhere. Coordinates follow the current scope.
    void display(Show show, V corner, V across, V up, float phase = 0, int station = -1);
    void lamp(V position, float power, Channel channel = Lamps, V axis = V{0.f});
    void strip(V corner, V across, V up, float power, Channel channel);
    void led(V position, V right, V up, V color, float rate = 0, float phase = 0);
    V place(V local) const { return V{frame_ * glm::vec4(local, 1)}; }
    V turn(V direction) const { return glm::mat3(frame_) * direction; }

    std::vector<Display> displays;
    std::vector<Emitter> emitters;
    std::vector<Led> leds;

    const std::vector<Vertex>& vertices() const { return vertices_; }
    const std::vector<std::uint32_t>& triangles(Sheet sheet) const { return triangles_[static_cast<int>(sheet)]; }
    size_t corners() const { return triangles_[0].size() + triangles_[1].size(); }

private:
    int fewer(int segments, int least) const { return quality_ >= 1 ? segments : std::min(segments, std::max(least, static_cast<int>(segments * quality_ + .5f))); }
    std::uint32_t add(V position, V normal, glm::vec2 st, const Paint& paint);
    void face(const std::array<V, 4>& p, const std::array<V, 4>& n, glm::vec2 size, const Paint& paint);
    void link(const Paint& paint, std::uint32_t a, std::uint32_t b, std::uint32_t c);

    std::vector<Vertex> vertices_;
    std::array<std::vector<std::uint32_t>, 2> triangles_;
    glm::mat4 frame_{1.f};
    float quality_;
};

}  // namespace team07::hq
