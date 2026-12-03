#include "human_player.hpp"
#include "utils.hpp"

HumanPlayer::HumanPlayer(const std::string& name, int colour)
    : Player(name, colour) {}

int HumanPlayer::chooseToken(int roll) const {
    return humanChoice(*this, roll);       // the console prompt lives in utils
}

std::string HumanPlayer::getTypeName() const {
    return "Human";
}
