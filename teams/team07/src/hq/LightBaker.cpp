#include "hq/LightBaker.h"

#include <algorithm>
#include <cmath>

#include "hq/Layout.h"

namespace team07::hq {
namespace {

constexpr float kCell = .065f;
constexpr int kNx = 242, kNy = 50, kNz = 242;
constexpr V kOrigin{-7.86f, 0, -7.86f};

constexpr float kProbe = .52f;
constexpr int kPx = 31, kPy = 6, kPz = 31;
constexpr V kProbeOrigin{-7.80f, .26f, -7.80f};

constexpr float kCoarse = .40f;
constexpr int kCx = 40, kCy = 9, kCz = 40;

// Evenly spread directions over the sphere.
V direction(int i, int count) {
    const float y = 1 - 2 * (i + .5f) / count, r = std::sqrt(1 - y * y), a = i * 2.39996323f;
    return {r * std::cos(a), y, r * std::sin(a)};
}

int coarseCell(V p) {
    const glm::ivec3 c = glm::clamp(glm::ivec3((p - kOrigin) / kCoarse), glm::ivec3(0), glm::ivec3(kCx - 1, kCy - 1, kCz - 1));
    return (c.y * kCz + c.z) * kCx + c.x;
}

float brightness(V c) { return glm::dot(c, V{.30f, .55f, .15f}); }

void gain(Light& sum, const Light& more, float by) {
    for (int k = 0; k < kChannels; ++k) sum[k] += more[k] * by;
}

}  // namespace

LightBaker::LightBaker(const Scene& scene) : scene_(scene) {
    voxelise();
    visitWindows([&](const Window& w) {
        // Light from outside, a little stronger from the upper half of each opening.
        const V a = facePoint(w.side, w.center - w.half, kSill, kInner), b = facePoint(w.side, w.center + w.half, kSill, kInner);
        const float middle = (kSill + kLintel) / 2;
        addSource({b, a - b, {0, middle - kSill, 0}, 2.0f, Sky});
        addSource({b + V{0, middle - kSill, 0}, a - b, {0, kLintel - middle, 0}, 3.2f, Sky});
    });
    for (const Chunk& c : scene.chunks)
        for (const Emitter& e : c.mesh.emitters) addSource(e);
    // Which sources can matter in each coarse cell.
    near_.resize(static_cast<size_t>(kCx) * kCy * kCz);
    for (size_t i = 0; i < near_.size(); ++i) {
        const V middle = kOrigin + kCoarse * V{i % kCx + .5f, i / (kCx * kCz) + .5f, (i / kCx) % kCz + .5f};
        for (size_t k = 0; k < sources_.size(); ++k) {
            const V away = middle - sources_[k].position;
            const float reach = kCoarse * .87f;
            if (glm::length(away) > sources_[k].range + reach) continue;
            if (sources_[k].size > 0 && glm::dot(away, sources_[k].facing) < -reach) continue;
            near_[i].push_back(static_cast<std::uint16_t>(k));
        }
    }
    gatherBounces();
}

int LightBaker::cell(V p) const {
    const V q = (p - kOrigin) / kCell;
    const int x = static_cast<int>(q.x), y = static_cast<int>(q.y), z = static_cast<int>(q.z);
    if (!(q.x >= 0 && q.y >= 0 && q.z >= 0) || x >= kNx || y >= kNy || z >= kNz) return -1;
    return (y * kNz + z) * kNx + x;
}

// Spreads every triangle's area over the cells it crosses. Thin cables become thin shade.
void LightBaker::voxelise() {
    std::vector<float> area(static_cast<size_t>(kNx) * kNy * kNz, 0.f);
    for (const Chunk& c : scene_.chunks) {
        const auto& v = c.mesh.vertices();
        for (Sheet sheet : {Sheet::Materials, Sheet::Screens}) {
            const auto& t = c.mesh.triangles(sheet);
            for (size_t i = 0; i < t.size(); i += 3) {
                const V a = v[t[i]].position, ab = v[t[i + 1]].position - a, ac = v[t[i + 2]].position - a;
                const float size = glm::length(glm::cross(ab, ac)) * .5f;
                const float longest = std::max({glm::length(ab), glm::length(ac), glm::length(ab - ac)});
                const int n = std::max(1, static_cast<int>(std::ceil(longest / (kCell * .6f))));
                const float share = size / (n * n);
                for (int j = 0; j < n; ++j)
                    for (int k = 0; k < 2 * (n - j) - 1; ++k) {
                        const float u = (j + 1 / 3.f) / n, w = (k / 2 + (k % 2 ? 2 / 3.f : 1 / 3.f)) / n;
                        const int at = cell(a + ab * u + ac * std::min(w, 1 - u));
                        if (at >= 0) area[at] += share;
                    }
            }
        }
    }
    solid_.resize(area.size());
    for (size_t i = 0; i < area.size(); ++i) solid_[i] = static_cast<std::uint8_t>(255 * std::min(1.f, .85f * area[i] / (kCell * kCell)));
}

void LightBaker::addSource(const Emitter& e) {
    const float across = glm::length(e.u), up = glm::length(e.v);
    if (across <= 0) {
        sources_.push_back({e.position, V{0.f}, e.axis, e.power, 0, e.channel, std::sqrt(e.power / .006f)});
        return;
    }
    const V facing = glm::normalize(glm::cross(e.u, e.v));
    const int columns = std::clamp(static_cast<int>(across / .42f + .5f), 1, 8), rows = std::clamp(static_cast<int>(up / .42f + .5f), 1, 8);
    const float size = across * up / (columns * rows);
    for (int i = 0; i < columns; ++i)
        for (int j = 0; j < rows; ++j)
            sources_.push_back({e.position + e.u * ((i + .5f) / columns) + e.v * ((j + .5f) / rows), facing, V{0.f}, e.power * size / kPi, size, e.channel,
                                std::sqrt(e.power * size / kPi / .0028f)});
}

// Fraction of light that survives the trip. The first and last few centimetres are free, so surfaces do
// not shade themselves and bulbs are not trapped inside their own fittings.
float LightBaker::clearance(V from, V to) const {
    const V way = to - from;
    const float length = glm::length(way);
    const int steps = static_cast<int>((length - .13f) / kCell);
    const V step = way / length * kCell;
    float left = 1;
    V p = from + step * .5f;
    for (int i = 0; i < steps; ++i, p += step) {
        const int at = cell(p);
        if (at < 0) continue;
        if (solid_[at]) {
            left *= 1 - solid_[at] / 255.f;
            if (left < .02f) return 0;
        }
    }
    return left;
}

Light LightBaker::direct(V p, V n) const {
    Light sum{};
    const V start = p + n * (kCell * 1.08f);
    for (const std::uint16_t index : near_[coarseCell(p)]) {
        const Source& s = sources_[index];
        const V to = s.position - p;
        const float d2 = glm::dot(to, to);
        if (d2 > s.range * s.range) continue;
        const float d = std::sqrt(d2) + 1e-5f;
        const V w = to / d;
        float power = s.power * std::max(0.f, glm::dot(n, w) * .94f + .06f);
        if (s.size > 0) {
            power *= std::max(0.f, -glm::dot(s.facing, w)) / (d2 + s.size * .5f);
        } else {
            if (glm::dot(s.axis, s.axis) > 0) {
                const float c = -glm::dot(s.axis, w);
                power *= .10f + .90f * glm::smoothstep(.22f, .92f, c);  // shades throw a wide, soft cone
            }
            power /= d2 + .05f;
        }
        if (power < .0025f) continue;
        sum[s.channel] += power * clearance(start, s.position);
    }
    return sum;
}

void LightBaker::gatherBounces() {
    constexpr int kRays = 56;
    const size_t cells = static_cast<size_t>(kCx) * kCy * kCz;
    struct Surface { V p, n; float albedo; int cell; Light light; };
    std::vector<Surface> surfaces;
    for (const PlanePatch& patch : scene_.patches) {
        const Plane& plane = scene_.planes[patch.plane];
        const V n = glm::normalize(glm::cross(plane.u, plane.v));
        const glm::vec2 a = patch.at[0], b = patch.at[patch.at.size() / 2];
        const int nu = std::max(1, static_cast<int>(std::abs(b.x - a.x) * glm::length(plane.u) / .3f)), nv = std::max(1, static_cast<int>(std::abs(b.y - a.y) * glm::length(plane.v) / .3f));
        for (int i = 0; i < nu; ++i)
            for (int j = 0; j < nv; ++j) {
                const V p = plane.origin + plane.u * glm::mix(a.x, b.x, (i + .5f) / nu) + plane.v * glm::mix(a.y, b.y, (j + .5f) / nv);
                surfaces.push_back({p, n, brightness(patch.albedo), coarseCell(p), {}});
            }
    }
    for (const Chunk& c : scene_.chunks) {
        const auto& v = c.mesh.vertices();
        for (size_t i = 0; i < v.size(); i += 23) surfaces.push_back({v[i].position, v[i].normal, brightness(v[i].albedo), coarseCell(v[i].position), {}});
    }
    for (Surface& s : surfaces) s.light = direct(s.p, s.n);

    const size_t count = static_cast<size_t>(kPx) * kPy * kPz;
    probes_.assign(count, {});
    valid_.assign(count, 1.f);
    // Where each probe ray ends does not change between bounces.
    std::vector<int> hits(count * kRays);
    for (size_t i = 0; i < count; ++i) {
        const V at = kProbeOrigin + kProbe * V{i % kPx, i / (kPx * kPz), (i / kPx) % kPz};
        const int home = cell(at);
        valid_[i] = home >= 0 && solid_[home] > 90 ? .02f : 1.f;
        for (int r = 0; r < kRays; ++r) {
            const V step = direction(r, kRays) * kCell;
            V p = at + step;
            float left = 1;
            for (int k = 0; k < 340; ++k, p += step) {
                const int c = cell(p);
                if (c < 0) break;
                left *= 1 - solid_[c] / 255.f;
                if (left < .4f) break;
            }
            hits[i * kRays + r] = coarseCell(p);
        }
    }
    for (int bounce = 0; bounce < 2; ++bounce) {
        std::vector<Light> radiance(cells, Light{});
        std::vector<float> weight(cells, 0.f);
        for (const Surface& s : surfaces) {
            Light total = s.light;
            if (bounce > 0) gain(total, indirect(s.p, s.n), 1);
            gain(radiance[s.cell], total, s.albedo);
            weight[s.cell] += 1;
        }
        std::vector<std::array<Light, 6>> next(count);
        for (size_t i = 0; i < count; ++i) {
            std::array<float, 6> norm{};
            for (int r = 0; r < kRays; ++r) {
                const V d = direction(r, kRays);
                const int c = hits[i * kRays + r];
                for (int f = 0; f < 6; ++f) {
                    const float cosine = (f % 2 ? -1 : 1) * d[f / 2];
                    if (cosine <= 0) continue;
                    norm[f] += cosine;
                    if (weight[c] > 0) gain(next[i][f], radiance[c], cosine / weight[c]);
                }
            }
            for (int f = 0; f < 6; ++f)
                for (float& v : next[i][f]) v /= norm[f];
        }
        probes_ = next;
    }
}

Light LightBaker::indirect(V p, V n) const {
    const V q = glm::clamp((p + n * .16f - kProbeOrigin) / kProbe, V{0.f}, V{kPx - 1.001f, kPy - 1.001f, kPz - 1.001f});
    const glm::ivec3 base(q);
    const V t = q - V(base), n2 = n * n;
    Light sum{};
    float total = 0;
    for (int k = 0; k < 8; ++k) {
        const glm::ivec3 o{k & 1, (k >> 1) & 1, k >> 2};
        const glm::ivec3 c = base + o;
        const size_t i = (static_cast<size_t>(c.y) * kPz + c.z) * kPx + c.x;
        const float w = (o.x ? t.x : 1 - t.x) * (o.y ? t.y : 1 - t.y) * (o.z ? t.z : 1 - t.z) * valid_[i];
        if (w <= 0) continue;
        total += w;
        for (int axis = 0; axis < 3; ++axis) gain(sum, probes_[i][axis * 2 + (n[axis] < 0)], w * n2[axis]);
    }
    if (total > 0)
        for (float& v : sum) v /= total;
    return sum;
}

float LightBaker::openness(V p, V n) const {
    constexpr int kRays = 14, kReach = 7;
    const V start = p + n * (kCell * 1.02f);
    float open = 0, norm = 0;
    for (int r = 0; r < kRays; ++r) {
        V d = direction(r, kRays);
        if (glm::dot(d, n) < 0) d = -d;
        const float cosine = glm::dot(d, n) + .15f;
        norm += cosine;
        float left = 1;
        V q = start;
        for (int k = 0; k < kReach && left > .05f; ++k, q += d * kCell) {
            const int at = cell(q);
            const float fade = 1 - static_cast<float>(k) / kReach;
            if (at >= 0) left *= 1 - solid_[at] / 255.f * fade;
            else if (q.x < kOrigin.x + .04f || q.x > -kOrigin.x - .04f || q.z < kOrigin.z + .04f || q.z > -kOrigin.z - .04f || q.y < 0) left *= 1 - .8f * fade;
        }
        open += left * cosine;
    }
    return open / norm;
}

Light LightBaker::at(V p, V n) const {
    Light sum = direct(p, n);
    const float open = openness(p, n);
    for (float& v : sum) v *= .55f + .45f * open;
    gain(sum, indirect(p, n), open * 1.45f);
    return sum;
}

std::vector<Light> LightBaker::bakePlanes() const {
    std::vector<Light> map(static_cast<size_t>(Scene::kMapWidth) * Scene::kMapHeight, Light{});
    const auto texel = [&](int x, int y) -> Light& { return map[static_cast<size_t>(y) * Scene::kMapWidth + x]; };
    for (const Plane& p : scene_.planes) {
        const V n = glm::normalize(glm::cross(p.u, p.v));
        for (int y = 0; y < p.height; ++y)
            for (int x = 0; x < p.width; ++x) texel(p.x + x, p.y + y) = at(p.origin + p.u * ((x + .5f) / p.width) + p.v * ((y + .5f) / p.height), n);
        // A small tent filter hides the voxel steps in the shadow edges.
        std::vector<Light> soft(static_cast<size_t>(p.width) * p.height);
        for (int y = 0; y < p.height; ++y)
            for (int x = 0; x < p.width; ++x) {
                Light& sum = soft[static_cast<size_t>(y) * p.width + x];
                for (int j = -1; j <= 1; ++j)
                    for (int i = -1; i <= 1; ++i)
                        gain(sum, texel(p.x + std::clamp(x + i, 0, p.width - 1), p.y + std::clamp(y + j, 0, p.height - 1)), (i ? .25f : .5f) * (j ? .25f : .5f));
            }
        // One texel of padding keeps bilinear filtering inside the plane.
        for (int y = -1; y <= p.height; ++y)
            for (int x = -1; x <= p.width; ++x)
                texel(p.x + x, p.y + y) = soft[static_cast<size_t>(std::clamp(y, 0, p.height - 1)) * p.width + std::clamp(x, 0, p.width - 1)];
    }
    return map;
}

}  // namespace team07::hq
