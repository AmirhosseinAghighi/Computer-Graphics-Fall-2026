#include "hq/Scene.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>

namespace team07::hq {

Mesh& Scene::chunk(const std::string& name, float range, bool outside) {
    chunks.push_back({name, Mesh(quality_), range, outside});
    return chunks.back().mesh;
}

int Scene::plane(V origin, V u, V v, float density) {
    const auto texels = [density](float metres) { return std::max(6, static_cast<int>(std::lround(metres * density))); };
    planes.push_back({origin, u, v, texels(glm::length(u)), texels(glm::length(v))});
    return static_cast<int>(planes.size()) - 1;
}

void Scene::tile(int id, Rect area, const Paint& paint, int layer, const std::vector<Rect>& holes) {
    std::vector<Rect> pieces{area};
    for (const Rect& hole : holes) {
        std::vector<Rect> rest;
        for (const Rect& p : pieces) {
            const Rect cut{glm::max(p.low, hole.low), glm::min(p.high, hole.high)};
            if (cut.low.x >= cut.high.x || cut.low.y >= cut.high.y) {
                rest.push_back(p);
                continue;
            }
            const auto keep = [&](glm::vec2 a, glm::vec2 b) { if (b.x - a.x > 1e-4f && b.y - a.y > 1e-4f) rest.push_back({a, b}); };
            keep(p.low, {cut.low.x, p.high.y});
            keep({cut.high.x, p.low.y}, p.high);
            keep({cut.low.x, p.low.y}, {cut.high.x, cut.low.y});
            keep({cut.low.x, cut.high.y}, {cut.high.x, p.high.y});
        }
        pieces = rest;
    }
    const Plane& plane = planes[id];
    const glm::vec2 extent{glm::length(plane.u), glm::length(plane.v)};
    const Region& r = *paint.region;
    const float wide = paint.metres > 0 ? paint.metres : extent.x, tall = paint.metres > 0 ? wide * r.span.y / r.span.x : extent.y;
    for (const Rect& p : pieces) {
        const int i0 = static_cast<int>(std::floor(p.low.x / wide + 1e-4f)), i1 = static_cast<int>(std::ceil(p.high.x / wide - 1e-4f));
        const int j0 = static_cast<int>(std::floor(p.low.y / tall + 1e-4f)), j1 = static_cast<int>(std::ceil(p.high.y / tall - 1e-4f));
        for (int i = i0; i < i1; ++i)
            for (int j = j0; j < j1; ++j) {
                const glm::vec2 corner{i * wide, j * tall};
                const glm::vec2 a = glm::max(p.low, corner), b = glm::min(p.high, corner + glm::vec2{wide, tall});
                PlanePatch patch{id, {}, {}, paint.color, glm::min(paint.color * r.tone, V{.95f}), layer == 2 ? .006f : 0.f, paint.sheet, layer};
                const bool flip = layer == 0 && (i * 5 + j * 3) % 4 > 1;  // vary neighbouring floor slabs
                for (const glm::vec2 q : {a, glm::vec2{b.x, a.y}, b, glm::vec2{a.x, b.y}}) {
                    glm::vec2 s = (q - corner) / glm::vec2{wide, tall};
                    if (flip) s = glm::vec2{1.f} - s;
                    patch.at.push_back(q / extent);
                    patch.uv.push_back(r.origin + r.span * s);
                }
                patches.push_back(patch);
            }
    }
}

void Scene::polygon(int id, const std::vector<glm::vec2>& metres, const Paint& paint, int layer, float lift) {
    const Plane& plane = planes[id];
    const glm::vec2 extent{glm::length(plane.u), glm::length(plane.v)};
    const Region& r = *paint.region;
    PlanePatch patch{id, {}, {}, paint.color, glm::min(paint.color * r.tone, V{.95f}), lift, paint.sheet, layer};
    // Texture axes follow the first edge, so rugs can be laid at an angle.
    const glm::vec2 x = glm::normalize(metres[1] - metres[0]), y{-x.y, x.x};
    glm::vec2 lo{1e9f}, hi{-1e9f};
    for (const glm::vec2& p : metres) {
        const glm::vec2 q{glm::dot(p, x), glm::dot(p, y)};
        lo = glm::min(lo, q), hi = glm::max(hi, q);
    }
    for (const glm::vec2& p : metres) {
        const glm::vec2 q = (glm::vec2{glm::dot(p, x), glm::dot(p, y)} - lo) / (hi - lo);
        patch.at.push_back(p / extent);
        patch.uv.push_back(r.origin + r.span * q);
    }
    patches.push_back(patch);
}

int Scene::top(V c, float w, float d, float corner, const Paint& paint, float yaw, float density) {
    const float a = glm::radians(yaw);
    const V right{std::cos(a), 0, -std::sin(a)}, back{-std::sin(a), 0, -std::cos(a)};
    const int id = plane(c - right * (w / 2) - back * (d / 2), right * w, back * d, density);
    std::vector<glm::vec2> ring;
    const float inset = .004f;
    for (int q = 0; q < 4; ++q) {
        const glm::vec2 pivot{q == 0 || q == 3 ? w - corner : corner, q < 2 ? d - corner : corner};
        for (int i = 0; i <= 3; ++i) {
            const float t = kPi / 2 * (q + i / 3.f);
            ring.push_back(pivot + (corner - inset) * glm::vec2{std::cos(t), std::sin(t)});
        }
    }
    // Start on a long edge so the grain follows the length.
    std::rotate(ring.begin(), ring.begin() + 11, ring.end());
    polygon(id, ring, paint, 1);
    return id;
}

void Scene::finish() {
    std::vector<size_t> order(planes.size());
    std::iota(order.begin(), order.end(), 0);
    std::stable_sort(order.begin(), order.end(), [&](size_t a, size_t b) { return planes[a].height > planes[b].height; });
    // Shelf packing into free columns: the big floor first, everything else to its right and below.
    int x = 0, y = 0, shelf = 0, left = 0, top = 0;
    for (size_t i : order) {
        Plane& p = planes[i];
        if (x + p.width + 2 > kMapWidth) {
            y = top = top + shelf;
            x = left;
            shelf = 0;
        }
        p.x = x + 1;
        p.y = y + 1;
        x += p.width + 2;
        if (i == order[0]) {
            left = p.width + 2;
            shelf = 0;
            continue;
        }
        shelf = std::max(shelf, p.height + 2);
        if (p.y + p.height >= kMapHeight || p.x + p.width >= kMapWidth) throw std::runtime_error("headquarters light map is full");
    }
    for (Chunk& c : chunks) {
        c.low = V{1e9f}, c.high = V{-1e9f};
        for (const Vertex& v : c.mesh.vertices()) c.low = glm::min(c.low, v.position), c.high = glm::max(c.high, v.position);
    }
}

Scene buildScene(float quality) {
    Scene scene(quality);
    scene.chunks.reserve(96);  // models keep references while a room is being built
    buildShell(scene);
    buildLounge(scene);
    buildEngineering(scene);
    buildRichardsOffice(scene);
    buildConference(scene);
    buildKitchen(scene);
    buildBreakout(scene);
    scene.finish();
    return scene;
}

}  // namespace team07::hq
