#pragma once

#include <vector>

#include <citylab/CityLab.h>

#include "hq/LightBaker.h"
#include "hq/Mood.h"
#include "hq/Scene.h"
#include "hq/Screens.h"

namespace team07::hq {

// Where the visitor is relative to the office floor.
struct View {
    V eye, forward, right, up;
    enum Where { Inside, Stairwell, Far } where;
    float distance;  // to the tower, for far views
};

// Owns the office's textures and display lists. Light is mixed from the baked channels and pressed
// into the lists a slice at a time, so a sunset or an alarm costs a little every frame.
class Renderer {
public:
    explicit Renderer(citylab::Context& ctx);

    void draw(const View& view, const Story& story, const Mood& mood, V sun, float daylight, const ScreenClock& clock);

private:
    struct Part {  // one level of detail of a chunk
        GLuint list = 0;
        std::vector<Light> light;
        const Mesh* mesh = nullptr;
        int pressed = -1;  // sweep whose light is in the list
    };
    struct Item {
        const Chunk* chunk = nullptr;
        std::array<Part, 3> parts;  // full, lean, coarse
        int level = 2;
        int due = 0;  // sweep this chunk should show
        size_t corners(int k) const { return parts[k].mesh->corners(); }
    };

    void relight(const Mood& target, size_t budget);
    void compile(Part& part) const;
    void compilePlanes();
    void uploadRows(int from, int to);
    bool visible(const View& view, V low, V high) const;
    bool throughOpening(V eye, V low, V high) const;

    void drawPlanes(int base) const;
    void drawReflections(const View& view, const Story& story, const Mood& mood, float daylight) const;
    void drawSunlight(V sun, float daylight) const;
    void drawChunks(const View& view, size_t budget);
    void drawProps(const Story& story, const Mood& mood, float time) const;
    void drawScreens(const View& view, const Story& story, const ScreenClock& clock) const;
    void drawLeds(const View& view, const Story& story, float time) const;
    void drawAir(const View& view, const Story& story, const Mood& mood, float time) const;
    void drawGlass(const View& view, const Mood& mood) const;
    void drawPrompt(const View& view, const Story& story, float time) const;
    void prop(const Mesh& mesh, const Mood& mood, V at, float yaw = 0, float pitch = 0, float roll = 0, float scale = 1) const;

    Scene scene_, lean_, coarse_;
    struct Seen {
        Item* item;
        float distance;
    };
    std::vector<Item> items_;
    std::vector<Seen> seen_;  // reused every frame
    V eye_{0.f}, forward_{0, 0, -1};
    std::vector<Light> map_;
    std::vector<unsigned char> pixels_;
    GLuint materials_ = 0, screens_ = 0, lightMap_ = 0;
    std::array<GLuint, 4> planeLists_{};  // floor paint, floor light, other paint, other light
    Mood applied_{}, sweep_{};
    size_t cursor_ = 0;
    int epoch_ = 0;
    bool sweeping_ = false, lit_ = false;

    // Things that move, modelled at the origin.
    Mesh burger_{.45f}, farBurger_{.3f}, rat_{.45f}, disc_, ball_, knight_, bishop_, rook_, pawn_, blades_, cup_, drive_;
    std::vector<Light> propLight_;  // coarse grid of light for things that move
    struct Anchor { V at; Light light; };
    std::vector<Anchor> anchors_;   // exact samples where props usually rest
    Light lightAt(V p) const;
};

}  // namespace team07::hq
