#include "Headquarters.h"

#include <algorithm>
#include <cmath>

#include "hq/Layout.h"
#include "hq/Renderer.h"

namespace team07 {

using namespace hq;

struct Headquarters::State {
    std::unique_ptr<Renderer> renderer;
    Story story;
    glm::vec3 origin{0.f};
    glm::vec3 forward{0, 0, -1}, right{1, 0, 0}, up{0, 1, 0};  // read from the modelview while drawing; update() has no camera direction

    View view(const glm::vec3& camera) const {
        const glm::vec3 eye = camera - origin;
        const float aside = std::max(std::abs(eye.x), std::abs(eye.z));
        View v{eye, forward, right, up, View::Far, glm::length(eye)};
        if (aside < 8 && eye.y > .35f && eye.y < kCeiling + .1f) v.where = View::Inside;
        else if (aside < 8 && eye.y > -3.3f && eye.y < 6.6f) v.where = View::Stairwell;
        return v;
    }
};

Headquarters::Headquarters() : state_(std::make_unique<State>()) {}
Headquarters::~Headquarters() = default;

void Headquarters::init(citylab::Context& ctx, const glm::vec3& origin) {
    state_->origin = origin;
    state_->renderer = std::make_unique<Renderer>(ctx);
    for (const Block& box : colliders()) addBlockCollider(ctx, origin, box);
}

void Headquarters::reset() { state_->story.reset(); }

void Headquarters::onKey(int key) {
    if (key == 'f') state_->story.press();
}

void Headquarters::update(const citylab::Frame& frame) {
    state_->story.update(frame.dt, frame.cameraPosition - state_->origin, state_->forward);
}

// Called with the tower's floor at the modelview origin.
void Headquarters::draw(const citylab::Frame& frame) const {
    GLfloat m[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, m);
    state_->forward = glm::normalize(glm::vec3{-m[2], -m[6], -m[10]});
    state_->right = glm::normalize(glm::vec3{m[0], m[4], m[8]});
    state_->up = glm::normalize(glm::vec3{m[1], m[5], m[9]});
    const float time = static_cast<float>(frame.time);
    const Mood mood = moodFor(frame.daylight, frame.timeOfDay, time, state_->story);
    state_->renderer->draw(state_->view(frame.cameraPosition), state_->story, mood, frame.sunDirection, frame.daylight,
                           {time, frame.timeOfDay, frame.day, frame.cameraPosition - state_->origin});
}

}  // namespace team07
