#include "hq/Renderer.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include "models/Models.h"
#include "hq/Layout.h"

namespace team07::hq {
namespace {

constexpr float kDetailDistance = 4.2f, kLeanDistance = 7.5f;
constexpr size_t kGeometryBudget = 63500, kStairBudget = 50000, kLobbyBudget = 32000, kPlazaBudget = 20000;  // the rest of the plot is in view from outside
constexpr int kGx = 16, kGy = 4, kGz = 16;

class Pushed {
public:
    explicit Pushed(GLbitfield bits) { glPushAttrib(bits); }
    ~Pushed() { glPopAttrib(); }
    Pushed(const Pushed&) = delete;
    Pushed& operator=(const Pushed&) = delete;
};

float fraction(float v) { return v - std::floor(v); }

void corner(V p, glm::vec2 uv) {
    glTexCoord2f(uv.x, uv.y);
    glVertex3fv(&p.x);
}

void picture(const Region& r, V origin, V u, V v) {
    corner(origin, r.origin);
    corner(origin + u, r.origin + glm::vec2{r.span.x, 0});
    corner(origin + u + v, r.origin + r.span);
    corner(origin + v, r.origin + glm::vec2{0, r.span.y});
}

// Sutherland-Hodgman against one axis-aligned limit.
std::vector<glm::vec2> clip(const std::vector<glm::vec2>& shape, int axis, float limit, float sign) {
    std::vector<glm::vec2> out;
    for (size_t i = 0; i < shape.size(); ++i) {
        const glm::vec2 a = shape[i], b = shape[(i + 1) % shape.size()];
        const float da = sign * (a[axis] - limit), db = sign * (b[axis] - limit);
        if (da >= 0) out.push_back(a);
        if ((da >= 0) != (db >= 0)) out.push_back(a + (b - a) * (da / (da - db)));
    }
    return out;
}

}  // namespace

Renderer::Renderer(citylab::Context& ctx) : scene_(buildScene()), lean_(buildScene(.5f)), coarse_(buildScene(.3f)) {
    citylab::TextureOptions plain;
    plain.repeat = false;
    materials_ = ctx.loadTexture("assets/pied-piper-materials.png", plain);
    screens_ = ctx.loadTexture("assets/pied-piper-screens.png", plain);

    const LightBaker baker(scene_);
    map_ = baker.bakePlanes();
    pixels_.assign(map_.size() * 4, 255);
    citylab::TextureOptions flat = plain;
    flat.mipmaps = false;
    lightMap_ = ctx.createTexture(Scene::kMapWidth, Scene::kMapHeight, pixels_.data(), flat);

    const auto part = [&](const Chunk& chunk) {
        Part p;
        p.mesh = &chunk.mesh;
        p.list = glGenLists(1);
        p.light.reserve(chunk.mesh.vertices().size());
        for (const Vertex& v : chunk.mesh.vertices()) p.light.push_back(baker.at(v.position, v.normal));
        return p;
    };
    for (size_t i = 0; i < scene_.chunks.size(); ++i) items_.push_back({&scene_.chunks[i], {part(scene_.chunks[i]), part(lean_.chunks[i]), part(coarse_.chunks[i])}});
    compilePlanes();

    propLight_.resize(kGx * kGy * kGz);
    for (int i = 0; i < kGx * kGy * kGz; ++i) propLight_[i] = baker.at(V{-7.3f + (i % kGx), .15f + .72f * (i / (kGx * kGz)), -7.3f + (i / kGx) % kGz}, {0, 1, 0});

    for (const V& p : {V{7.24f, 1.12f, 4.28f}, deskPoint(0, {-.50f, .06f, .15f}), V{.52f, .84f, 5.92f}, V{1.7f, .90f, 5.8f}, V{kGong.x + .15f, .76f, kGong.y}, V{-5.36f, .80f, -6.40f}, V{kKiosk.center.x + .2f, 1.15f, kKiosk.center.z + .12f}, deskPoint(6, {-.63f, .22f, .16f})})
        anchors_.push_back({p, baker.at(p, {0, 1, 0})});

    // Things that move are modelled at the origin and coloured by the light where they are.
    hamburger(burger_);
    hamburger(farBurger_);
    rat(rat_);
    gongDisc(disc_);
    alwaysBlueBall(ball_, {.05f, .22f, .95f});
    usbDrive(drive_);
    mug(cup_, {.88f, .86f, .79f}, false);
    const auto piece = [](Mesh& m, bool white, int kind) {
        const Paint tone = Paint(white ? V{.92f, .86f, .70f} : V{.15f, .13f, .12f}).shine();
        const float h = std::array{.030f, .034f, .040f}[kind];
        m.lathe({0, 0, 0}, {{.0125f, 0}, {.0115f, .005f}, {.0060f, .010f}, {.0050f, h * .62f}, {kind == 1 ? .0088f : .0068f, h * .74f}, {kind == 1 ? .0088f : .0056f, h * .94f}, {0, h}}, tone, 9);
        if (kind == 2) m.box({0, h * .92f, white ? -.006f : .006f}, {.007f, .013f, .020f}, tone, All);
    };
    piece(knight_, true, 2);
    piece(bishop_, false, 2);
    piece(rook_, false, 1);
    piece(pawn_, true, 0);
    for (int i = 0; i < 4; ++i) {
        const auto turn = blades_.at({0, 0, 0}, 0, 0, i * 90.f);
        blades_.surface(2, 3, [](float u, float v) { return V{(u - .5f) * (.028f + .030f * v), .018f + .070f * v, (u - .5f) * .022f}; }, Paint(V{.45f, .60f, .58f}));
    }
}

// ---- light ----------------------------------------------------------------------------------------

void Renderer::compile(Part& part) const {
    part.pressed = epoch_;
    const Mesh& m = *part.mesh;
    glNewList(part.list, GL_COMPILE);
    for (Sheet sheet : {Sheet::Materials, Sheet::Screens}) {
        const auto& t = m.triangles(sheet);
        if (t.empty()) continue;
        glBindTexture(GL_TEXTURE_2D, sheet == Sheet::Materials ? materials_ : screens_);
        glBegin(GL_TRIANGLES);
        std::uint32_t last = ~0u;
        for (const std::uint32_t i : t) {
            const Vertex& v = m.vertices()[i];
            if (i != last) {
                const V c = v.color * (sweep_.light(part.light[i]) + V{v.glow * (sweep_.lamps * .8f + .2f)});
                glColor3f(c.x, c.y, c.z);
                last = i;
            }
            corner(v.position, v.uv);
        }
        glEnd();
    }
    glEndList();
}

void Renderer::compilePlanes() {
    for (int pass = 0; pass < 4; ++pass) {
        planeLists_[pass] = glGenLists(1);
        glNewList(planeLists_[pass], GL_COMPILE);
        const bool light = pass % 2 == 1, ground = pass < 2;
        for (int layer = ground ? 0 : 1; layer <= (ground ? 0 : 2); ++layer)
            for (Sheet sheet : {Sheet::Materials, Sheet::Screens}) {
                glBindTexture(GL_TEXTURE_2D, light ? lightMap_ : sheet == Sheet::Materials ? materials_ : screens_);
                for (const PlanePatch& p : scene_.patches) {
                    if (p.layer != layer || p.sheet != sheet) continue;
                    const Plane& plane = scene_.planes[p.plane];
                    const V lift = glm::normalize(glm::cross(plane.u, plane.v)) * p.lift;
                    glBegin(GL_POLYGON);
                    if (light) glColor3f(1, 1, 1);
                    else glColor3f(p.tint.x, p.tint.y, p.tint.z);
                    for (size_t i = 0; i < p.at.size(); ++i) {
                        const glm::vec2 k = p.at[i];
                        const glm::vec2 uv = light ? glm::vec2{(plane.x + k.x * plane.width) / Scene::kMapWidth, (plane.y + k.y * plane.height) / Scene::kMapHeight} : p.uv[i];
                        corner(plane.origin + plane.u * k.x + plane.v * k.y + lift, uv);
                    }
                    glEnd();
                }
            }
        glEndList();
    }
}

void Renderer::uploadRows(int from, int to) {
    static const std::vector<unsigned char> curve = [] {
        std::vector<unsigned char> table(2048);
        for (size_t i = 0; i < table.size(); ++i) table[i] = static_cast<unsigned char>(255 * Mood::expose(V{i / 512.f}).x + .5f);
        return table;
    }();
    const size_t begin = static_cast<size_t>(from) * Scene::kMapWidth, end = static_cast<size_t>(to) * Scene::kMapWidth;
    for (size_t i = begin; i < end; ++i) {
        const Light& l = map_[i];
        for (int c = 0; c < 3; ++c) {
            float sum = 0;
            for (int k = 0; k < kChannels; ++k) sum += l[k] * sweep_.color[k][c];
            pixels_[i * 4 + c] = curve[static_cast<size_t>(std::clamp(sum * 512.f, 0.f, 2047.f))];
        }
    }
    glBindTexture(GL_TEXTURE_2D, lightMap_);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, from, Scene::kMapWidth, to - from, GL_RGBA, GL_UNSIGNED_BYTE, &pixels_[begin * 4]);
}

