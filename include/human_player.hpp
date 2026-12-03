#ifndef HUMAN_PLAYER_HPP
#define HUMAN_PLAYER_HPP

#include "player.hpp"

class HumanPlayer : virtual public Player {
public:
    HumanPlayer(const std::string& name, int colour);
    int chooseToken(int roll) const override;          // asks on the console
    std::string getTypeName() const override;          // "Human"
};

#endif
