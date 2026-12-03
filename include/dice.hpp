#ifndef DICE_HPP
#define DICE_HPP

#include <iostream>
#include <string>

class Dice {
protected:
    int sides;
    int lastRoll;

public:
    Dice();
    explicit Dice(int sides);
    virtual ~Dice();

    virtual int roll() = 0;                            // pure virtual
    int roll(int bonus);                               // from mid-sem: roll() + bonus
    virtual std::string getTypeName() const = 0;
    int getLastRoll() const;

    friend std::ostream& operator<<(std::ostream& out, const Dice& d);
};

class FairDice : public Dice {
public:
    FairDice();
    explicit FairDice(int sides);
    using Dice::roll;                                  // un-hide roll(int bonus)
    int roll() override;                               // uniform 1..sides
    std::string getTypeName() const override;          // "Fair dice"
};

class LoadedDice : public Dice {
public:
    LoadedDice();
    using Dice::roll;
    int roll() override;                               // about 1 in 3 rolls is forced to 6
    std::string getTypeName() const override;          // "Loaded dice"
};

#endif