void Renderer::relight(const Mood& target, size_t budget) {
    if (!sweeping_) {
        if (lit_ && difference(target, applied_) < .018f) return;
        sweep_ = target;
        sweeping_ = true;
        ++epoch_;
        cursor_ = 0;
    }
    constexpr int kBands = 16;
    const size_t count = items_.size() + kBands;
    if (!lit_) budget = ~size_t{0};
    for (size_t spent = 0; cursor_ < count && spent < budget; ++cursor_) {
        // Light-map bands are spread between the chunks so the wave front stays even.
        if (cursor_ < kBands) {
            const int band = static_cast<int>(cursor_), rows = Scene::kMapHeight / kBands;
            uploadRows(band * rows, (band + 1) * rows);
            spent += 1500;
            continue;
        }
        // Only the detail level on show is pressed now; the others follow if they are ever needed.
        Item& item = items_[cursor_ - kBands];
        item.due = epoch_;
        compile(item.parts[item.level]);
        spent += item.corners(item.level);
    }
    if (cursor_ < count) return;
    sweeping_ = false;
    lit_ = true;
    applied_ = sweep_;
}

Light Renderer::lightAt(V p) const {
    for (const Anchor& a : anchors_)
        if (glm::length(a.at - p) < .42f) return a.light;
    const glm::ivec3 c = glm::clamp(glm::ivec3(glm::round(V{p.x + 7.3f, (p.y - .15f) / .72f, p.z + 7.3f})), glm::ivec3(0), glm::ivec3(kGx - 1, kGy - 1, kGz - 1));
    return propLight_[(c.y * kGz + c.z) * kGx + c.x];
}

// ---- visibility -------------------------------------------------------------------------------------

