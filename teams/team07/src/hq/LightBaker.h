#pragma once

#include <array>
#include <cstdint>
#include <vector>

#include "hq/Scene.h"

namespace team07::hq {

// Light arriving at a point, one value per channel. The renderer gives the channels their colours.
using Light = std::array<float, kChannels>;

// Start-up global illumination for the office: direct light with soft shadows from every window, lamp,
// monitor and LED strip, two bounces through a grid of probes, and contact occlusion. Shadows are
// traced through a voxel copy of the furniture.
class LightBaker {
public:
    explicit LightBaker(const Scene& scene);

    Light at(V position, V normal) const;
    // One value per light-map texel, blank outside the planes.
    std::vector<Light> bakePlanes() const;

private:
    struct Source {
        V position, facing, axis;
        float power, size;  // size 0 marks a point
        Channel channel;
        float range;
    };
    void voxelise();
    void addSource(const Emitter& e);
    void gatherBounces();
    float clearance(V from, V to) const;
    Light direct(V p, V n) const;
    Light indirect(V p, V n) const;
    float openness(V p, V n) const;
    int cell(V p) const;

    const Scene& scene_;
    std::vector<std::uint8_t> solid_;
    std::vector<Source> sources_;
    std::vector<std::vector<std::uint16_t>> near_;
    std::vector<std::array<Light, 6>> probes_;
    std::vector<float> valid_;
};

}  // namespace team07::hq
