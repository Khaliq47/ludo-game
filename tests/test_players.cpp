// Tests for the Player hierarchy: abstract Player, HumanPlayer, BotPlayer and its two
// children, and the diamond AssistedPlayer.
#include <iostream>
#include <memory>
#include <sstream>
#include <vector>
#include "assisted_player.hpp"
#include "bot_player.hpp"
#include "exceptions.hpp"
#include "human_player.hpp"
#include "player.hpp"
using namespace std;

static int fails = 0;
static void check(bool ok, const char* msg) {
    cout << (ok ? "PASS: " : "FAIL: ") << msg << "\n";
    if (!ok) ++fails;
}

// Fixed position used by several tests:
//   token 0: on the track, 10 steps   token 1: on the track, 30 steps
//   tokens 2 and 3: still in the yard
static void arrange(Player& p) {
    p[0].leaveHome();  p[0].move(10);
    p[1].leaveHome();  p[1].move(30);
}

// Runs a human prompt with scripted keyboard input, hiding what it prints.
template <typename Function>
static auto withInput(const string& input, Function f) -> decltype(f()) {
    istringstream in(input);
    ostringstream out;
    streambuf* oldIn = cin.rdbuf(in.rdbuf());
    streambuf* oldOut = cout.rdbuf(out.rdbuf());
    auto result = f();
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    return result;
}

