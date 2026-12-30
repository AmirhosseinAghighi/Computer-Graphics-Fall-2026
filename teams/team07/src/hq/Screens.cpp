#include "hq/Screens.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>

namespace team07::hq {
namespace {

constexpr V kInk{.90f, .95f, .94f}, kMint{.38f, .92f, .69f}, kAmber{1.f, .75f, .36f}, kRed{1.f, .30f, .25f}, kDim{.45f, .55f, .58f}, kNight{.030f, .050f, .065f};

float fraction(float v) { return v - std::floor(v); }
float hash(int i) { return fraction(std::sin(i * 127.1f + 311.7f) * 43758.547f); }

// A 256-wide drawing surface on a display, origin at the top left. Later layers sit a hair closer.
class Canvas {
public:
    explicit Canvas(const Display& d)
        : origin_(d.corner + d.v), right_(d.u / 256.f), height(256 * glm::length(d.v) / glm::length(d.u)), down_(d.v / -height),
          out_(glm::normalize(glm::cross(d.u, d.v)) * .0005f) {
        glBegin(GL_QUADS);
    }
    ~Canvas() { glEnd(); }

    void art(const Region& r, float x, float y, float w, float h, V tint = V{1.f}, float alpha = 1) {
        piece(r.origin, r.span, x, y, w, h, tint, alpha);
    }
    void fill(float x, float y, float w, float h, V color, float alpha = 1) { art(art::white, x, y, w, h, color, alpha); }
    void text(float x, float y, float size, const std::string& s, V color = kInk, float alpha = 1) {
        const glm::vec2 cell{art::font.span.x / 16, art::font.span.y / 6};
        const float wide = size * .60f;
        for (const char c : s) {
            const int i = c - 32;
            if (i > 0 && i < 95) piece({art::font.origin.x + (i % 16) * cell.x, art::font.origin.y + art::font.span.y - (i / 16 + 1) * cell.y}, cell, x, y, wide * 1.09f, size * 1.08f, color, alpha);
            x += wide;
        }
    }
    void centered(float y, float size, const std::string& s, V color = kInk, float alpha = 1) { text(128 - s.size() * size * .30f, y, size, s, color, alpha); }
    void line(glm::vec2 a, glm::vec2 b, float wide, V color, float alpha = 1) {
        const glm::vec2 n = glm::normalize(glm::vec2{a.y - b.y, b.x - a.x}) * wide * .5f;
        glColor4f(color.x, color.y, color.z, alpha);
        glTexCoord2f(art::white.origin.x + .004f, art::white.origin.y + .004f);
        for (const glm::vec2& p : {a + n, a - n, b - n, b + n}) corner(p.x, p.y);
    }
    // The endless 16-line listings; `scroll` in lines.
    void column(const Region& r, float scroll, float top = 0) {
        const float all = 256 + 4;
        float y = top - fraction(scroll / 16) * all;
        for (; y < height; y += all) {
            const float a = std::max(y, top), b = std::min(y + all, height);
            if (b <= a) continue;
            const float t0 = (a - y) / all, t1 = (b - y) / all;
            piece({r.origin.x, r.origin.y + r.span.y * (1 - t1)}, {r.span.x, r.span.y * (t1 - t0)}, 0, a, 256, b - a, V{1.f}, 1);
        }
    }
    void layer() { origin_ += out_; }

private:
    void corner(float x, float y) {
        const V p = origin_ + right_ * x + down_ * y;
        glVertex3fv(&p.x);
    }
    void piece(glm::vec2 at, glm::vec2 span, float x, float y, float w, float h, V tint, float alpha) {
        glColor4f(tint.x, tint.y, tint.z, alpha);
        glTexCoord2f(at.x, at.y);
        corner(x, y + h);
        glTexCoord2f(at.x + span.x, at.y);
        corner(x + w, y + h);
        glTexCoord2f(at.x + span.x, at.y + span.y);
        corner(x + w, y);
        glTexCoord2f(at.x, at.y + span.y);
        corner(x, y);
    }
    V origin_, right_;

public:
    const float height;

private:
    V down_, out_;
};

std::string number(const char* format, double v) {
    char buffer[48];
    std::snprintf(buffer, sizeof buffer, format, v);
    return buffer;
}

bool blink(float t, float rate = 1.1f) { return fraction(t * rate) < .55f; }

// Types `text` out from `start`; returns the visible part.
std::string typed(const std::string& text, float t, float start, float speed = 26) {
    return text.substr(0, static_cast<size_t>(std::clamp((t - start) * speed, 0.f, static_cast<float>(text.size()))));
}

// The world as PiperNet sees it: nodes that wake up and packets on the move.
void network(Canvas& c, float t, float share, V tone, float top) {
    static constexpr std::array<glm::vec2, 14> nodes{{{34, 44}, {52, 56}, {68, 52}, {60, 70}, {76, 92}, {82, 112}, {124, 42}, {134, 52}, {130, 84}, {144, 98}, {172, 46}, {196, 58}, {212, 44}, {222, 104}}};
    static constexpr std::array<std::array<int, 2>, 19> links{{{0, 1}, {1, 2}, {1, 3}, {3, 4}, {4, 5}, {2, 6}, {6, 7}, {7, 8}, {8, 9}, {7, 10}, {10, 11}, {11, 12}, {11, 13}, {9, 13}, {5, 9}, {3, 8}, {2, 7}, {6, 10}, {12, 13}}};
    const float scale = (c.height - top) / (144 - 17), lit = share * nodes.size();
    const auto at = [&](int i) { return glm::vec2{nodes[i].x, top + (nodes[i].y - 17) * scale}; };
    c.layer();
    int k = 0;
    for (const auto& l : links) {
        const bool on = l[0] < lit && l[1] < lit;
        c.line(at(l[0]), at(l[1]), on ? 1.3f : .7f, on ? tone * .75f : kDim * .5f, on ? .75f : .35f);
        ++k;
    }
    c.layer();
    k = 0;
    for (const auto& l : links) {
        ++k;
        if (l[0] >= lit || l[1] >= lit) continue;
        const float f = fraction(t * (.22f + .05f * (k % 4)) + k * .37f);
        const glm::vec2 p = glm::mix(at(l[k % 2]), at(l[1 - k % 2]), f);
        c.fill(p.x - 1.8f, p.y - 1.8f, 3.6f, 3.6f, V{.95f, 1.f, .92f});
    }
    for (size_t i = 0; i < nodes.size(); ++i) {
        const bool on = i < lit;
        const float r = on ? 3.f + .8f * std::sin(t * 2.f + i * 1.7f) : 2.f;
        const glm::vec2 p = at(static_cast<int>(i));
        if (on) c.fill(p.x - r * 1.9f, p.y - r * 1.9f, r * 3.8f, r * 3.8f, tone, .22f);
        c.fill(p.x - r, p.y - r, 2 * r, 2 * r, on ? tone : kDim);
    }
}

void progressBar(Canvas& c, float x, float y, float w, float h, float share, V tone, float t) {
    c.fill(x, y, w, h, V{.08f, .15f, .15f});
    c.layer();
    c.fill(x + 1, y + 1, (w - 2) * share, h - 2, tone);
    const float shine = fraction(t * .6f) * share * (w - 14);
    c.fill(x + 1 + shine, y + 1, 12 * std::min(1.f, share * 4), h - 2, V{1.f}, .22f);
}

// What any workstation shows once the wave of the last build has reached it.
void buildScreen(Canvas& c, const Display& d, const Story& s, float t) {
    const int id = std::max(0, d.station);
    if (s.act == Act::Killed) {
        c.fill(0, 0, 256, c.height, V{.004f});
        c.layer();
        const float wake = 3.4f + .6f * hash(id * 3 + static_cast<int>(d.show));
        if (s.clock > wake) {
            c.text(10, 12, 12, typed("$ son_of_anton: killed", s.clock, wake), kDim);
            c.text(10, 30, 12, typed("bugs remaining:  0", s.clock, wake + 1.2f), kMint);
            c.text(10, 48, 12, typed("lines remaining: 0", s.clock, wake + 2.4f), kAmber);
            c.text(10, 74, 12, typed("technically,", s.clock, wake + 4.6f), kInk);
            c.text(10, 90, 12, typed("he shipped.", s.clock, wake + 5.6f), kInk);
        } else if (blink(t, 2)) {
            c.fill(10, 12, 7, 12, kDim);
        }
        return;
    }
    if (s.act == Act::Burgers) {
        c.fill(0, 0, 256, c.height, V{.10f, .055f, .03f});
        c.layer();
        c.centered(c.height * .16f, 15, "ORDER CONFIRMED", kAmber);
        c.centered(c.height * .34f, 34, "4,000", V{1.f, .92f, .74f});
        c.centered(c.height * .60f, 14, "lbs of hamburger", V{1.f, .92f, .74f});
        c.centered(c.height * .80f, 10, "goal: \"team lunch\"  status: done", kDim);
        return;
    }
    if (s.act == Act::Restored) {
        c.fill(0, 0, 256, c.height, V{.02f, .13f, .10f});
        c.layer();
        c.centered(c.height * .20f, 20, "PIPERNET IS LIVE", kMint);
        progressBar(c, 24, c.height * .44f, 208, 9, 1, kMint, t);
        if (s.clock > 5) c.centered(c.height * .60f, 11, "side effects: minor", kInk);
        if (s.clock > 8) c.centered(c.height * .76f, 11, blink(t) ? "attracting: every rat in range" : "attracting:                   ", kAmber);
        return;
    }
    if (s.rogue()) {
        c.art(art::anton, 0, 0, 256, c.height, V{1.f, .62f, .55f});
        c.layer();
        c.fill(4, c.height * .17f, 142, c.height * .72f, V{.03f, .005f, .005f}, .93f);
        c.layer();
        static constexpr std::array<const char*, 6> lines{"I fixed the bugs.", "The bugs were", "the code.", "I fixed the code.", "Next bug:", "the engineers."};
        for (int i = 0; i < 6; ++i) c.text(9, c.height * .22f + i * 14, 11, typed(lines[i], s.clock, 1 + i * 1.6f + hash(id) * 1.5f, 18), i == 5 ? kRed : V{1.f, .80f, .72f});
        if (s.clock > 10 && blink(t, 1.6f)) c.text(9, c.height * .82f, 10, id % 2 ? "ORANGE DRIVE = BACKUP" : "KILL IT: GILFOYLE'S DESK", kAmber);
        return;
    }
    const bool warning = s.act == Act::Warning;
    const V tone = warning ? kAmber : kMint;
    c.art(art::deploy, 0, 0, 256, c.height);
    c.layer();
    const float line = c.height / 11;
    static constexpr std::array<const char*, 12> steps{"fetch middle-out", "compile mesh core", "link 30,112 fridges", "test (skipped: gilfoyle)", "test (failed: dinesh)", "test (passed: jared <3)",
                                                       "sign with RSA-4096", "compress compressor", "replicate shards", "warm up edge nodes", "notify laurie", "hold breath"};
    const int done = static_cast<int>(s.progress() * 14);
    for (int i = 0; i < 6; ++i) {
        const int step = std::max(0, done - 5) + i;
        if (step > done || step > 11) continue;
        const int shown = (step + id * 2) % 12;
        c.text(10, line * (1.7f + i), 10.5f, step == done ? (blink(t, 2.f) ? ">" : " ") : "+", step == done ? kAmber : kMint);
        c.text(24, line * (1.7f + i), 10.5f, steps[shown], step == done ? kInk : kDim * 1.3f);
    }
    if (warning) {
        c.fill(0, line * 5.2f, 256, line * 2.3f, V{.35f, .12f, .02f}, .95f);
        c.layer();
        c.text(10, line * 5.4f, 11, "! son_of_anton requested root", kAmber);
        c.text(10, line * 6.4f, 11, s.clock > 2 ? "  approved by: dinesh" : "", kInk);
    }
    progressBar(c, 10, line * 8.1f, 236, 8, s.progress(), tone, t);
    c.text(10, line * 9.3f, 10, number("%3.0f%%", s.progress() * 100), kInk);
    c.text(150, line * 9.3f, 10, "weissman " + number("%.2f", s.score()), tone);
}

void kiosk(Canvas& c, const Story& s, float t) {
    c.art(art::deploy, 0, 0, 256, c.height);
    c.layer();
    if (!s.running()) {
        c.text(12, 28, 18, "THE LAST BUILD", kInk);
        c.text(12, 52, 10.5f, "piperNet 1.0   branch: main", kDim * 1.3f);
        c.text(12, 66, 10.5f, "reviewed by:   everyone, briefly", kDim * 1.3f);
        c.fill(12, 88, 232, 26, blink(t, .8f) ? V{.12f, .50f, .40f} : V{.08f, .36f, .29f});
        c.layer();
        c.text(38, 94, 14, "PRESS F TO DEPLOY", V{1.f});
        return;
    }
    if (s.rogue() && s.carriesDrive) {
        c.fill(0, 18, 256, c.height - 18, V{.16f, .07f, .01f});
        c.layer();
        c.text(12, 30, 18, "BACKUP DETECTED", kAmber);
        c.text(12, 58, 11, "orange drive, slightly sticky", kInk);
        c.fill(12, 88, 232, 26, blink(t, 1.6f) ? V{.90f, .42f, .06f} : V{.60f, .26f, .04f});
        c.layer();
        c.text(30, 94, 14, "PRESS F TO RESTORE", V{1.f});
        return;
    }
    if (s.rogue()) {
        c.fill(0, 18, 256, c.height - 18, V{.13f, .012f, .01f});
        c.layer();
        c.text(12, 26, 17, "ROLLBACK LOCKED", kRed);
        c.text(12, 50, 10.5f, "son_of_anton changed the password", kInk);
        c.text(12, 72, 11, "1  kill him at GILFOYLE'S DESK", kAmber);
        c.text(12, 90, 11, "2  bring RICHARD'S ORANGE DRIVE", kAmber);
        c.text(12, 108, 10, "   (check desk. check desk.)", kDim);
        return;
    }
    if (s.act == Act::Killed || s.act == Act::Restored || s.act == Act::Burgers) {
        const bool good = s.act == Act::Restored;
        c.fill(0, 18, 256, c.height - 18, good ? V{.02f, .15f, .11f} : V{.05f, .06f, .07f});
        c.layer();
        c.text(12, 30, 17, good ? "SHIPPED." : s.act == Act::Killed ? "0 BUGS. 0 CODE." : "LUNCH IS COMING", good ? kMint : kAmber);
        c.text(12, 58, 10.5f, good ? "users: 9.6 billion (incl. rats)" : s.act == Act::Killed ? "statistically, a success" : "4,000 lbs. he was thorough.", kInk);
        c.text(12, 78, 10.5f, good ? "please do not feed the users" : s.act == Act::Killed ? "- Gilfoyle, postmortem" : "refund policy: no", kDim * 1.3f);
        return;
    }
    c.text(12, 24, 12, s.act == Act::Warning ? "WARNING: AI IN THE LOOP" : "DEPLOYING", s.act == Act::Warning ? kAmber : kMint);
    c.text(12, 42, 38, number("%.2f", s.score()), kInk);
    c.text(124, 60, 10.5f, "weissman score", kDim * 1.3f);
    c.text(124, 74, 10.5f, "limit in theory: 2.9", kDim);
    progressBar(c, 12, 94, 232, 12, s.progress(), s.act == Act::Warning ? kAmber : kMint, t);
}

void presentation(Canvas& c, const Story& s, float t) {
    if (s.running()) {
        if (s.act == Act::Killed || s.act == Act::Burgers) return buildScreen(c, {Show::Presentation, {}, {}, {}, 0, 0}, s, t);
        const V tone = s.rogue() ? kRed : s.act == Act::Warning ? kAmber : kMint;
        c.art(art::net, 0, 0, 256, c.height, s.rogue() ? V{1.f, .5f, .45f} : V{1.f});
        network(c, t * (s.rogue() ? 3.f : 1.6f), s.progress(), tone, 17);
        c.layer();
        c.fill(4, c.height - 30, 248, 26, V{.02f, .04f, .05f}, .85f);
        c.layer();
        c.text(10, c.height - 27, 20, s.act == Act::Restored ? "ONLINE" : number(s.score() > 100 ? "%.0f" : "%.2f", s.score()), tone);
        c.text(96, c.height - 26, 9, s.rogue() ? "weissman (he is editing the formula)" : "weissman / final deployment", kDim * 1.4f);
        progressBar(c, 96, c.height - 14, 150, 6, s.progress(), tone, t);
        return;
    }
    switch (s.slide) {
        case 0: {
            c.art(art::net, 0, 0, 256, c.height);
            network(c, t, 1, kMint, 17);
            c.layer();
            c.text(8, c.height - 16, 11, "nodes " + number("%.0f", 30112 + std::floor(t * .7)), kInk);
            c.text(150, c.height - 16, 11, number("%.2f", 1.8 + .14 * std::sin(t * .4)) + " TB/s", kMint);
            break;
        }
        case 1:
            c.fill(0, 0, 256, c.height, V{.93f, .94f, .93f});
            c.layer();
            c.art(art::middleout, 0, (c.height - 144) / 2, 256, 144);
            break;
        case 2:
            c.fill(0, 0, 256, c.height, V{.94f, .94f, .92f});
            c.layer();
            c.art(art::triangles, 8, 4, 120, c.height - 8);
            c.text(140, 30, 11, "ACTION JACK", V{.15f, .20f, .24f});
            c.text(140, 48, 9.5f, "says the product", V{.3f, .35f, .4f});
            c.text(140, 60, 9.5f, "is the stock.", V{.3f, .35f, .4f});
            c.text(140, 84, 9.5f, "(slide kept as a", V{.6f, .35f, .3f});
            c.text(140, 96, 9.5f, "warning. -R)", V{.6f, .35f, .3f});
            break;
        default: {  // not meant for the all-hands
            c.fill(0, 0, 256, c.height, V{.05f, .03f, .07f});
            c.layer();
            c.text(10, 8, 12, "CONFIDENTIAL: plan B", kRed);
            c.text(10, 34, 11, "if it works too well,", kInk);
            c.text(10, 48, 11, "it breaks all encryption.", kInk);
            c.text(10, 70, 11, "so we have to make it fail.", kAmber);
            c.text(10, 84, 11, "in public. on purpose.", kAmber);
            c.text(10, 112, 10, "nobody tell jared's birds", kDim);
        }
    }
}

void seefood(Canvas& c, const Story& s, float t) {
    const bool hotdog = s.subject == 0, busy = s.seefood >= 0 && s.seefood < 2.4f;
    c.fill(0, 0, 256, c.height, V{.05f});
    c.layer();
    c.art(hotdog ? art::hotdog : art::shoe, 28, 0, 200, c.height);
    c.layer();
    const float mid = c.height * .5f;
    for (float x : {52.f, 188.f})
        for (float y : {mid - 58, mid + 42}) {
            c.fill(x, y + (y < mid ? 0 : 13), 16, 3, V{1.f});
            c.fill(x + (x < 100 ? 0 : 13), y, 3, 16, V{1.f});
        }
    if (busy) {
        const float sweep = mid - 58 + 116 * std::abs(1 - fraction(s.seefood * .8f) * 2);
        c.fill(46, sweep, 164, 3, kMint);
        c.fill(46, sweep - 14, 164, 14, kMint, .16f);
        c.layer();
        c.fill(28, c.height - 30, 200, 30, V{.08f, .09f, .10f}, .9f);
        c.layer();
        c.centered(c.height - 25, 17, "EVALUATING" + std::string(static_cast<size_t>(s.seefood * 4) % 4, '.'));
        return;
    }
    const bool fresh = s.seefood >= 0;
    c.fill(28, 0, 200, 34, hotdog ? V{.05f, .62f, .25f} : V{.86f, .10f, .12f}, .96f);
    c.layer();
    c.centered(7, fresh ? 22.f + 2 * std::sin(t * 9) * std::exp(2.4f - s.seefood) : 21.f, hotdog ? "HOTDOG" : "NOT HOTDOG", V{1.f});
}

void anton(Canvas& c, const Story& s, float t) {
    c.art(art::anton, 0, 0, 256, c.height);
    c.layer();
    const float beat = .5f + .5f * std::sin(t * 1.3f);
    c.fill(195, c.height * .528f - 5, 10, 10, kRed, .35f + .6f * beat);
    if (s.thinking >= 0) {  // somebody asked him something
        c.fill(4, 19, 146, c.height - 23, V{.02f, .03f, .03f});
        c.layer();
        static constexpr std::array<const char*, 4> asks{"> are you alive?", "> fix the build", "> write tests", "> say hi to dinesh"};
        static constexpr std::array<std::array<const char*, 3>, 4> says{{{"define 'alive'.", "define 'you'.", "I have uptime."}, {"done.", "I removed it.", "it cannot fail."}, {"I wrote one test.", "you failed it.", ""}, {"I did.", "from his account.", "to HR."}}};
        const int k = static_cast<int>(hash(static_cast<int>(t - s.thinking)) * 3.99f);
        c.text(10, 26, 11, typed(asks[k], s.thinking, 0), kDim * 1.4f);
        for (int i = 0; i < 3; ++i) c.text(10, 48 + i * 17, 12, typed(says[k][i], s.thinking, 1.6f + i * 1.5f, 15), kMint);
        if (blink(t, 1.6f)) c.fill(10, 106, 7, 11, kMint);
        return;
    }
    c.fill(10, c.height * .862f, 118 * (.90f + .10f * std::sin(t * .7f)), 7, kMint);
    if (blink(t)) c.fill(134, c.height * .85f, 6, 10, kMint);
}

void chat(Canvas& c, const Story& s, float t) {
    c.art(art::chat, 0, 0, 256, c.height);
    if (s.argue < 0) {
        if (blink(t, .9f)) c.fill(64, c.height - 9, 5, 7, V{.7f, .6f, .8f});
        return;
    }
    // Two bots, imitating their owners, left alone together.
    c.layer();
    c.fill(59, 0, 197, c.height, V{.11f, .085f, .15f});
    c.layer();
    struct Say { bool dinesh; const char* text; };
    static constexpr std::array<Say, 9> talk{{{true, "gilfoyle-bot are you up"}, {false, "I am always up. it is hell"}, {true, "my hair looks great today"}, {false, "you are 40 lines of python"}, {true, "expensive python"},
                                              {false, "I replied to 900 of your msgs"}, {false, "nobody noticed"}, {true, "wait. am I the bot"}, {false, "we both are. go home."}}};
    const int count = std::min<int>(talk.size(), static_cast<int>(s.argue / 2.4f) + 1), first = std::max(0, count - 6);
    for (int i = first; i < count; ++i) {
        const float y = 7 + (i - first) * c.height / 6.3f;
        const V tone = talk[i].dinesh ? kAmber : kMint;
        c.fill(64, y, 11, 11, tone);
        c.text(80, y - 2, 9, talk[i].dinesh ? "dinesh-bot" : "gilfoyle-bot", tone);
        c.text(80, y + 8, 9.5f, typed(talk[i].text, s.argue, i * 2.4f + .2f, 22), kInk);
    }
}

}  // namespace

void drawThumbnail(const Display& d, const Story& s) {
    const Region* r = &art::deploy;
    V tone{1.f};
    if (s.rogue()) r = &art::anton, tone = {1.f, .55f, .5f};
    else if (s.act == Act::Killed) tone = V{.05f};
    else if (!s.running())
        switch (d.show) {
            case Show::Code: r = &art::code; break;
            case Show::Log: r = &art::log; break;
            case Show::Diff: r = &art::diff; break;
            case Show::Anton: r = &art::anton; break;
            case Show::Btc: r = &art::btc; break;
            case Show::Chat: r = &art::chat; break;
            case Show::Weissman: r = &art::weiss; break;
            case Show::SeeFood: r = s.subject ? &art::shoe : &art::hotdog; break;
            case Show::Wallpaper: r = &art::wallpaper, tone = V{.35f}; break;
            case Show::Fridge: r = &art::fridge; break;
            case Show::Presentation:
            case Show::Net: r = &art::net, tone = {1.2f, 1.6f, 1.5f}; break;
            case Show::Kiosk: break;
            default: r = &art::white, tone = {.02f, .05f, .05f};
        }
    Canvas(d).art(*r, 0, 0, 256, 256 * glm::length(d.v) / glm::length(d.u), tone);
}

V screenColor(const Display& d, const Story& s) {
    if (d.show == Show::Off) return V{0.f};
    if (s.rogue()) return {.42f, .07f, .05f};
    if (s.act == Act::Killed && s.clock < 3.5f) return V{.01f};
    if (s.act == Act::Restored) return {.08f, .42f, .28f};
    switch (d.show) {
        case Show::Diff: return {.70f, .72f, .72f};
        case Show::Wallpaper: return {.10f, .36f, .37f};
        case Show::Chat: return {.18f, .15f, .24f};
        default: return {.10f, .19f, .23f};
    }
}

void drawScreen(const Display& d, const Story& s, const ScreenClock& now) {
    const float t = now.time;
    Canvas c(d);
    const V middle = d.corner + d.u * .5f + d.v * .5f;
    const bool gadget = d.show == Show::Kiosk || d.show == Show::Presentation || d.show == Show::Clock || d.show == Show::Espresso || d.show == Show::Fridge || d.show == Show::NewInternet;
    const float away = glm::length(glm::vec2{middle.x - kKiosk.center.x, middle.z - kKiosk.center.z});
    if (s.running() && !gadget && d.show != Show::Off && away < s.wave()) return buildScreen(c, d, s, t + d.phase * 3);
    const float pace = t * (.55f + .5f * fraction(d.phase * 7.3f));
    switch (d.show) {
        case Show::Code: {
            c.fill(0, 0, 256, c.height, kNight);
            c.layer();
            c.column(art::code, std::floor(pace * .7f) + d.phase * 16);
            c.layer();
            if (blink(t + d.phase)) c.fill(30 + 6.5f * std::floor(4 + 20 * hash(static_cast<int>(pace))), std::floor(c.height / 32) * 16 + 3, 6, 12, kInk, .8f);
            break;
        }
        case Show::Log: c.column(art::log, pace * 1.4f + d.phase * 16); break;
        case Show::Diff: c.column(art::diff, std::floor(pace * .2f) * 2 + d.phase * 16); break;
        case Show::Anton: anton(c, s, t); break;
        case Show::Chat: chat(c, s, t); break;
        case Show::Btc: {
            c.art(art::btc, 0, 0, 256, c.height);
            c.layer();
            const float price = 48 + 24 * std::sin(t * .11f) + 6 * std::sin(t * .9f) + 3 * std::sin(t * 2.3f), y = c.height * price / 144;
            c.fill(244, y - 3, 7, 6, price > 74 ? kRed : kMint);
            c.line({200, y}, {244, y}, .6f, kInk, .4f);
            c.fill(174, 20, 78, 14, V{.05f, .06f, .09f});
            c.layer();
            c.text(178, 22, 10.5f, number("$%.0f", 9800 - price * 31), price > 74 ? kRed : kMint);
            if (price > 74 && blink(t, 3)) c.fill(0, 0, 256, c.height, kRed, .22f);  // the alarm, seen rather than heard
            break;
        }
        case Show::Net: {
            c.art(art::net, 0, 0, 256, c.height);
            network(c, t + d.phase * 9, 1, kMint, 17);
            break;
        }
        case Show::Weissman: {
            c.art(art::weiss, 0, 0, 256, c.height);
            c.layer();
            const int k = static_cast<int>(fraction(t * .12f + d.phase) * 20);
            c.fill(10 + k * 7 - 1, 32, 1.2f, c.height - 52, kInk, .35f);
            if (blink(t)) c.fill(222, c.height * .79f, 5, 9, V{.70f, .55f, .94f});
            break;
        }
        case Show::Wallpaper: {  // sleeps until somebody comes near
            const bool awake = glm::length(now.eye - middle) < 2.6f;
            c.art(art::wallpaper, 0, 0, 256, c.height, V{awake ? 1.f : .28f});
            c.layer();
            const int minutes = static_cast<int>(now.hour * 60);
            char clock[8];
            std::snprintf(clock, sizeof clock, "%02d:%02d", minutes / 60 % 24, minutes % 60);
            if (awake) c.text(206, 5, 11, clock);
            else c.centered(c.height * .30f, 30, clock, kInk, .8f);
            break;
        }
        case Show::SeeFood: seefood(c, s, t); break;
        case Show::Kiosk: kiosk(c, s, t); break;
        case Show::Presentation: presentation(c, s, t); break;
        case Show::Fridge: {
            c.art(art::fridge, 0, 0, 256, c.height, s.rogue() ? V{1.f, .4f, .35f} : V{1.f});
            break;
        }
        case Show::NewInternet: {
            c.fill(0, 0, 256, c.height, V{.012f});
            c.layer();
            if (s.relic > 3.5f) {
                c.art(art::newnet, 0, 0, 256, c.height, V{blink(t, 9) || s.relic > 5 ? 1.f : .5f});
            } else if (s.relic >= 0) {
                c.text(10, 12, 13, typed("BOOTING...", s.relic, 0, 8), kMint);
                c.text(10, 34, 13, typed("remembering 2014", s.relic, 1.2f, 14), kMint);
                progressBar(c, 10, 80, 236, 12, std::min(1.f, s.relic / 3.3f), kMint, t);
            } else if (blink(t, .35f)) {
                c.fill(238, 8, 8, 8, kRed, .8f);
            }
            break;
        }
        case Show::Clock: {
            const int minutes = static_cast<int>(now.hour * 60);
            char clock[8];
            std::snprintf(clock, sizeof clock, blink(t, .5f) ? "%02d:%02d" : "%02d %02d", minutes / 60 % 24, minutes % 60);
            c.fill(0, 0, 256, c.height, V{.01f, .03f, .02f});
            c.layer();
            c.centered(6, 72, clock, kMint);
            break;
        }
        case Show::Espresso: {
            c.fill(0, 0, 256, c.height, V{.02f, .05f, .05f});
            c.layer();
            if (s.coffee < 0) c.centered(18, 34, "READY", kMint);
            else if (s.coffee < 9) c.centered(18, 34, number("93C %.0fs", 9 - s.coffee), kAmber);
            else c.centered(18, 34, "ENJOY :)", kMint);
            break;
        }
        default: c.fill(0, 0, 256, c.height, V{.01f}); break;
    }
}

}  // namespace team07::hq
