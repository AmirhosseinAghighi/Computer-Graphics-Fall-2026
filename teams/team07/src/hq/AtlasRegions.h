#pragma once

#include <glm/glm.hpp>

namespace team07::hq {

// Texture-space rectangles (origin at the lower left) with the average tone used by the light baker.
struct Region {
    glm::vec2 origin, span;
    glm::vec3 tone;
};

namespace mat {
inline constexpr Region concrete{{0.001953f, 0.501953f}, {0.496094f, 0.496094f}, {0.609f, 0.589f, 0.555f}};
inline constexpr Region oak{{0.501953f, 0.751953f}, {0.496094f, 0.246094f}, {0.693f, 0.514f, 0.330f}};
inline constexpr Region walnut{{0.501953f, 0.626953f}, {0.246094f, 0.121094f}, {0.384f, 0.248f, 0.157f}};
inline constexpr Region birch{{0.751953f, 0.626953f}, {0.246094f, 0.121094f}, {0.833f, 0.702f, 0.522f}};
inline constexpr Region brick{{0.501953f, 0.501953f}, {0.246094f, 0.121094f}, {0.389f, 0.217f, 0.168f}};
inline constexpr Region subway{{0.751953f, 0.501953f}, {0.246094f, 0.121094f}, {0.800f, 0.809f, 0.771f}};
inline constexpr Region rug{{0.001953f, 0.251953f}, {0.246094f, 0.246094f}, {0.353f, 0.509f, 0.421f}};
inline constexpr Region carpet{{0.251953f, 0.376953f}, {0.121094f, 0.121094f}, {0.251f, 0.303f, 0.298f}};
inline constexpr Region fabric{{0.376953f, 0.376953f}, {0.121094f, 0.121094f}, {0.881f, 0.881f, 0.881f}};
inline constexpr Region felt{{0.251953f, 0.251953f}, {0.121094f, 0.121094f}, {0.865f, 0.865f, 0.865f}};
inline constexpr Region leather{{0.376953f, 0.251953f}, {0.121094f, 0.121094f}, {0.872f, 0.872f, 0.872f}};
inline constexpr Region leaf{{0.501953f, 0.251953f}, {0.121094f, 0.246094f}, {0.216f, 0.408f, 0.205f}};
inline constexpr Region blade{{0.626953f, 0.251953f}, {0.121094f, 0.246094f}, {0.278f, 0.492f, 0.267f}};
inline constexpr Region perforated{{0.751953f, 0.376953f}, {0.121094f, 0.121094f}, {0.237f, 0.237f, 0.237f}};
inline constexpr Region brushed{{0.876953f, 0.376953f}, {0.121094f, 0.121094f}, {0.769f, 0.778f, 0.788f}};
inline constexpr Region keyboard{{0.751953f, 0.283203f}, {0.246094f, 0.089844f}, {0.167f, 0.180f, 0.194f}};
inline constexpr Region white{{0.751953f, 0.251953f}, {0.027344f, 0.027344f}, {1.000f, 1.000f, 1.000f}};
inline constexpr Region vent{{0.783203f, 0.251953f}, {0.089844f, 0.027344f}, {0.503f, 0.503f, 0.503f}};
inline constexpr Region shadow{{0.001953f, 0.126953f}, {0.121094f, 0.121094f}, {0.000f, 0.000f, 0.000f}};
inline constexpr Region glow{{0.126953f, 0.126953f}, {0.121094f, 0.121094f}, {1.000f, 1.000f, 1.000f}};
inline constexpr Region snacks{{0.251953f, 0.126953f}, {0.496094f, 0.121094f}, {0.618f, 0.580f, 0.470f}};
inline constexpr Region books{{0.251953f, 0.064453f}, {0.246094f, 0.058594f}, {0.468f, 0.454f, 0.360f}};
inline constexpr Region fridge{{0.751953f, 0.001953f}, {0.121094f, 0.246094f}, {0.745f, 0.748f, 0.721f}};
inline constexpr Region server{{0.876953f, 0.001953f}, {0.121094f, 0.246094f}, {0.151f, 0.163f, 0.176f}};
inline constexpr Region plaster{{0.001953f, 0.001953f}, {0.246094f, 0.121094f}, {0.930f, 0.930f, 0.930f}};
inline constexpr Region stickers{{0.501953f, 0.001953f}, {0.121094f, 0.121094f}, {0.671f, 0.646f, 0.644f}};
inline constexpr Region notes{{0.626953f, 0.001953f}, {0.121094f, 0.121094f}, {0.746f, 0.684f, 0.561f}};
}  // namespace mat

namespace art {
inline constexpr Region font{{0.000977f, 0.848633f}, {0.248047f, 0.150391f}, {1.000f, 1.000f, 1.000f}};
inline constexpr Region code{{0.250977f, 0.750977f}, {0.248047f, 0.248047f}, {0.092f, 0.114f, 0.146f}};
inline constexpr Region log{{0.500977f, 0.750977f}, {0.248047f, 0.248047f}, {0.082f, 0.104f, 0.110f}};
inline constexpr Region diff{{0.750977f, 0.750977f}, {0.248047f, 0.248047f}, {0.912f, 0.925f, 0.920f}};
inline constexpr Region anton{{0.000977f, 0.610352f}, {0.248047f, 0.138672f}, {0.069f, 0.087f, 0.081f}};
inline constexpr Region btc{{0.250977f, 0.610352f}, {0.248047f, 0.138672f}, {0.077f, 0.079f, 0.098f}};
inline constexpr Region chat{{0.500977f, 0.610352f}, {0.248047f, 0.138672f}, {0.171f, 0.145f, 0.217f}};
inline constexpr Region net{{0.750977f, 0.610352f}, {0.248047f, 0.138672f}, {0.046f, 0.082f, 0.107f}};
inline constexpr Region weiss{{0.000977f, 0.469727f}, {0.248047f, 0.138672f}, {0.074f, 0.110f, 0.133f}};
inline constexpr Region hotdog{{0.250977f, 0.469727f}, {0.123047f, 0.138672f}, {0.857f, 0.757f, 0.656f}};
inline constexpr Region shoe{{0.375977f, 0.469727f}, {0.123047f, 0.138672f}, {0.764f, 0.702f, 0.700f}};
inline constexpr Region wallpaper{{0.500977f, 0.469727f}, {0.248047f, 0.138672f}, {0.119f, 0.395f, 0.403f}};
inline constexpr Region deploy{{0.750977f, 0.469727f}, {0.248047f, 0.138672f}, {0.045f, 0.136f, 0.124f}};
inline constexpr Region tip{{0.000977f, 0.329102f}, {0.248047f, 0.138672f}, {0.905f, 0.912f, 0.899f}};
inline constexpr Region middleout{{0.250977f, 0.329102f}, {0.248047f, 0.138672f}, {0.852f, 0.899f, 0.881f}};
inline constexpr Region russfest{{0.500977f, 0.329102f}, {0.123047f, 0.138672f}, {0.458f, 0.265f, 0.304f}};
inline constexpr Region triangles{{0.625977f, 0.329102f}, {0.123047f, 0.138672f}, {0.795f, 0.811f, 0.809f}};
inline constexpr Region valuation{{0.750977f, 0.329102f}, {0.123047f, 0.138672f}, {0.913f, 0.889f, 0.821f}};
inline constexpr Region hostel{{0.875977f, 0.329102f}, {0.123047f, 0.138672f}, {0.712f, 0.739f, 0.706f}};
inline constexpr Region hamelin{{0.000977f, 0.250977f}, {0.154297f, 0.076172f}, {0.685f, 0.569f, 0.388f}};
inline constexpr Region conference{{0.157227f, 0.250977f}, {0.091797f, 0.076172f}, {0.166f, 0.197f, 0.191f}};
inline constexpr Region richard{{0.250977f, 0.250977f}, {0.091797f, 0.076172f}, {0.131f, 0.172f, 0.176f}};
inline constexpr Region tres{{0.344727f, 0.250977f}, {0.091797f, 0.076172f}, {0.832f, 0.747f, 0.562f}};
inline constexpr Region hooli{{0.438477f, 0.250977f}, {0.091797f, 0.076172f}, {0.779f, 0.766f, 0.817f}};
inline constexpr Region aviato{{0.532227f, 0.250977f}, {0.091797f, 0.076172f}, {0.851f, 0.855f, 0.846f}};
inline constexpr Region jared{{0.625977f, 0.250977f}, {0.091797f, 0.076172f}, {0.914f, 0.855f, 0.772f}};
inline constexpr Region bachmanity{{0.719727f, 0.250977f}, {0.123047f, 0.076172f}, {0.486f, 0.435f, 0.307f}};
inline constexpr Region keycap{{0.844727f, 0.250977f}, {0.060547f, 0.076172f}, {0.266f, 0.302f, 0.304f}};
inline constexpr Region alwaysblue{{0.907227f, 0.250977f}, {0.091797f, 0.076172f}, {0.118f, 0.137f, 0.173f}};
inline constexpr Region chess{{0.000977f, 0.125977f}, {0.123047f, 0.123047f}, {0.612f, 0.494f, 0.376f}};
inline constexpr Region article{{0.125977f, 0.125977f}, {0.123047f, 0.123047f}, {0.783f, 0.794f, 0.766f}};
inline constexpr Region notebook{{0.250977f, 0.125977f}, {0.123047f, 0.123047f}, {0.931f, 0.907f, 0.862f}};
inline constexpr Region paper{{0.375977f, 0.125977f}, {0.123047f, 0.123047f}, {0.912f, 0.918f, 0.906f}};
inline constexpr Region rip{{0.000977f, 0.063477f}, {0.123047f, 0.060547f}, {0.578f, 0.486f, 0.297f}};
inline constexpr Region gil{{0.125977f, 0.094727f}, {0.123047f, 0.029297f}, {0.160f, 0.167f, 0.172f}};
inline constexpr Region dinesh{{0.125977f, 0.063477f}, {0.123047f, 0.029297f}, {0.529f, 0.398f, 0.158f}};
inline constexpr Region photo{{0.250977f, 0.063477f}, {0.060547f, 0.060547f}, {0.722f, 0.721f, 0.740f}};
inline constexpr Region badge{{0.313477f, 0.063477f}, {0.060547f, 0.060547f}, {0.820f, 0.853f, 0.829f}};
inline constexpr Region fridge{{0.375977f, 0.063477f}, {0.060547f, 0.060547f}, {0.184f, 0.192f, 0.189f}};
inline constexpr Region hazard{{0.438477f, 0.063477f}, {0.060547f, 0.060547f}, {0.837f, 0.689f, 0.216f}};
inline constexpr Region breakglass{{0.000977f, 0.000977f}, {0.123047f, 0.060547f}, {0.770f, 0.710f, 0.650f}};
inline constexpr Region exit{{0.125977f, 0.000977f}, {0.123047f, 0.060547f}, {0.091f, 0.304f, 0.221f}};
inline constexpr Region plate{{0.250977f, 0.000977f}, {0.123047f, 0.060547f}, {0.814f, 0.867f, 0.850f}};
inline constexpr Region white{{0.375977f, 0.047852f}, {0.013672f, 0.013672f}, {1.000f, 1.000f, 1.000f}};
inline constexpr Region newnet{{0.391602f, 0.000977f}, {0.107422f, 0.060547f}, {0.260f, 0.171f, 0.167f}};
inline constexpr Region mural{{0.500977f, 0.000977f}, {0.498047f, 0.248047f}, {0.362f, 0.571f, 0.473f}};
}  // namespace art

}  // namespace team07::hq
