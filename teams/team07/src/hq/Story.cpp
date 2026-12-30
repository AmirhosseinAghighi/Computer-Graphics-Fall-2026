#include "hq/Story.h"

#include <algorithm>

namespace team07::hq {
namespace {

constexpr float kBuildTime = 24, kWarningTime = 7, kPatience = 48, kEndingTime = 19;

void run(float& timer, float dt, float limit) {
    if (timer < 0) return;
    timer += dt;
    if (timer > limit) timer = -1;
}

}  // namespace

V deskPoint(int id, V local) {
    const Seat s = seat(id);
    const float side = s.yaw == 0 ? 1.f : -1.f;
    return {s.desk.x + side * local.x, kDeskY + local.y, s.desk.y + side * local.z};
}

const std::array<SpotPlace, static_cast<size_t>(Spot::Count)>& spotPlaces() {
    static const std::array<SpotPlace, static_cast<size_t>(Spot::Count)> places{{
        {Spot::Kiosk, {kKiosk.center.x, 1.06f, kKiosk.center.z}, {kKiosk.center.x, 1.40f, kKiosk.center.z - .05f}, 1.9f, Room::Floor},
        {Spot::Anton, deskPoint(0, {.10f, .36f, -.16f}), deskPoint(0, {-.02f, .86f, -.12f}), 1.75f, Room::Floor},
        {Spot::Drive, {-5.36f, .76f, -6.40f}, {-5.36f, .93f, -6.40f}, 1.9f, Room::Richard},
        {Spot::Chess, deskPoint(0, {-.50f, .03f, .15f}), deskPoint(0, {-.50f, .24f, .15f}), 1.7f, Room::Floor},
        {Spot::Argue, deskPoint(1, {.50f, .32f, -.08f}), deskPoint(1, {.42f, .70f, -.06f}), 1.75f, Room::Floor},
        {Spot::Espresso, {7.30f, 1.20f, 4.44f}, {7.12f, 1.62f, 4.44f}, 1.9f, Room::Floor},
        {Spot::SeeFood, deskPoint(5, {.20f, .16f, -.02f}), deskPoint(5, {.20f, .42f, -.02f}), 1.75f, Room::Floor},
        {Spot::Ball, {.52f, .85f, 5.92f}, {.52f, 1.06f, 5.92f}, 1.7f, Room::Floor},
        {Spot::Slides, {kPresenter.center.x, 1.62f, kPresenter.center.z}, {4.55f, 1.18f, kPresenter.center.z + .10f}, 3.6f, Room::Conference},
        {Spot::Lamp, {-4.95f, 1.12f, -6.24f}, {-4.90f, 1.36f, -6.22f}, 1.8f, Room::Richard},
        {Spot::Relic, {kDisplayCase.center.x, .55f, kDisplayCase.center.z}, {-7.18f, 1.22f, kDisplayCase.center.z}, 1.7f, Room::Floor},
        {Spot::Gong, {kGong.x, .85f, kGong.y}, {kGong.x + .05f, 1.36f, kGong.y}, 1.9f, Room::Floor},
    }};
    return places;
}

bool Story::available(Spot spot) const {
    switch (spot) {
        case Spot::Kiosk: return act == Act::Idle || (rogue() && carriesDrive);
        case Spot::Anton: return act == Act::Idle ? thinking < 0 : rogue();
        case Spot::Drive: return (rogue() || act == Act::Warning) && !carriesDrive;
        case Spot::Chess: return chess < 0 && !rogue();
        case Spot::Argue: return argue < 0 && !running();
        case Spot::Espresso: return coffee < 0;
        case Spot::SeeFood: return seefood < 0;
        case Spot::Ball: return ball < 0;
        case Spot::Relic: return relic < 0;
        case Spot::Gong: return gong < 0;
        default: return true;
    }
}

void Story::update(float dt, V eye, V forward) {
    run(coffee, dt, 34);
    run(argue, dt, 26);
    run(seefood, dt, 7);
    run(ball, dt, 4.2f);
    run(gong, dt, 6);
    run(relic, dt, 24);
    run(chess, dt, 3.6f);
    run(thinking, dt, 15);
    if (running()) sinceStart += dt;
    clock += dt;
    switch (act) {
        case Act::Building: if (clock > kBuildTime) enter(Act::Warning); break;
        case Act::Warning: if (clock > kWarningTime) enter(Act::Anton); break;
        case Act::Anton: if (clock > kPatience) enter(Act::Burgers); break;
        case Act::Killed:
        case Act::Restored:
        case Act::Burgers:
            ending = act;
            if (clock > kEndingTime) {
                enter(Act::Idle);
                sinceStart = 0;
                carriesDrive = false;
            }
            break;
        default: break;
    }

    // Offer the thing the visitor is looking at, if it is within reach and in the same room.
    offer_ = nullptr;
    if (eye.y < .9f || eye.y > 2.9f) return;
    const Room room = roomAt(eye);
    float best = .55f;
    for (const SpotPlace& p : spotPlaces()) {
        if (p.room != room || !available(p.spot)) continue;
        const V to = p.at - eye;
        if (glm::length(glm::vec2{to.x, to.z}) > p.reach) continue;
        const float facing = glm::dot(glm::normalize(to), forward);
        if (facing > best) best = facing, offer_ = &p;
    }
}

void Story::press() {
    if (!offer_) return;
    switch (offer_->spot) {
        case Spot::Kiosk:
            if (act == Act::Idle) enter(Act::Building), sinceStart = 0, ending = Act::Idle;
            else enter(Act::Restored);
            break;
        case Spot::Anton:
            if (rogue()) enter(Act::Killed);
            else thinking = 0;
            break;
        case Spot::Drive: carriesDrive = true; break;
        case Spot::Chess:
            chess = 0;
            chessMoves = chessMoves + 2 > static_cast<int>(kChessGame.size()) ? 2 : chessMoves + 2;
            break;
        case Spot::Argue: argue = 0; break;
        case Spot::Espresso: coffee = 0; break;
        case Spot::SeeFood: seefood = 0, subject = 1 - subject; break;
        case Spot::Ball: ball = 0, ++ballThrows; break;
        case Spot::Slides: slide = (slide + 1) % 4; break;
        case Spot::Lamp: lampOn = !lampOn; break;
        case Spot::Relic: relic = 0; break;
        case Spot::Gong: gong = 0; break;
        default: break;
    }
    offer_ = nullptr;
}

float Story::progress() const {
    if (act == Act::Idle) return 0;
    if (act == Act::Building) {
        const float t = clock / kBuildTime;
        return .97f * (t * t * (3 - 2 * t)) + .015f * std::sin(t * 22) * t * (1 - t);  // stalls and hurries like real ones
    }
    if (act == Act::Warning) return .97f;
    if (act == Act::Anton) return .97f + .02f * std::min(1.f, clock / kPatience);
    return act == Act::Restored ? 1.f : .99f;
}

float Story::score() const {
    const float built = 2.89f + 2.31f * std::min(1.f, progress() / .8f);
    if (act == Act::Anton) return 5.2f * std::exp(clock * .16f);
    if (act == Act::Killed) return std::max(0.f, 5.2f - clock * 3);
    if (act == Act::Restored) return 5.2f;
    if (act == Act::Burgers) return 4000;
    return running() ? built : 5.2f;
}

}  // namespace team07::hq