int main() {
    // ---------- bots choose by their own rule ----------
    {
        BotPlayer bot("Bot", RED);
        AggressiveBot aggressive("Agg", RED);
        BalancedBot balanced("Bal", RED);
        arrange(bot); arrange(aggressive); arrange(balanced);

        // roll 3: only the two tokens on the track can move
        check(bot.chooseToken(3) == 0, "BotPlayer takes the first movable token");
        check(aggressive.chooseToken(3) == 1, "AggressiveBot takes the furthest-ahead token");
        check(balanced.chooseToken(3) == 0, "BalancedBot takes the rearmost token");

        // roll 6: tokens in the yard can come out too
        check(bot.chooseToken(6) == 2, "BotPlayer prefers a token in the yard on a 6");
        check(aggressive.chooseToken(6) == 1, "AggressiveBot still prefers the furthest token on a 6");
        check(balanced.chooseToken(6) == 2, "BalancedBot brings a yard token out on a 6");
    }
    {
        AggressiveBot idle("Idle", GREEN);                // all four tokens in the yard
        check(idle.chooseToken(3) == -1, "a bot with no legal move returns -1");
    }

    // ---------- polymorphism through base pointers ----------
    {
        vector<unique_ptr<Player>> players;
        players.push_back(make_unique<HumanPlayer>("H", RED));
        players.push_back(make_unique<BotPlayer>("B", GREEN));
        players.push_back(make_unique<AggressiveBot>("A", YELLOW));
        players.push_back(make_unique<BalancedBot>("L", BLUE));
        players.push_back(make_unique<AssistedPlayer>("S", RED));

        const char* expected[] = {"Human", "Bot", "Aggressive bot", "Balanced bot", "Assisted"};
        bool names = true;
        for (size_t i = 0; i < players.size(); i++)
            if (players[i]->getTypeName() != expected[i]) names = false;
        check(names, "getTypeName() is chosen by the real class (virtual call)");

        const bool bots[] = {false, true, true, true, false};
        bool flags = true;
        for (size_t i = 0; i < players.size(); i++)
            if (players[i]->isBot() != bots[i]) flags = false;
        check(flags, "isBot(): true for bots, false for Human and Assisted");

        arrange(*players[2]); arrange(*players[3]);
        check(players[2]->chooseToken(3) == 1 && players[3]->chooseToken(3) == 0,
              "chooseToken() through Player pointers uses each bot's own rule");
    }

    // ---------- dynamic_cast ----------
    {
        AggressiveBot bot("A", RED);
        HumanPlayer human("H", GREEN);
        AssistedPlayer assisted("S", YELLOW);
        Player* pb = &bot;
        Player* ph = &human;
        Player* pa = &assisted;
        check(dynamic_cast<BotPlayer*>(pb) != nullptr, "dynamic_cast<BotPlayer*>: non-null for an AggressiveBot");
        check(dynamic_cast<BotPlayer*>(ph) == nullptr, "dynamic_cast<BotPlayer*>: null for a HumanPlayer");
        check(dynamic_cast<AssistedPlayer*>(pa) != nullptr, "dynamic_cast<AssistedPlayer*> finds the assisted player");
        check(dynamic_cast<HumanPlayer*>(pa) != nullptr && dynamic_cast<BotPlayer*>(pa) != nullptr,
              "an AssistedPlayer is both a HumanPlayer and a BotPlayer");
    }

    // ---------- the diamond ----------
    {
        AssistedPlayer a("Diamond", BLUE);
        HumanPlayer* viaHuman = &a;
        BotPlayer* viaBot = &a;
        check(static_cast<Player*>(viaHuman) == static_cast<Player*>(viaBot),
              "diamond: both parents share ONE Player (virtual base)");
        check(a.getName() == "Diamond" && a.getColour() == BLUE,
              "the most derived class initialised the shared Player");

        arrange(a);
        check(a.hint(3) == 0 && a.hint(6) == 2, "hint() is the bot's suggestion");
        check(a.hint(3) == a.BotPlayer::chooseToken(3), "hint() equals BotPlayer::chooseToken()");
        check(!a.isBot(), "an AssistedPlayer is not a bot (a human still decides)");

        HumanPlayer h("H", RED);
        check(h.hint(3) == -1, "players without assistance give no hint");
    }

    // ---------- the human prompt (scripted keyboard) ----------
    {
        HumanPlayer h("Hana", RED);
        arrange(h);                                       // tokens 1 and 2 (numbers) can move with a 3
        // "9" is out of range, "abc" is not a number, "3" cannot move, "2" is fine
        int pick = withInput("9\nabc\n3\n2\n", [&]() { return h.chooseToken(3); });
        check(pick == 1, "human prompt rejects bad input and returns the chosen token (0-based)");

        HumanPlayer none("None", RED);
        int nothing = withInput("", [&]() { return none.chooseToken(3); });
        check(nothing == -1, "human prompt returns -1 without asking when nothing can move");

        AssistedPlayer s("Sam", RED);
        arrange(s);
        ostringstream shown;
        istringstream in("1\n");
        streambuf* oldIn = cin.rdbuf(in.rdbuf());
        streambuf* oldOut = cout.rdbuf(shown.rdbuf());
        int chosen = s.chooseToken(3);
        cin.rdbuf(oldIn);
        cout.rdbuf(oldOut);
        check(shown.str().find("Hint: the computer suggests token 1") != string::npos,
              "AssistedPlayer prints the bot's suggestion first");
        check(chosen == 0, "AssistedPlayer then lets the human decide");
    }

    // ---------- operator[] throws ----------
    {
        HumanPlayer p("P", RED);
        bool low = false, high = false, constHigh = false;
        try { p[-1]; } catch (const InvalidInputException&) { low = true; }
        try { p[4]; } catch (const InvalidInputException&) { high = true; }
        const HumanPlayer& cp = p;
        try { cp[7]; } catch (const LudoException&) { constHigh = true; }
        check(low && high, "operator[] throws InvalidInputException outside 0..3");
        check(constHigh, "the const operator[] throws too (caught as LudoException)");
        check(p[3].getId() == 4, "operator[] still works for 0..3");
    }

    // ---------- finishing, print ----------
    {
        HumanPlayer p("Win", RED);
        for (int i = 0; i < 4; i++) p.tokenFinished();
        p.tokenFinished();                                // one too many is ignored
        check(p.hasWon() && p.getFinishedCount() == 4, "four finished tokens win the game");

        ostringstream o;
        o << p;
        check(o.str().find("RED (Win)") != string::npos, "operator<< prints the colour and the name");
    }

    // ---------- save / load ----------
    {
        AggressiveBot original("Ann Marie", YELLOW);      // a name with a space
        arrange(original);
        original.tokenFinished();

        stringstream file;
        original.save(file);
        AggressiveBot copy("?", RED);
        copy.load(file);
        check(copy.getName() == "Ann Marie" && copy.getColour() == YELLOW && copy.getFinishedCount() == 1,
              "save/load keeps the name, colour and finished count");
        bool same = true;
        for (int i = 0; i < 4; i++) if (!(copy[i] == original[i])) same = false;
        check(same, "save/load keeps every token state");

        stringstream damaged("Bob\n9 0\n");               // colour 9 does not exist
        AggressiveBot target("Keep", GREEN);
        bool threw = false;
        try { target.load(damaged); } catch (const FileException&) { threw = true; }
        check(threw && target.getName() == "Keep", "a damaged file throws FileException and changes nothing");

        stringstream truncated("Bob\n1 0\n1 1 0 0 0 0\n");   // only one token line
        threw = false;
        try { target.load(truncated); } catch (const LudoException&) { threw = true; }
        check(threw, "a truncated file throws");
    }

    // ---------- virtual destructor ----------
    {
        ostringstream sink;
        streambuf* oldOut = cout.rdbuf(sink.rdbuf());
        {
            unique_ptr<Player> p = make_unique<AssistedPlayer>("Dtor", RED);
        }
        cout.rdbuf(oldOut);
        check(sink.str().find("Dtor destroyed") != string::npos,
              "deleting through a Player pointer runs the destructor (virtual ~Player)");
    }

    return fails == 0 ? 0 : 1;
}
