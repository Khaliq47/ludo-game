#include <iostream>
#include "board.hpp"
#include "player.hpp"
#include "human_player.hpp"
#include "token.hpp"
#include "exceptions.hpp"
using namespace std;

static void check(bool ok, const char* msg) {
    cout << (ok ? "PASS: " : "FAIL: ") << msg << "\n";
}

int main() {
    Board board;

    // safe cells
    check(board.isSafe(0) && board.isSafe(8), "start and star cells are safe");
    check(!board.isSafe(5), "cell 5 is not safe");
    check(!board.isSafe(99) && !board.isSafe(-1), "out-of-range cells are not safe");
    check(board.getStartCell(YELLOW) == 26, "yellow starts at 26");
    check(board.getStartCell(7) == -1, "invalid colour gives -1");

    // cascading
    board.markSafe(5).markSafe(6);
    check(board.isSafe(5) && board.isSafe(6), "markSafe cascades");
    cout << board << "\n";

    // markSafe throws on a bad cell (set<int> + exceptions)
    bool thrown = false;
    try { board.markSafe(52); }
    catch (const InvalidInputException& e) { thrown = true; cout << "caught: " << e.what() << "\n"; }
    check(thrown, "markSafe(52) throws InvalidInputException");
    thrown = false;
    try { board.markSafe(-1); }
    catch (const LudoException&) { thrown = true; }
    check(thrown, "markSafe(-1) throws (caught as base LudoException)");
    check(!board.isSafe(52), "bad cell was not added");

    // a set holds no duplicates
    board.markSafe(8).markSafe(8);
    check(board.isSafe(8), "marking a cell twice is harmless");

    // players are polymorphic (Player is abstract), so the Board gets an array of pointers
    HumanPlayer red("A", RED), yellow("B", YELLOW);
    Player* players[2] = { &red, &yellow };

    // capture on a normal cell
    red[0].leaveHome();
    red[0].move(10);                         // red at cell 10
    yellow[0].leaveHome();
    yellow[0].move(36);                      // yellow: (26+36)%52 = 10
    int n = board.checkCapture(yellow[0], players, 2);
    check(n == 1, "yellow captures red on cell 10");
    check(red[0].getState() == TokenState::HOME, "captured token is back home");

    // no capture on a safe cell
    red[1].leaveHome();
    red[1].move(8);                          // red at cell 8 (safe)
    yellow[1].leaveHome();
    yellow[1].move(34);                      // yellow: (26+34)%52 = 8
    n = board.checkCapture(yellow[1], players, 2);
    check(n == 0, "no capture on safe cell");
    check(red[1].getState() == TokenState::ACTIVE, "token on safe cell survives");

    // own tokens are never captured
    red[2].leaveHome();
    red[2].move(20);
    red[3].leaveHome();
    red[3].move(20);
    n = board.checkCapture(red[3], players, 2);
    check(n == 0, "own colour is not captured");

    // display accepts the same array of pointers (just make sure it runs)
    const Player* const* shown = players;
    board.display(shown, 2);

    return 0;
}