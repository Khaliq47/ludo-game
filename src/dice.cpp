#include "dice.hpp"
#include <cstdlib>
using namespace std;

Dice::Dice() : sides(6), lastRoll(0) {}

Dice::Dice(int sides) : sides(sides >= 2 ? sides : 6), lastRoll(0) {}

Dice::~Dice() {}

int Dice::roll(int bonus) {
    lastRoll = roll() + bonus;       // roll() is virtual: the right kind of dice rolls
    return lastRoll;
}

int Dice::getLastRoll() const {
    return lastRoll;
}

ostream& operator<<(ostream& out, const Dice& d) {
    out << d.getTypeName() << ": " << d.lastRoll;
    return out;
}

FairDice::FairDice() : Dice() {}

FairDice::FairDice(int sides) : Dice(sides) {}

int FairDice::roll() {
    lastRoll = rand() % sides + 1;
    return lastRoll;
}

string FairDice::getTypeName() const {
    return "Fair dice";
}

LoadedDice::LoadedDice() : Dice() {}

int LoadedDice::roll() {
    if (rand() % 3 == 0) {
        lastRoll = 6;                 // loaded: one roll in three is a 6
    } else {
        lastRoll = rand() % sides + 1;
    }
    return lastRoll;
}

string LoadedDice::getTypeName() const {
    return "Loaded dice";
}