// Box against the side planes of the widest view the city's settings allow (100 degrees, 16:9).
bool Renderer::visible(const View& view, V low, V high) const {
    static const float across = std::tan(glm::radians(65.f)), along = std::tan(glm::radians(50.f));
    const V middle = (low + high) * .5f - view.eye, half = (high - low) * .5f + V{.05f};
    const auto outside = [&](V n) { return glm::dot(middle, n) + glm::dot(half, glm::abs(n)) < 0; };
    return !(outside(view.forward) || outside(view.forward * across + view.right) || outside(view.forward * across - view.right) ||
             outside(view.forward * along + view.up) || outside(view.forward * along - view.up));
}

// From the flight below, the floor slab hides everything that does not line up with the stair opening.
bool Renderer::throughOpening(V eye, V low, V high) const {
    if (eye.y > -.05f) return true;
    glm::vec2 from{1e9f}, to{-1e9f};
    for (float y : {std::max(low.y, .01f), std::max(high.y, .02f)}) {
        const float t = -eye.y / (y - eye.y);  // where the sight line crosses the floor
        for (float x : {low.x, high.x})
            for (float z : {low.z, high.z}) {
                const glm::vec2 p = glm::mix(glm::vec2{eye.x, eye.z}, glm::vec2{x, z}, t);
                from = glm::min(from, p), to = glm::max(to, p);
            }
    }
    return to.x > kHoleLeft && from.x < kHoleRight && to.y > kHoleBack && from.y < kHoleFront;
}

// Everything in view is drawn at least in its lean form; the nearest chunks are upgraded to full
// detail until the geometry budget is spent, so no viewpoint can exceed the plot's share.
void Renderer::drawChunks(const View& view, size_t budget) {
    seen_.clear();
    size_t corners = 0;
    for (Item& item : items_) {
        const Chunk& c = *item.chunk;
        const float d = glm::length(glm::max(glm::max(c.low - view.eye, view.eye - c.high), V{0.f}));
        const bool skip = (c.range > 0 && d > (view.where == View::Inside ? c.range : 2.5f)) || (view.where == View::Far && (!c.outside || ((view.distance > 15 || view.eye.y < kSill) && c.high.y < 1.45f) || (view.distance > 40 && item.corners(2) > 1300)));
        if (skip || !visible(view, c.low, c.high) || (view.where == View::Stairwell && !throughOpening(view.eye, c.low, c.high))) {
            item.level = 2;
            continue;
        }
        // Room-sized chunks surround the visitor; they queue behind the furniture for detail.
        const float spread = std::max(c.high.x - c.low.x, c.high.z - c.low.z);
        seen_.push_back({&item, spread > 6 ? d + 2.6f : d});
        if (view.where != View::Far || c.high.y >= 1.45f) corners += item.corners(2);
    }
    std::sort(seen_.begin(), seen_.end(), [](const Seen& a, const Seen& b) { return a.distance < b.distance; });
    if (view.where == View::Far) {
        // Hovering at a window shows the low furniture too, nearest first, while the whole plot is still being drawn.
        const auto hidden = std::remove_if(seen_.begin(), seen_.end(), [&](const Seen& s) {
            if (s.item->chunk->high.y >= 1.45f) return false;
            const size_t cost = s.item->corners(2);
            if (corners + cost > kPlazaBudget) return s.item->level = 2, true;
            corners += cost;
            return false;
        });
        seen_.erase(hidden, seen_.end());
    }
    const float reach = view.where == View::Far ? .3f : 1.f;
    const auto upgrade = [&](Item& item, int level) {
        const size_t before = item.corners(item.level), after = item.corners(level);
        if (corners + after - before > budget) return;
        corners += after - before;
        item.level = level;
    };
    for (const Seen& s : seen_) {
        const int last = std::exchange(s.item->level, 2);
        if (s.distance < kLeanDistance * reach + (last < 2 ? .4f : 0.f)) upgrade(*s.item, 1);
        if (s.item->level == 1 && s.distance < kDetailDistance * reach + (last < 1 ? .4f : 0.f)) upgrade(*s.item, 0);
    }
    for (const Seen& s : seen_) {
        Part& part = s.item->parts[s.item->level];
        if (part.pressed < s.item->due) compile(part);
        glCallList(part.list);
    }
}

// ---- passes ------------------------------------------------------------------------------------------

void Renderer::drawPlanes(int base) const {
    glDisable(GL_BLEND);
    glCallList(planeLists_[base]);
    const Pushed state(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_DST_COLOR, GL_ZERO);
    glDepthMask(GL_FALSE);
    glCallList(planeLists_[base + 1]);
}

