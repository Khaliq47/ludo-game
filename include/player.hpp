#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <iostream>
#include <string>
#include "interfaces.hpp"
#include "exceptions.hpp"
#include "token.hpp"
#include "types.hpp"

class Player : public Printable, public Serializable {
protected:
    std::string name;
    int colour;
    Token tokens[TOKENS_PER_PLAYER];
    int finishedCount;

public:
    Player(const std::string& name, int colour);
    virtual ~Player();                                 // virtual destructor

    virtual int chooseToken(int roll) const = 0;       // index 0..3, or -1 if none can move
    virtual std::string getTypeName() const = 0;       // "Human", "Bot", "Assisted" ...
    virtual bool isBot() const;                        // default false
    virtual int hint(int roll) const;                  // default -1 (no hint)

    Token& operator[](int i);                          // throws InvalidInputException if i not 0..3
    const Token& operator[](int i) const;

    bool hasWon() const;
    void tokenFinished();
    bool canMove(int index, int roll) const;
    bool canMoveAny(int roll) const;

    std::string getName() const;
    int getColour() const;
    int getFinishedCount() const;
    std::string getColourName() const;

    void print(std::ostream& out) const override;
    void save(std::ostream& out) const override;
    void load(std::istream& in) override;

    friend std::ostream& operator<<(std::ostream& out, const Player& p);
};

#endif
