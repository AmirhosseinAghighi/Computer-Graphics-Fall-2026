#pragma once

#include <array>

#include "hq/Layout.h"

namespace team07::hq {

// Everything a visitor can set in motion. One key (F) does whatever the nearest prompt offers.
enum class Spot { Kiosk, Anton, Drive, Chess, Argue, Espresso, SeeFood, Ball, Slides, Lamp, Relic, Gong, Count };

// The acts of THE LAST BUILD.
enum class Act { Idle, Building, Warning, Anton, Killed, Restored, Burgers };

struct SpotPlace {
    Spot spot;
    V at;        // what the visitor looks at
    V prompt;    // where the key cap floats
    float reach;
    Room room;
};
const std::array<SpotPlace, static_cast<size_t>(Spot::Count)>& spotPlaces();

struct ChessMove {
    int piece;  // index into the live pieces
    glm::vec2 from, to;
};

// A point on somebody's desk, in office coordinates; `local` is relative to the sitter.
V deskPoint(int seatId, V local);

class Story {
public:
    void reset() { *this = Story{}; }
    void update(float dt, V feetToEye, V forward);
    void press();

    Act act = Act::Idle;
    float clock = 0;       // seconds in the current act
    float sinceStart = 0;  // seconds since the build began
    bool carriesDrive = false;
    Act ending = Act::Idle;  // how the last run finished; its leftovers stay until the next one

    // -1 while idle, otherwise seconds since the interaction began.
    float coffee = -1, argue = -1, seefood = -1, ball = -1, gong = -1, relic = -1, chess = -1, thinking = -1;
    int chessMoves = 0, slide = 0, ballThrows = 0, subject = 0;
    bool lampOn = true;

    float progress() const;  // of the build, 0..1
    float score() const;     // Weissman
    bool running() const { return act != Act::Idle; }
    bool rogue() const { return act == Act::Anton; }
    // How far the wave of build screens has travelled from the kiosk, in metres.
    float wave() const { return running() ? sinceStart * 2.1f : 0; }
    const SpotPlace* offer() const { return offer_; }

private:
    void enter(Act next) { act = next, clock = 0; }
    bool available(Spot spot) const;
    const SpotPlace* offer_ = nullptr;
};

inline constexpr std::array<ChessMove, 6> kChessGame{{
    {0, {5, 2}, {6, 4}}, {1, {5, 5}, {3, 3}}, {2, {3, 1}, {3, 3}}, {3, {5, 7}, {5, 4}}, {0, {6, 4}, {4, 5}}, {3, {5, 4}, {5, 1}},
}};

}  // namespace team07::hq