// The polished slab: every bright thing is drawn again upside down behind the floor and added to it.
void Renderer::drawReflections(const View& view, const Story& story, const Mood& mood, float daylight) const {
    const Pushed state(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);
    glDepthMask(GL_FALSE);
    glDepthFunc(GL_GREATER);
    glBindTexture(GL_TEXTURE_2D, materials_);
    const auto gloss = [&](V p) {
        const float d = glm::length(p - view.eye), c = std::clamp((view.eye.y + std::abs(p.y)) / d, 0.f, 1.f);
        return .05f + .62f * std::pow(1 - c, 2.6f);
    };
    // The glow sprite carries its falloff in alpha, so it is weighted by it.
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    const auto smear = [&](V origin, V u, V v, V color, float spread) {
        origin.y = -origin.y, u.y = -u.y, v.y = -v.y;
        const V middle = origin + u * .5f + v * .5f;
        const float k = gloss(middle);
        const V a = middle - (u + v) * .5f * spread;
        glColor4f(color.x, color.y, color.z, k);
        picture(mat::glow, a, u * spread, v * spread);
    };
    glBegin(GL_QUADS);
    const V outside = glm::mix(V{.05f, .07f, .13f}, V{.95f, 1.0f, 1.05f}, daylight);
    visitWindows([&](const Window& w) {
        const V a = facePoint(w.side, w.center - w.half, kSill, kInner), b = facePoint(w.side, w.center + w.half, kSill, kInner);
        for (int i = 0; i < 2; ++i) smear(glm::mix(a, b, i * .5f), (b - a) * .5f, {0, kLintel - kSill, 0}, outside, 1.55f);
    });
    for (const Chunk& c : scene_.chunks) {
        for (const Emitter& e : c.mesh.emitters) {
            if (e.channel == Glow) continue;  // screens are handled below with their own colours
            const V tone = glm::min(mood.color[e.channel], V{1.2f});
            if (glm::length(e.u) <= 0) {
                const V side = glm::normalize(glm::cross(view.eye - e.position, V{0, 1, 0}) + V{1e-4f, 0, 0});
                const float size = .20f + .12f * std::min(1.f, e.power);
                smear(e.position - side * size + V{0, -.55f, 0}, side * (2 * size), {0, 1.1f, 0}, tone * std::min(1.f, .55f + e.power * .4f), 1.f);
            } else if (e.power > 2) {
                const V across = glm::length(e.u) > glm::length(e.v) ? e.u : e.v;
                smear(e.position - V{0, .22f, 0}, across, {0, .44f, 0}, tone * .5f, 1.15f);
            }
        }
        for (const Display& d : c.mesh.displays)
            if (glm::length(d.u) > .4f) smear(d.corner, d.u, d.v, screenColor(d, story) * 2.2f, 1.5f);
    }
    glEnd();
}

// Real sunlight: each pane is projected along the sun onto the floor, the walls and the table tops,
// so the patches crawl across the room with the city clock and carry the shadow of the mullions.
void Renderer::drawSunlight(V sun, float daylight) const {
    const float strength = daylight * glm::smoothstep(.02f, .22f, sun.y);
    if (strength < .02f) return;
    const V warm = glm::mix(V{1.f, .52f, .24f}, V{1.f, .90f, .72f}, glm::smoothstep(.05f, .55f, sun.y)) * strength;
    const Pushed state(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_ENABLE_BIT);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_DST_COLOR, GL_ONE);
    glDepthMask(GL_FALSE);
    glColor3fv(&warm.x);

    visitWindows([&](const Window& w) {
        const V outward = facePoint(w.side, 0, 0, 1);
        if (glm::dot(outward, sun) < .04f) return;
        const int bays = w.half > 1.6f ? 4 : w.half > 1.f ? 3 : 2;
        const float transom = kSill + (kLintel - kSill) * .74f;
        for (int bay = 0; bay < bays; ++bay)
            for (int row = 0; row < 2; ++row) {
                const float pane = 2 * w.half / bays, left = w.center - w.half + bay * pane + .030f, right = left + pane - .060f;
                const float low = row ? transom + .02f : kSill + .05f, high = row ? kLintel - .045f : transom - .02f;
                const std::array<V, 4> glass{facePoint(w.side, left, low, kInner + .15f), facePoint(w.side, right, low, kInner + .15f), facePoint(w.side, right, high, kInner + .15f), facePoint(w.side, left, high, kInner + .15f)};
                for (size_t id = 0; id < scene_.planes.size(); ++id) {
                    const Plane& plane = scene_.planes[id];
                    const V n = glm::normalize(glm::cross(plane.u, plane.v));
                    const float slope = glm::dot(n, sun);
                    if (slope < .03f) continue;
                    const float wide = glm::length(plane.u), deep = glm::length(plane.v);
                    std::vector<glm::vec2> shape;
                    for (const V& g : glass) {
                        const float t = glm::dot(g - plane.origin, n) / slope;
                        if (t <= 0) break;
                        const V p = g - sun * t - plane.origin;
                        shape.push_back({glm::dot(p, plane.u) / wide, glm::dot(p, plane.v) / deep});
                    }
                    if (shape.size() < 4) continue;
                    shape = clip(clip(clip(clip(shape, 0, .01f, 1), 0, wide - .01f, -1), 1, .01f, 1), 1, deep - .01f, -1);
                    if (shape.size() < 3) continue;
                    const bool ground = static_cast<int>(id) == scene_.floor;
                    const V lift = n * (ground ? .014f : .003f);
                    const auto emit = [&](const std::vector<glm::vec2>& s) {
                        if (s.size() < 3) return;
                        glBegin(GL_POLYGON);
                        for (const glm::vec2& q : s) {
                            const V p = plane.origin + plane.u * (q.x / wide) + plane.v * (q.y / deep) + lift;
                            glVertex3fv(&p.x);
                        }
                        glEnd();
                    };
                    if (!ground) {
                        emit(shape);
                        continue;
                    }
                    // The floor has a stairwell in it.
                    const float a = kHoleLeft + kInner, b = kHoleRight + kInner, c = kInner - kHoleFront, d = kInner - kHoleBack;
                    emit(clip(shape, 0, a, -1));
                    emit(clip(shape, 0, b, 1));
                    const auto between = clip(clip(shape, 0, a, 1), 0, b, -1);
                    emit(clip(between, 1, c, -1));
                    emit(clip(between, 1, d, 1));
                }
            }
    });
}

