// Tests for the GUI board layout. Needs only the SFML headers (no SFML libraries).
// Build: g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_layout.cpp src/ui/layout.cpp src/token.cpp src/position.cpp -o test_layout
#include <cmath>
#include <iostream>
#include <set>
#include <utility>
#include "exceptions.hpp"
#include "token.hpp"
#include "ui/layout.hpp"

static int fails = 0;
static void check(bool ok, const char* msg) {
    std::cout << (ok ? "PASS: " : "FAIL: ") << msg << "\n";
    if (!ok) ++fails;
}
static bool near(sf::Vector2f a, sf::Vector2f b) {
    return std::fabs(a.x - b.x) < 0.01f && std::fabs(a.y - b.y) < 0.01f;
}

int main() {
    BoardLayout lay({0.f, 0.f}, 1.f);       // cell size 1: pixel = grid units

    // 52 distinct track squares
    std::set<std::pair<int, int>> seen;
    for (int i = 0; i < TRACK_LENGTH; i++) {
        sf::Vector2f p = lay.trackGrid(i);
        seen.insert({static_cast<int>(p.x), static_cast<int>(p.y)});
    }
    check(seen.size() == 52, "52 distinct track cells");

    // every cell touches the next one (including 51 -> 0); the only diagonal steps are
    // the four inner corners of the cross (cells 4->5, 17->18, 30->31, 43->44)
    bool touching = true;
    int diagonals = 0;
    for (int i = 0; i < TRACK_LENGTH; i++) {
        sf::Vector2f a = lay.trackGrid(i), b = lay.trackGrid((i + 1) % TRACK_LENGTH);
        float dx = std::fabs(a.x - b.x), dy = std::fabs(a.y - b.y);
        bool straight = (std::fabs(dx - 1.f) < 0.01f && dy < 0.01f) || (dx < 0.01f && std::fabs(dy - 1.f) < 0.01f);
        bool diagonal = std::fabs(dx - 1.f) < 0.01f && std::fabs(dy - 1.f) < 0.01f;
        if (!straight && !diagonal) touching = false;
        if (diagonal) diagonals++;
    }
    check(touching, "consecutive track cells touch each other (a closed loop)");
    check(diagonals == 4, "exactly four diagonal steps (the inner corners of the cross)");

    // start cells
    check(near(lay.trackGrid(0),  {1.5f, 6.5f}),  "cell 0 (Red start) is column 1, row 6");
    check(near(lay.trackGrid(13), {8.5f, 1.5f}),  "cell 13 (Green start) is column 8, row 1");
    check(near(lay.trackGrid(26), {13.5f, 8.5f}), "cell 26 (Yellow start) is column 13, row 8");
    check(near(lay.trackGrid(39), {6.5f, 13.5f}), "cell 39 (Blue start) is column 6, row 13");

    // the star cells of the core Board (8, 21, 34, 47) are the usual Ludo star squares
    check(near(lay.trackGrid(8),  {6.5f, 2.5f}),  "star cell 8 is column 6, row 2");
    check(near(lay.trackGrid(21), {12.5f, 6.5f}), "star cell 21 is column 12, row 6");

    // no track cell sits inside the centre 3x3 block or on a home column
    bool clear = true;
    for (int i = 0; i < TRACK_LENGTH; i++) {
        sf::Vector2f p = lay.trackGrid(i);
        if (p.x > 6.f && p.x < 9.f && p.y > 6.f && p.y < 9.f) clear = false;
        for (int c = 0; c < 4; c++)
            for (int s = 0; s < 5; s++)
                if (near(p, lay.homeSlot(c, s))) clear = false;
    }
    check(clear, "track cells do not overlap the centre or any home column");

    // home columns: 5 squares in a line, then the final slot in the centre block
    check(near(lay.homeSlot(RED, 0), {1.5f, 7.5f}) && near(lay.homeSlot(RED, 4), {5.5f, 7.5f}),
          "Red home column runs along row 7");
    check(near(lay.homeSlot(GREEN, 0), {7.5f, 1.5f}) && near(lay.homeSlot(GREEN, 4), {7.5f, 5.5f}),
          "Green home column runs down column 7");
    check(near(lay.homeSlot(YELLOW, 0), {13.5f, 7.5f}) && near(lay.homeSlot(YELLOW, 4), {9.5f, 7.5f}),
          "Yellow home column runs left along row 7");
    check(near(lay.homeSlot(BLUE, 0), {7.5f, 13.5f}) && near(lay.homeSlot(BLUE, 4), {7.5f, 9.5f}),
          "Blue home column runs up column 7");
    bool inCentre = true;
    for (int c = 0; c < 4; c++) {
        sf::Vector2f f = lay.homeSlot(c, 5);
        if (f.x < 6.f || f.x > 9.f || f.y < 6.f || f.y > 9.f) inCentre = false;
    }
    check(inCentre, "the final home slot of every colour is inside the centre block");

    // yards: 4 distinct slots per colour, each in its own corner
    check(lay.yardSlot(RED, 0).x < 6.f && lay.yardSlot(RED, 0).y < 6.f, "Red yard is top-left");
    check(lay.yardSlot(GREEN, 0).x > 9.f && lay.yardSlot(GREEN, 0).y < 6.f, "Green yard is top-right");
    check(lay.yardSlot(YELLOW, 0).x > 9.f && lay.yardSlot(YELLOW, 0).y > 9.f, "Yellow yard is bottom-right");
    check(lay.yardSlot(BLUE, 0).x < 6.f && lay.yardSlot(BLUE, 0).y > 9.f, "Blue yard is bottom-left");
    std::set<std::pair<int, int>> yardSeen;
    for (int c = 0; c < 4; c++)
        for (int s = 0; s < 4; s++)
            yardSeen.insert({static_cast<int>(lay.yardSlot(c, s).x * 10), static_cast<int>(lay.yardSlot(c, s).y * 10)});
    check(yardSeen.size() == 16, "16 distinct yard slots");
    bool readingOrder = true;
    for (int c = 0; c < 4; c++) {
        if (!(near({lay.yardSlot(c, 0).y, 0.f}, {lay.yardSlot(c, 1).y, 0.f}) && lay.yardSlot(c, 0).x < lay.yardSlot(c, 1).x &&
              near({lay.yardSlot(c, 2).y, 0.f}, {lay.yardSlot(c, 3).y, 0.f}) && lay.yardSlot(c, 2).x < lay.yardSlot(c, 3).x &&
              lay.yardSlot(c, 0).y < lay.yardSlot(c, 2).y)) readingOrder = false;
    }
    check(readingOrder, "tokens 1 2 / 3 4 sit in reading order in every yard");

    // pixel scaling and origin
    BoardLayout big({100.f, 50.f}, 40.f);
    check(near(big.trackCell(0), {100.f + 1.5f * 40.f, 50.f + 6.5f * 40.f}), "origin and cell size are applied");
    check(near(big.centre(), {400.f, 350.f}), "centre is the middle of the grid");

    // tokenPosition follows the Token state
    Token t(1, GREEN);
    check(near(lay.tokenPosition(t), lay.yardSlot(GREEN, 0)), "a HOME token is drawn in its yard slot");
    t.leaveHome();
    check(near(lay.tokenPosition(t), lay.trackCell(13)), "a token that just left home is on its start cell");
    t.move(10);
    check(near(lay.tokenPosition(t), lay.trackCell(23)), "a moved token follows the track");
    t.move(41);       // 51 steps in total: the last track cell
    check(near(lay.tokenPosition(t), lay.trackCell(12)), "step 51 is the last track cell (cell 12 for Green)");
    t.move(1);        // step 52: first home-column slot
    check(t.isInHomeColumn() && near(lay.tokenPosition(t), lay.homeSlot(GREEN, 0)),
          "step 52 is home-column slot 0");
    t.move(5);        // step 57: finished
    check(t.getState() == TokenState::FINISHED && near(lay.tokenPosition(t), lay.homeSlot(GREEN, 5)),
          "a finished token is drawn in the final home slot");

    // bad indices throw
    bool threw = false;
    try { lay.trackCell(52); } catch (const InvalidInputException&) { threw = true; }
    check(threw, "trackCell(52) throws InvalidInputException");
    threw = false;
    try { lay.homeSlot(0, 6); } catch (const InvalidInputException&) { threw = true; }
    check(threw, "homeSlot(0, 6) throws InvalidInputException");

    return fails == 0 ? 0 : 1;
}
