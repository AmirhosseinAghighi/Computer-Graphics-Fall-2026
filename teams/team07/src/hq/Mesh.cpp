#include "hq/Mesh.h"

#include <algorithm>
#include <cmath>

namespace team07::hq {
namespace {

// Vertex colours have no view direction, so metals carry a fixed studio reflection of the room:
// bright ceiling above, a dark horizon band and a soft key light from the windows.
float studio(V n) {
    const float sky = glm::smoothstep(-.15f, .95f, n.y);
    const float key = std::pow(std::max(0.f, glm::dot(n, glm::normalize(V{.35f, .45f, .82f}))), 9.f);
    const float rim = std::pow(std::max(0.f, glm::dot(n, glm::normalize(V{-.8f, .25f, -.5f}))), 7.f);
    return .52f + .55f * sky + .75f * key + .40f * rim;
}

float scatter(V p) {
    const float s = std::sin(glm::dot(p, V{12.9898f, 78.233f, 37.719f})) * 43758.5453f;
    return s - std::floor(s);
}

// Where a face of the given size (metres) sits inside its atlas region.
struct Patch {
    glm::vec2 origin, u, v;
};
Patch crop(const Paint& paint, glm::vec2 size, V key) {
    const Region& r = *paint.region;
    if (paint.metres <= 0) return {r.origin, {r.span.x, 0}, {0, r.span.y}};
    const bool turned = size.y > size.x * 1.15f;  // keep wood grain and weave along the longer side
    if (turned) std::swap(size.x, size.y);
    const float tall = paint.metres * r.span.y / r.span.x;
    const glm::vec2 share{std::min(1.f, size.x / paint.metres), std::min(1.f, size.y / tall)};
    const glm::vec2 slack = (glm::vec2{1.f} - share) * glm::vec2{scatter(key), scatter(key * 1.7f + V{3.1f})};
    const glm::vec2 origin = r.origin + r.span * slack, span = r.span * share;
    return turned ? Patch{origin, {0, span.y}, {span.x, 0}} : Patch{origin, {span.x, 0}, {0, span.y}};
}

}  // namespace

Paint print(const Region& area, V tint) {
    Paint p(tint, area);
    p.sheet = Sheet::Screens;
    return p;
}

Mesh::Scope Mesh::at(V position, float yaw, float pitch, float roll) {
    glm::mat4 m = glm::translate(glm::mat4{1.f}, position);
    if (yaw != 0) m = glm::rotate(m, glm::radians(yaw), V{0, 1, 0});
    if (pitch != 0) m = glm::rotate(m, glm::radians(pitch), V{1, 0, 0});
    if (roll != 0) m = glm::rotate(m, glm::radians(roll), V{0, 0, 1});
    return Scope(*this, m);
}
Mesh::Scope Mesh::scaled(V factor) { return Scope(*this, glm::scale(glm::mat4{1.f}, factor)); }

void Mesh::display(Show show, V corner, V across, V up, float phase, int station) {
    displays.push_back({show, place(corner), turn(across), turn(up), phase, station});
    if (show != Show::Off) emitters.push_back({place(corner), turn(across), turn(up), show == Show::Diff ? 1.6f : 1.f, Glow});
}
void Mesh::lamp(V position, float power, Channel channel, V axis) {
    emitters.push_back({place(position), V{0.f}, V{0.f}, power, channel, glm::length(axis) > 0 ? glm::normalize(turn(axis)) : V{0.f}});
}
void Mesh::strip(V corner, V across, V up, float power, Channel channel) {
    emitters.push_back({place(corner), turn(across), turn(up), power, channel});
}
void Mesh::led(V position, V right, V up, V color, float rate, float phase) {
    leds.push_back({place(position), turn(right), turn(up), color, rate, phase});
}

std::uint32_t Mesh::add(V position, V normal, glm::vec2 st, const Paint& paint) {
    const V p{frame_ * glm::vec4(position, 1)};
    const V raw = glm::transpose(glm::inverse(glm::mat3(frame_))) * normal;
    const float length = glm::length(raw);
    const V n = length > 1e-8f ? raw / length : V{0, 1, 0};
    const V color = paint.metal ? paint.color * studio(n) : paint.color;
    vertices_.push_back({p, n, st, color, glm::min(paint.color * paint.region->tone, V{.95f}), paint.glow});
    return static_cast<std::uint32_t>(vertices_.size() - 1);
}

void Mesh::link(const Paint& paint, std::uint32_t a, std::uint32_t b, std::uint32_t c) {
    auto& list = triangles_[static_cast<int>(paint.sheet)];
    list.insert(list.end(), {a, b, c});
}

void Mesh::face(const std::array<V, 4>& p, const std::array<V, 4>& n, glm::vec2 size, const Paint& paint) {
    const Patch map = crop(paint, size, V{frame_ * glm::vec4(p[0], 1)});
    const std::uint32_t a = add(p[0], n[0], map.origin, paint), b = add(p[1], n[1], map.origin + map.u, paint);
    const std::uint32_t c = add(p[2], n[2], map.origin + map.u + map.v, paint), d = add(p[3], n[3], map.origin + map.v, paint);
    link(paint, a, b, c);
    link(paint, a, c, d);
}

void Mesh::quad(V corner, V across, V up, const Paint& paint) {
    const V n = glm::normalize(glm::cross(across, up));
    face({corner, corner + across, corner + across + up, corner + up}, {n, n, n, n}, {glm::length(across), glm::length(up)}, paint);
}

void Mesh::tri(V a, V b, V c, const Paint& paint) {
    const V n = glm::normalize(glm::cross(b - a, c - a));
    const Region& r = *paint.region;
    const auto i = add(a, n, r.origin, paint), j = add(b, n, r.origin + glm::vec2{r.span.x, 0}, paint);
    link(paint, i, j, add(c, n, r.origin + r.span, paint));
}

void Mesh::polygon(const std::vector<V>& points, const Paint& paint) {
    const V n = glm::normalize(glm::cross(points[1] - points[0], points[2] - points[0]));
    V lo = points[0], hi = points[0];
    for (const V& p : points) lo = glm::min(lo, p), hi = glm::max(hi, p);
    const V extent = glm::max(hi - lo, V{1e-4f});
    const int drop = extent.x < extent.y ? (extent.x < extent.z ? 0 : 2) : (extent.y < extent.z ? 1 : 2);
    const int s = drop == 0 ? 2 : 0, t = drop == 1 ? 2 : 1;
    const Patch map = crop(paint, {extent[s], extent[t]}, V{frame_ * glm::vec4(lo, 1)});
    std::vector<std::uint32_t> ring;
    for (const V& p : points) {
        const glm::vec2 k{(p[s] - lo[s]) / extent[s], (p[t] - lo[t]) / extent[t]};
        ring.push_back(add(p, n, map.origin + map.u * k.x + map.v * k.y, paint));
    }
    for (size_t i = 2; i < ring.size(); ++i) link(paint, ring[0], ring[i - 1], ring[i]);
}

void Mesh::box(V c, V s, const Paint& paint, unsigned faces) {
    const V a = c - s * .5f, b = c + s * .5f;
    if (faces & South) quad({a.x, a.y, b.z}, {s.x, 0, 0}, {0, s.y, 0}, paint);
    if (faces & North) quad({b.x, a.y, a.z}, {-s.x, 0, 0}, {0, s.y, 0}, paint);
    if (faces & East) quad({b.x, a.y, b.z}, {0, 0, -s.z}, {0, s.y, 0}, paint);
    if (faces & West) quad({a.x, a.y, a.z}, {0, 0, s.z}, {0, s.y, 0}, paint);
    if (faces & Top) quad({a.x, b.y, b.z}, {s.x, 0, 0}, {0, 0, -s.z}, paint);
    if (faces & Bottom) quad({a.x, a.y, a.z}, {s.x, 0, 0}, {0, 0, s.z}, paint);
}

// A box whose edges are chamfered and shaded smoothly, so they catch the light.
void Mesh::bevel(V c, V s, float e, const Paint& paint, unsigned faces) {
    if (quality_ < 1 && e < .06f) return box(c, s, paint, faces);
    const V h = s * .5f;
    e = std::min({e, h.x * .95f, h.y * .95f, h.z * .95f});
    const V k = h - V{e};
    struct Side { unsigned flag; int axis; float sign; };
    static constexpr std::array<Side, 6> sides{{{East, 0, 1}, {West, 0, -1}, {Top, 1, 1}, {Bottom, 1, -1}, {South, 2, 1}, {North, 2, -1}}};
    // Corner of the inset rectangle on the face `axis`.
    const auto point = [&](int axis, V sign) {
        V p = k * sign;
        p[axis] = h[axis] * sign[axis];
        return c + p;
    };
    const auto normal = [](int axis, float sign) { V n{0.f}; n[axis] = sign; return n; };
    for (const Side& side : sides) {
        if (!(faces & side.flag)) continue;
        const int u = (side.axis + 1) % 3, v = (side.axis + 2) % 3;
        const auto corner = [&](float a, float b) { V q; q[side.axis] = side.sign; q[u] = a * side.sign; q[v] = b; return point(side.axis, q); };
        const V n = normal(side.axis, side.sign);
        std::array<V, 4> p{corner(-1, -1), corner(1, -1), corner(1, 1), corner(-1, 1)};
        // Pictures and grain stay upright on vertical faces.
        if (side.axis == 0) p = {p[3], p[0], p[1], p[2]};
        if (side.axis == 0 && side.sign < 0) p = {p[2], p[3], p[0], p[1]};
        face(p, {n, n, n, n}, {glm::length(p[1] - p[0]), glm::length(p[2] - p[1])}, paint);
    }
    Paint edge = paint;
    if (paint.sheet == Sheet::Screens || paint.metres <= 0) {
        edge.color = paint.color * paint.region->tone;
        edge.region = &mat::white;
        edge.sheet = Sheet::Materials;
    }
    for (size_t i = 0; i < sides.size(); ++i)
        for (size_t j = i + 1; j < sides.size(); ++j) {
            const Side &a = sides[i], &b = sides[j];
            if (a.axis == b.axis || (!(faces & a.flag) && !(faces & b.flag))) continue;
            if (!(faces & Bottom) && (b.flag == Bottom || a.flag == Bottom)) continue;
            const int w = 3 - a.axis - b.axis;
            V q{0.f};
            q[a.axis] = a.sign;
            q[b.axis] = b.sign;
            const auto end = [&](float t) { V r = q; r[w] = t; return r; };
            const V na = normal(a.axis, a.sign), nb = normal(b.axis, b.sign);
            face({point(a.axis, end(-1)), point(a.axis, end(1)), point(b.axis, end(1)), point(b.axis, end(-1))}, {na, na, nb, nb},
                 {2 * k[w], e}, edge);
        }
    for (float x : {-1.f, 1.f})
        for (float y : {-1.f, 1.f})
            for (float z : {-1.f, 1.f}) {
                if (y < 0 && !(faces & Bottom)) continue;
                const V q{x, y, z};
                const auto uv = edge.region->origin + edge.region->span * .5f;
                link(edge, add(point(0, q), {x, 0, 0}, uv, edge), add(point(1, q), {0, y, 0}, uv, edge), add(point(2, q), {0, 0, z}, uv, edge));
            }
}

// A flat board with rounded plan corners and a slim top chamfer: desks, tables, trays, devices.
void Mesh::slab(V c, float w, float d, float h, float corner, const Paint& top, const Paint& side, int segments) {
    segments = fewer(segments, 1);
    corner = std::min({corner, w * .499f, d * .499f});
    const float lip = std::min(.004f, h * .3f);
    std::vector<glm::vec2> ring, normals;
    for (int q = 0; q < 4; ++q) {
        const glm::vec2 pivot{(q == 0 || q == 3 ? 1.f : -1.f) * (w / 2 - corner), (q < 2 ? 1.f : -1.f) * (d / 2 - corner)};
        for (int i = 0; i <= segments; ++i) {
            const float a = kPi / 2 * (q + static_cast<float>(i) / segments);
            const glm::vec2 n{std::cos(a), std::sin(a)};
            ring.push_back(pivot + n * corner);
            normals.push_back(n);
        }
    }
    std::vector<V> cap;
    const float high = c.y + h / 2, low = c.y - h / 2;
    for (size_t i = ring.size(); i-- > 0;) cap.push_back({c.x + ring[i].x - normals[i].x * lip, high, c.z + ring[i].y - normals[i].y * lip});
    polygon(cap, top);
    const auto uv = side.region->origin + side.region->span * glm::vec2{.5f, .5f};
    const auto strip = [&](size_t i) {
        const V n{normals[i].x, 0, normals[i].y};
        const V p{c.x + ring[i].x, 0, c.z + ring[i].y};
        const glm::vec2 along{side.region->span.x * .48f * std::sin(static_cast<float>(i) * 2 * kPi / ring.size()), 0};
        return std::array<std::uint32_t, 3>{add({p.x, low, p.z}, n, uv + along, side), add({p.x, high - lip, p.z}, n, uv + along, side),
                                            add({p.x - n.x * lip, high, p.z - n.z * lip}, glm::normalize(n + V{0, 1.6f, 0}), uv + along, side)};
    };
    std::array<std::uint32_t, 3> first = strip(0), last = first;
    for (size_t i = 1; i <= ring.size(); ++i) {
        const auto next = i == ring.size() ? first : strip(i);
        for (int k = 0; k < 2; ++k) {
            link(side, last[k], last[k + 1], next[k + 1]);
            link(side, last[k], next[k + 1], next[k]);
        }
        last = next;
    }
}

void Mesh::tube(V a, V b, float r0, float r1, const Paint& paint, int sides, bool capEnd, bool capStart) {
    if (coarse() && r0 + r1 < .012f) return;
    sides = fewer(sides, r0 + r1 < .05f ? 3 : coarse() ? 5 : 6);
    const V axis = glm::normalize(b - a);
    const V u = glm::normalize(glm::cross(axis, std::abs(axis.y) > .9f ? V{1, 0, 0} : V{0, 1, 0})), v = glm::cross(axis, u);
    const float lean = (r0 - r1) / std::max(1e-4f, glm::length(b - a));
    std::vector<std::uint32_t> low, high;
    std::vector<V> endRing, startRing;
    for (int i = 0; i <= sides; ++i) {
        const float t = static_cast<float>(i) / sides, angle = 2 * kPi * t;
        const V n = u * std::cos(angle) + v * std::sin(angle), slope = n + axis * lean;
        const glm::vec2 st = paint.region->origin + paint.region->span * glm::vec2{t, 0};
        low.push_back(add(a + n * r0, slope, st, paint));
        high.push_back(add(b + n * r1, slope, st + glm::vec2{0, paint.region->span.y}, paint));
        if (i < sides) endRing.push_back(b + n * r1), startRing.push_back(a + n * r0);
    }
    for (int i = 0; i < sides; ++i) {
        link(paint, low[i], low[i + 1], high[i + 1]);
        link(paint, low[i], high[i + 1], high[i]);
    }
    if (capEnd) polygon(endRing, paint);
    if (capStart) polygon({startRing.rbegin(), startRing.rend()}, paint);
}

void Mesh::path(const std::vector<V>& points, float radius, const Paint& paint, int sides) {
    if (quality_ < 1 && points.size() > 5) {
        std::vector<V> sparse;
        for (size_t i = 0; i < points.size(); i += 2) sparse.push_back(points[i]);
        if (points.size() % 2 == 0) sparse.push_back(points.back());
        if ((radius < .004f && points.size() > 9) || (coarse() && radius < .0062f)) return;  // threads and grilles vanish into a pixel
        return path(sparse, radius, paint, 3);
    }
    sides = fewer(sides, 3);
    std::vector<std::uint32_t> last;
    V u{0.f};
    for (size_t i = 0; i < points.size(); ++i) {
        const V dir = glm::normalize(points[std::min(i + 1, points.size() - 1)] - points[i > 0 ? i - 1 : 0]);
        if (i == 0) u = std::abs(dir.y) > .9f ? V{1, 0, 0} : V{0, 1, 0};
        u = glm::normalize(u - dir * glm::dot(u, dir));
        const V v = glm::cross(dir, u);
        std::vector<std::uint32_t> ring;
        for (int k = 0; k < sides; ++k) {
            const float a = 2 * kPi * k / sides;
            const V n = u * std::cos(a) + v * std::sin(a);
            ring.push_back(add(points[i] + n * radius, n, paint.region->origin + paint.region->span * .5f, paint));
        }
        for (int k = 0; k < sides && !last.empty(); ++k) {
            const int m = (k + 1) % sides;
            link(paint, last[k], last[m], ring[m]);
            link(paint, last[k], ring[m], ring[k]);
        }
        last = ring;
    }
}

void Mesh::curve(const std::vector<V>& c, int steps, float radius, const Paint& paint, int sides) {
    std::vector<V> points;
    const int last = static_cast<int>(c.size()) - 1;
    for (int i = 0; i < last; ++i) {
        const V &a = c[std::max(0, i - 1)], &b = c[i], &d = c[i + 1], &e = c[std::min(last, i + 2)];
        for (int k = 0; k < steps; ++k) {
            const float t = static_cast<float>(k) / steps;
            points.push_back(.5f * ((2.f * b) + (d - a) * t + (2.f * a - 5.f * b + 4.f * d - e) * t * t + (3.f * b - a - 3.f * d + e) * t * t * t));
        }
    }
    points.push_back(c.back());
    path(points, radius, paint, sides);
}

void Mesh::lathe(V base, const std::vector<glm::vec2>& profile, const Paint& paint, int sides) {
    sides = fewer(sides, coarse() ? 6 : 10);
    std::vector<std::uint32_t> last;
    for (size_t i = 0; i < profile.size(); ++i) {
        const glm::vec2 before = profile[i > 0 ? i - 1 : 0], after = profile[std::min(i + 1, profile.size() - 1)];
        const glm::vec2 run = after - before;
        const glm::vec2 slope = glm::length(run) > 1e-6f ? glm::normalize(glm::vec2{run.y, -run.x}) : glm::vec2{0, 1};
        std::vector<std::uint32_t> ring;
        for (int k = 0; k <= sides; ++k) {
            const float a = 2 * kPi * k / sides;
            const V n{slope.x * std::cos(a), slope.y, slope.x * std::sin(a)};
            const glm::vec2 st{static_cast<float>(k) / sides, static_cast<float>(i) / (profile.size() - 1)};
            ring.push_back(add(base + V{profile[i].x * std::cos(a), profile[i].y, profile[i].x * std::sin(a)}, n,
                               paint.region->origin + paint.region->span * st, paint));
        }
        for (int k = 0; k < sides && !last.empty(); ++k) {
            if (profile[i - 1].x > 1e-5f) link(paint, last[k], ring[k + 1], last[k + 1]);
            if (profile[i].x > 1e-5f) link(paint, last[k], ring[k], ring[k + 1]);
        }
        last = ring;
    }
}

// Upholstery: a superellipsoid, square in plan with inflated faces and a soft seam line.
void Mesh::puff(V c, V size, const Paint& paint, float softness, int slices, int stacks) {
    slices = fewer(slices, coarse() ? 6 : size.x > .3f ? 11 : 8), stacks = fewer(stacks, 3);
    const auto power = [](float v, float e) { return std::copysign(std::pow(std::abs(v), e), v); };
    const V h = size * .5f;
    std::vector<std::uint32_t> last;
    for (int i = 0; i <= stacks; ++i) {
        const float b = kPi * (static_cast<float>(i) / stacks - .5f), cb = std::cos(b), sb = std::sin(b);
        std::vector<std::uint32_t> ring;
        for (int k = 0; k <= slices; ++k) {
            const float a = 2 * kPi * (k + .5f) / slices, ca = std::cos(a), sa = std::sin(a);
            const float girth = power(std::max(0.f, cb), softness);
            const V p{h.x * girth * power(ca, softness), h.y * power(sb, softness + .25f), h.z * girth * power(sa, softness)};
            const V n{power(std::max(0.f, cb), 2 - softness) * power(ca, 2 - softness) / h.x, power(sb, 1.75f - softness) / h.y,
                      power(std::max(0.f, cb), 2 - softness) * power(sa, 2 - softness) / h.z};
            const glm::vec2 st{.5f + .48f * p.x / h.x, .5f + .48f * (std::abs(sb) > .7f ? p.z / h.z : p.y / h.y)};
            ring.push_back(add(c + p, glm::length(n) > 1e-6f ? n : V{0, sb, 0}, paint.region->origin + paint.region->span * st, paint));
        }
        for (int k = 0; k < slices && !last.empty(); ++k) {
            if (i > 1) link(paint, last[k], ring[k + 1], last[k + 1]);
            if (i < stacks) link(paint, last[k], ring[k], ring[k + 1]);
        }
        last = ring;
    }
}

void Mesh::surface(int columns, int rows, const std::function<V(float, float)>& shape, const Paint& paint) {
    columns = fewer(columns, 1), rows = fewer(rows, 1);
    constexpr float e = .01f;
    std::vector<std::uint32_t> last;
    for (int j = 0; j <= rows; ++j) {
        std::vector<std::uint32_t> ring;
        for (int i = 0; i <= columns; ++i) {
            const float u = static_cast<float>(i) / columns, v = static_cast<float>(j) / rows;
            const V du = shape(std::min(1.f, u + e), v) - shape(std::max(0.f, u - e), v);
            const V dv = shape(u, std::min(1.f, v + e)) - shape(u, std::max(0.f, v - e));
            const V n = glm::cross(du, dv);
            ring.push_back(add(shape(u, v), glm::length(n) > 1e-9f ? n : V{0, 1, 0}, paint.region->origin + paint.region->span * glm::vec2{u, v}, paint));
        }
        for (int i = 0; i < columns && !last.empty(); ++i) {
            link(paint, last[i], last[i + 1], ring[i + 1]);
            link(paint, last[i], ring[i + 1], ring[i]);
        }
        last = ring;
    }
}

}  // namespace team07::hq