void Renderer::drawScreens(const View& view, const Story& story, const ScreenClock& clock) const {
    const Pushed state(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_ENABLE_BIT);
    glDisable(GL_ALPHA_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBindTexture(GL_TEXTURE_2D, screens_);
    for (const Item& item : items_) {
        const Chunk& c = *item.chunk;
        if (c.mesh.displays.empty()) continue;
        const float d = glm::length(glm::max(glm::max(c.low - view.eye, view.eye - c.high), V{0.f}));
        if (c.range > 0 && d > c.range) continue;
        for (const Display& s : c.mesh.displays) {
            if (s.show == Show::Off) continue;
            const V middle = s.corner + (s.u + s.v) * .5f, n = glm::cross(s.u, s.v), to = view.eye - middle;
            if (glm::dot(n, to) <= 0) continue;
            if (view.where != View::Far && !visible(view, middle - V{.6f}, middle + V{.6f})) continue;
            // Lettering smaller than a pixel is not worth its vertices.
            const bool readable = glm::length(to) < 7.5f * std::max(1.f, glm::length(s.u) / .6f) && view.where != View::Far;
            if (readable) {
                drawScreen(s, story, clock);
                continue;
            }
            drawThumbnail(s, story);
        }
    }
}

void Renderer::drawLeds(const View& view, const Story& story, float time) const {
    if (view.where == View::Far) return;
    glBindTexture(GL_TEXTURE_2D, materials_);
    const float hurry = story.running() ? 3.2f : 1.f;
    glBegin(GL_QUADS);
    for (const Item& item : items_) {
        const Chunk& c = *item.chunk;
        if (c.mesh.leds.empty() || (c.range > 0 && glm::length(glm::max(glm::max(c.low - view.eye, view.eye - c.high), V{0.f})) > c.range)) continue;
        if (!visible(view, c.low, c.high)) continue;
        for (const Led& l : c.mesh.leds) {
            float on = 1;
            if (l.rate > 0) {
                const float wave = fraction(time * l.rate * hurry * .5f + l.phase);
                on = l.rate < .8f ? .45f + .55f * std::sin(wave * 2 * kPi) * .5f + .27f : (wave < .6f ? 1.f : .12f);
            }
            V tone = l.color * on;
            if (story.rogue()) tone = V{1.f, .12f, .06f} * on;
            if (story.act == Act::Killed && story.clock < 3) tone *= .05f;
            glColor3f(tone.x, tone.y, tone.z);
            const V out = glm::normalize(glm::cross(l.u, l.v)) * .0006f;
            picture(mat::white, l.position - l.u - l.v + out, l.u * 2.f, l.v * 2.f);
        }
    }
    glEnd();
}

void Renderer::prop(const Mesh& p, const Mood& mood, V at, float yaw, float pitch, float roll, float scale) const {
    if (glm::length(at - eye_) > 7.5f || glm::dot(at - eye_, forward_) < -.3f) return;
    glPushMatrix();
    glTranslatef(at.x, at.y, at.z);
    if (yaw != 0) glRotatef(yaw, 0, 1, 0);
    if (pitch != 0) glRotatef(pitch, 1, 0, 0);
    if (roll != 0) glRotatef(roll, 0, 0, 1);
    if (scale != 1) glScalef(scale, scale, scale);
    const V light = glm::clamp(mood.light(lightAt(at)) * 1.35f, V{.16f}, V{1.f});
    glBegin(GL_TRIANGLES);
    for (const std::uint32_t i : p.triangles(Sheet::Materials)) {
        const Vertex& v = p.vertices()[i];
        const V c = v.color * light * (.66f + .34f * v.normal.y + .10f * std::abs(v.normal.x));
        glColor3f(c.x, c.y, c.z);
        corner(v.position, v.uv);
    }
    glEnd();
    glPopMatrix();
}

void Renderer::drawProps(const Story& story, const Mood& mood, float time) const {
    glBindTexture(GL_TEXTURE_2D, materials_);

    // Fan on the cool-headed desk.
    prop(blades_, mood, deskPoint(6, {-.63f, .22f, .06f}), seat(6).yaw + 38, 0, std::fmod(time * (story.act == Act::Killed ? 90.f : 760.f), 360.f));

    // The gong, still swinging long after the point was made.
    {
        float swing = 1.2f * std::sin(time * .9f);
        if (story.gong >= 0) swing += 30 * std::exp(-story.gong * .75f) * std::sin(story.gong * 5.2f);
        prop(disc_, mood, {kGong.x, 1.15f, kGong.y}, 90, swing);
    }

    // The blue ball crosses the net, comes back, and is exactly as blue as before.
    {
        V at{.52f, kPingPong.size.y + .066f, 5.92f};
        if (story.ball >= 0) {
            const float t = story.ball;
            const auto hop = [](float k, float h) { return 4 * h * k * (1 - k); };
            if (t < .7f) at += V{t / .7f * .62f, hop(t / .7f, .42f), -.12f * t};
            else if (t < 1.4f) at += V{.62f + (t - .7f) / .7f * .72f, hop((t - .7f) / .7f, .36f), -.12f * t};
            else if (t < 2.0f) at += V{1.34f - (t - 1.4f) / .6f * .20f, hop((t - 1.4f) / .6f, .16f), -.17f};
            else {
                const float k = glm::smoothstep(0.f, 1.f, (t - 2.f) / 2.2f);
                at += glm::mix(V{1.14f, 0, -.17f}, V{0.f}, k) + V{0, std::abs(std::sin(k * kPi * 2)) * .28f, 0};
            }
        }
        prop(ball_, mood, at, story.ball * 200, story.ball > 0 ? story.ball * 340 : 0);
    }

    // The game on Gilfoyle's board. Black answers at once.
    {
        const std::array<const Mesh*, 4> kinds{&knight_, &bishop_, &pawn_, &rook_};
        std::array<glm::vec2, 4> squares{kChessGame[0].from, kChessGame[1].from, kChessGame[2].from, kChessGame[3].from};
        std::array<bool, 4> taken{};
        std::array<float, 4> lift{};
        for (int i = 0; i < story.chessMoves; ++i) {
            const ChessMove& m = kChessGame[i];
            const bool current = story.chess >= 0 && i >= story.chessMoves - 2;
            const float begins = i == story.chessMoves - 2 ? 0.f : 1.7f;
            const float k = current ? glm::smoothstep(begins, begins + 1.f, story.chess) : 1.f;
            squares[m.piece] = glm::mix(m.from, m.to, k);
            lift[m.piece] = current ? .045f * std::sin(k * kPi) : 0.f;
            for (int other = 0; other < 4; ++other)
                if (other != m.piece && k > .9f && squares[other] == m.to) taken[other] = true;
        }
        for (int i = 0; i < 4; ++i) {
            const V local{(squares[i].x - 3.5f) * .038f, .0246f + lift[i], (3.5f - squares[i].y) * .038f};
            V at = deskPoint(0, V{-.50f, 0, .15f} + local);
            if (taken[i]) at = deskPoint(0, {-.70f, 0, .10f + i * .03f});
            prop(*kinds[i], mood, at);
        }
    }

    // Espresso: a cup under the left spout, the pour, and the wait.
    {
        const V under{7.44f - .02f - .13f, kKitchenRun.size.y + .114f, 3.42f + 1.02f - .16f};
        if (story.coffee >= 0) {
            const float in = glm::smoothstep(0.f, .8f, story.coffee), out = story.coffee > 30 ? glm::smoothstep(30.f, 32.f, story.coffee) : 0.f;
            const V at = under - V{(1 - in) * .30f + out * .30f, 0, 0};
            prop(cup_, mood, at, 40, 0, 0, .82f);
            const float fill = glm::clamp((story.coffee - 1.6f) / 6.5f, 0.f, 1.f);
            const float level = at.y + .82f * glm::mix(.013f, .078f, fill);
            if (fill > 0) {
                const V crema = glm::mix(V{.14f, .07f, .03f}, V{.60f, .38f, .18f}, fill) * mood.light(lightAt(at));
                glBegin(GL_TRIANGLE_FAN);
                glColor3f(crema.x, crema.y, crema.z);
                const glm::vec2 uv = mat::white.origin + mat::white.span * .5f;
                corner({at.x, level, at.z}, uv);
                for (int i = 0; i <= 14; ++i) corner({at.x + .0275f * std::cos(i * kPi / 7), level, at.z + .0275f * std::sin(i * kPi / 7)}, uv);
                glEnd();
            }
            if (story.coffee > 1.4f && story.coffee < 8.4f) {
                glBegin(GL_QUADS);
                for (float z : {-.012f, .012f}) {
                    glColor3f(.22f, .11f, .05f);
                    const float wobble = .0012f * std::sin(time * 23 + z * 90);
                    picture(mat::white, {at.x, level, at.z + z - .0022f + wobble}, {0, 0, .0044f}, {0, kKitchenRun.size.y + .262f - level, 0});
                }
                glEnd();
            }
        }
    }

    // The orange drive waits between the papers until it is needed.
    if (!story.carriesDrive) prop(drive_, mood, {-5.36f, kDeskY + .016f, -6.40f}, 62);
    else if (story.act == Act::Restored) prop(drive_, mood, {kKiosk.center.x + .235f, 1.08f, kKiosk.center.z + .06f}, 90);

    // Team lunch, as ordered by Son of Anton.
    if (story.act == Act::Burgers || (story.act == Act::Idle && story.ending == Act::Burgers)) {
        const float t = story.act == Act::Burgers ? story.clock : 1e3f;
        for (int i = 0; i < 30; ++i) {
            const float due = .9f + i * .17f, x = 2.62f + .62f * std::sin(i * 2.4f) * (.4f + .6f * fraction(i * .37f)), z = 4.0f - i * .294f;
            if (t < due) continue;
            const float fall = t - due, drop = 2.5f - 4.9f * fall * fall;
            const float rest = fall < .72f ? std::max(0.f, drop) : .16f * std::abs(std::sin((fall - .72f) * 9)) * std::exp(-(fall - .72f) * 3.4f);
            const V at{x, .010f + rest, z};
            prop(glm::length(at - eye_) < 1.5f ? burger_ : farBurger_, mood, at, i * 71.f, 0, fall < .72f ? fall * 260 : 0);
        }
    }
    if (story.act == Act::Restored || (story.act == Act::Idle && story.ending == Act::Restored)) {
        // PiperNet attracts its first users: they file down the aisle and gather at the kiosk.
        const float t = story.act == Act::Restored ? story.clock : 1e3f, k = glm::clamp((t - 3) / 11, 0.f, 1.f);
        for (int i = 0; i < 9; ++i) {
            const float s = glm::clamp(k * 1.4f - i * .05f, 0.f, 1.f);
            const V at{2.66f + .16f * std::sin(s * 14), .010f + (s < 1 && s > 0 ? .02f * std::abs(std::sin(t * 9 + i)) : 0), -6.6f + 9.0f * s - i * .24f * (s >= 1 ? 1.f : 0.f)};
            if (t > 3) prop(rat_, mood, at, 12 * std::cos(s * 14), 0, s < 1 ? 7 * std::sin(t * 9 + i) : 0, i ? 1.1f + .1f * (i % 3) : 1.6f);
        }
    }
}

// Steam, lamp halos, confetti: everything made of air and light.
void Renderer::drawAir(const View& view, const Story& story, const Mood& mood, float time) const {
    if (view.where == View::Far) return;
    const Pushed state(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_ENABLE_BIT);
    glDisable(GL_ALPHA_TEST);
    glEnable(GL_BLEND);
    glDepthMask(GL_FALSE);
    glBindTexture(GL_TEXTURE_2D, materials_);
    const V side = glm::normalize(glm::cross(view.forward, V{0, 1, 0}) + V{1e-4f, 0, 0}), up = glm::normalize(glm::cross(side, view.forward));
    const auto sprite = [&](V at, float w, float h, V tone, float alpha) {
        glColor4f(tone.x, tone.y, tone.z, alpha);
        picture(mat::glow, at - side * w - up * h, side * (2 * w), up * (2 * h));
    };
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glBegin(GL_QUADS);
    for (const Chunk& c : scene_.chunks)
        for (const Emitter& e : c.mesh.emitters) {
            if (glm::length(e.u) > 0 || e.power < .3f || (e.channel == Task && !story.lampOn)) continue;
            const float d = glm::length(e.position - view.eye);
            sprite(e.position + V{0, .03f, 0}, .34f, .30f, glm::min(mood.color[e.channel], V{1.3f}), .15f * glm::smoothstep(.5f, 2.5f, d));
        }
    if (story.gong >= 0) {  // the note, more or less
        for (int i = 0; i < 3; ++i) {
            const float r = story.gong * 1.6f - i * .35f;
            if (r > 0 && r < 2.6f) sprite({kGong.x + .06f, .76f, kGong.y}, r, r, {1.f, .72f, .30f}, .16f * (1 - r / 2.6f));
        }
    }
    glEnd();

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBegin(GL_QUADS);
    std::array<V, 7> hot{deskPoint(0, {.245f, .09f, -.02f}), deskPoint(1, {.44f, .09f, .31f}), deskPoint(3, {-.55f, .09f, .20f}), deskPoint(7, {-.50f, .09f, .26f}),
                         V{-6.25f, .83f, -6.65f}, V{5.0f, 1.15f, 5.48f}, V{0.f}};
    if (story.coffee > 3 && story.coffee < 30) hot[6] = {7.29f, kKitchenRun.size.y + .20f, 4.28f};
    const V vapour = glm::clamp(mood.light(lightAt({0, 1, 0})) * 1.4f, V{.2f}, V{1.f});
    int k = 0;
    for (const V& cup : hot) {
        ++k;
        if (cup.y == 0 || glm::length(cup - view.eye) > 4.2f) continue;
        for (int i = 0; i < 4; ++i) {
            const float f = fraction(time * (.21f + .02f * k) + i * .25f + k * .31f);
            const V at = cup + V{.016f * std::sin(time * 1.3f + i * 2 + k) * (1 + f), .015f + f * .17f, .014f * std::cos(time * .9f + i * 3 + k) * (1 + f)};
            sprite(at, .012f + .026f * f, .022f + .035f * f, vapour, .17f * std::sin(f * kPi));
        }
    }
    if (story.act == Act::Restored && story.clock < 13) {
        for (int i = 0; i < 260; ++i) {
            const float t = story.clock - 1 - fraction(i * .618f) * 4;
            if (t < 0) continue;
            const float fall = 2.9f - t * (.42f + .22f * fraction(i * .37f));
            if (fall < .02f) continue;
            const V at{2.5f + 1.5f * std::sin(i * 12.9f) + .10f * std::sin(t * 3 + i), fall, -1.2f + 5.4f * std::sin(i * 4.7f) + .10f * std::cos(t * 2.6f + i)};
            const V tone = std::array{V{.36f, .95f, .68f}, V{1.f, .80f, .30f}, V{.95f, .95f, .88f}, V{.95f, .45f, .22f}}[i % 4];
            const float turn = std::cos(t * 7 + i);
            glColor4f(tone.x, tone.y, tone.z, .95f);
            picture(mat::white, at, side * (.020f * turn), up * .013f);
        }
    }
    glEnd();
}

void Renderer::drawGlass(const View& view, const Mood& mood) const {
    struct Sheet3 { V a, b; float low, high; };
    std::vector<Sheet3> sheets;
    for (const Pane& p : kPanes)
        for (int i = 0; i < p.bays; ++i) sheets.push_back({glm::mix(p.start, p.end, (i + .0f) / p.bays), glm::mix(p.start, p.end, (i + 1.f) / p.bays), .06f, kGlassTop - .05f});
    for (const Leaf& l : kDoors) {
        const float a = glm::radians(l.yaw);
        sheets.push_back({l.hinge, l.hinge + V{std::cos(a), 0, -std::sin(a)} * l.width, .11f, 2.14f});
    }
    const Block& box = kDisplayCase;
    const V lo = box.center - box.size * .5f, hi = box.center + box.size * .5f;
    sheets.push_back({{hi.x, 0, lo.z}, {hi.x, 0, hi.z}, .50f, hi.y});
    std::sort(sheets.begin(), sheets.end(), [&](const Sheet3& x, const Sheet3& y) {
        return glm::length((x.a + x.b) * .5f - view.eye) > glm::length((y.a + y.b) * .5f - view.eye);
    });
    const Pushed state(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_ENABLE_BIT);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_ALPHA_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    const V room = mood.light(lightAt({2.8f, 1.6f, 0}));
    const V tint = glm::mix(V{.30f, .46f, .42f}, room, .55f), edge = glm::min(room * V{.55f, 1.25f, 1.0f} + V{.02f, .06f, .05f}, V{1.f});
    glBegin(GL_QUADS);
    for (const Sheet3& s : sheets) {
        const V run = s.b - s.a;
        const V n = glm::normalize(glm::cross(run, V{0, 1, 0}));
        const V to = view.eye - (s.a + s.b) * .5f - V{0, 1.3f, 0};
        const float facing = std::abs(glm::dot(glm::normalize(to), n));
        const float sheen = .045f + .26f * std::pow(1 - facing, 3.f);
        const auto band = [&](float x0, float x1, float y0, float y1, V tone, float a0, float a1) {
            const V p = s.a + run * x0, q = s.a + run * x1;
            glColor4f(tone.x, tone.y, tone.z, a0);
            glVertex3f(p.x, y0, p.z);
            glVertex3f(q.x, y0, q.z);
            glColor4f(tone.x, tone.y, tone.z, a1);
            glVertex3f(q.x, y1, q.z);
            glVertex3f(p.x, y1, p.z);
        };
        band(0, 1, s.low, s.high, tint, sheen * .55f, sheen * 1.35f);
        const float inset = .03f / glm::length(run);
        for (float x : {inset, 1 - inset - .010f}) band(x, x + .010f / glm::length(run) * 1.2f, s.low, s.high, edge, .34f, .42f);
        if (s.high < 1.3f) continue;
        // Frosted manifestation: a wide band and two hairlines at standing height.
        band(inset, 1 - inset, .98f, 1.20f, room, .26f, .26f);
        for (float y : {.94f, 1.225f}) band(inset, 1 - inset, y, y + .012f, room, .40f, .40f);
        // A diagonal streak of ceiling light.
        const V p = s.a + run * .12f, q = s.a + run * .30f, r = s.a + run * .62f, u = s.a + run * .44f;
        glColor4f(1, 1, 1, 0);
        glVertex3f(p.x, s.low + .3f, p.z);
        glVertex3f(q.x, s.low + .3f, q.z);
        glColor4f(room.x, room.y, room.z, .055f);
        glVertex3f(r.x, s.high, r.z);
        glVertex3f(u.x, s.high, u.z);
    }
    glEnd();
}

// A floating key cap, the only interface the office has.
void Renderer::drawPrompt(const View& view, const Story& story, float time) const {
    const Pushed state(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_ENABLE_BIT);
    glDisable(GL_ALPHA_TEST);
    glEnable(GL_BLEND);
    glDepthMask(GL_FALSE);
    const V side = glm::normalize(glm::cross(view.forward, V{0, 1, 0}) + V{1e-4f, 0, 0}), up = glm::normalize(glm::cross(side, view.forward));
    const auto halo = [&](V at, float size, V tone, float alpha) {
        glBindTexture(GL_TEXTURE_2D, materials_);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glBegin(GL_QUADS);
        glColor4f(tone.x, tone.y, tone.z, alpha);
        picture(mat::glow, at - (side + up) * size, side * (2 * size), up * (2 * size));
        glEnd();
    };
    // While the assistant runs wild, the two ways out pulse in the distance.
    if (story.rogue()) {
        const float beat = .30f + .22f * std::sin(time * 3.4f);
        halo(spotPlaces()[static_cast<size_t>(Spot::Anton)].prompt, .22f, {1.f, .45f, .12f}, beat);
        halo(spotPlaces()[static_cast<size_t>(story.carriesDrive ? Spot::Kiosk : Spot::Drive)].prompt - V{0, .12f, 0}, .20f, {1.f, .50f, .08f}, beat);
    }
    if (!story.offer()) return;
    const V at = story.offer()->prompt + V{0, .012f * std::sin(time * 2.2f), 0};
    halo(at, .15f, {.35f, 1.f, .70f}, .34f);
    glBindTexture(GL_TEXTURE_2D, screens_);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBegin(GL_QUADS);
    glColor4f(1, 1, 1, .96f);
    picture(art::keycap, at - side * .040f - up * .050f, side * .080f, up * .100f);
    glEnd();
}

void Renderer::draw(const View& view, const Story& story, const Mood& mood, V sun, float daylight, const ScreenClock& clock) {
    eye_ = view.eye, forward_ = view.forward;
    relight(mood, view.where == View::Far ? 6000 : story.running() ? 24000 : 12000);

    const Pushed state(GL_ALL_ATTRIB_BITS);
    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glShadeModel(GL_SMOOTH);
    glColor3f(1, 1, 1);
    if (view.where != View::Far) glDisable(GL_FOG);

    drawPlanes(0);
    if (view.where == View::Inside) drawReflections(view, story, mood, daylight);
    drawPlanes(2);
    drawSunlight(sun, daylight);

    glEnable(GL_ALPHA_TEST);
    glAlphaFunc(GL_GREATER, .45f);
    // Whatever the story puts on the floor comes out of the furniture's share.
    const size_t props = story.act == Act::Burgers || story.ending == Act::Burgers ? 24000 : story.running() || story.ending == Act::Restored ? 5500 : 0;
    // From the lobby the aircraft and the plaza are in view as well, so the office gets its full stair share only on the way up.
    const float climb = std::clamp((view.eye.y + 1.6f) / 1.2f, 0.f, 1.f);
    const size_t stairs = kLobbyBudget + size_t(climb * float(kStairBudget - kLobbyBudget));
    const size_t share = view.where == View::Inside ? kGeometryBudget : view.where == View::Stairwell ? stairs : kPlazaBudget;
    drawChunks(view, share - std::min(props, share / 2));
    if (view.where != View::Far) drawProps(story, mood, clock.time);
    drawScreens(view, story, clock);
    drawLeds(view, story, clock.time);
    drawAir(view, story, mood, clock.time);
    drawGlass(view, mood);
    if (view.where == View::Inside) drawPrompt(view, story, clock.time);
}

}  // namespace team07::hq
