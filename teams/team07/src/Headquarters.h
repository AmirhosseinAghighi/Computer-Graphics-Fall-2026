#pragma once

#include <memory>

#include <citylab/CityLab.h>

namespace team07 {

// The headquarters headquarters on the first floor of the North Tower. Works in office coordinates:
// the floor is y = 0 at the tower axis and +z faces the plaza.
class Headquarters {
public:
    Headquarters();
    ~Headquarters();

    void init(citylab::Context& ctx, const glm::vec3& origin);
    void reset();
    void onKey(int key);
    void update(const citylab::Frame& frame);
    void draw(const citylab::Frame& frame) const;

private:
    struct State;
    std::unique_ptr<State> state_;
};

}  // namespace team07
