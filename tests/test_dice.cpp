#include <cstdlib>
#include <iostream>
#include <memory>
#include <sstream>
#include "dice.hpp"
using namespace std;

static int fails = 0;
static void check(bool ok, const char* msg) {
    cout << (ok ? "PASS: " : "FAIL: ") << msg << "\n";
    if (!ok) ++fails;
}

int main() {
    srand(12345);                                          // same numbers on every run

    FairDice fair;
    bool inRange = true;
    int faceCount[7] = {0};
    for (int i = 0; i < 6000; i++) {
        int r = fair.roll();
        if (r < 1 || r > 6) inRange = false; else faceCount[r]++;
    }
    check(inRange, "FairDice always returns 1..6");
    bool allFaces = true;
    for (int f = 1; f <= 6; f++) if (faceCount[f] < 800 || faceCount[f] > 1200) allFaces = false;
    check(allFaces, "every face of FairDice comes up about 1000 times in 6000 rolls");

    LoadedDice loaded;
    int fairSixes = faceCount[6], loadedSixes = 0;
    bool loadedRange = true;
    for (int i = 0; i < 6000; i++) {
        int r = loaded.roll();
        if (r < 1 || r > 6) loadedRange = false;
        if (r == 6) loadedSixes++;
    }
    check(loadedRange, "LoadedDice always returns 1..6");
    check(loadedSixes > fairSixes + 500, "LoadedDice gives clearly more 6s than FairDice");

    int bonus = fair.roll(10);
    check(bonus >= 11 && bonus <= 16, "FairDice::roll(bonus) works (using Dice::roll)");
    check(loaded.roll(1) >= 2, "LoadedDice::roll(bonus) works too");

    unique_ptr<Dice> d1 = make_unique<FairDice>();
    unique_ptr<Dice> d2 = make_unique<LoadedDice>();
    check(d1->getTypeName() == "Fair dice" && d2->getTypeName() == "Loaded dice",
          "getTypeName() depends on the real class (virtual call)");
    int sixes = 0;
    for (int i = 0; i < 3000; i++) if (d2->roll() == 6) sixes++;
    check(sixes > 1000, "roll() through a Dice pointer rolls the loaded dice");

    int last = d1->roll();
    check(d1->getLastRoll() == last, "getLastRoll() remembers the last roll");
    ostringstream text;
    text << *d1;
    check(text.str() == "Fair dice: " + to_string(last), "operator<< prints the type and the last roll");

    FairDice d20(20);
    bool wide = true;
    for (int i = 0; i < 2000; i++) { int r = d20.roll(); if (r < 1 || r > 20) wide = false; }
    check(wide, "FairDice(20) rolls 1..20");
    FairDice bad(1);                                       // fewer than 2 sides: falls back to 6
    bool backTo6 = true;
    for (int i = 0; i < 500; i++) if (bad.roll() > 6) backTo6 = false;
    check(backTo6, "an invalid number of sides falls back to a normal die");

    return fails == 0 ? 0 : 1;
}
