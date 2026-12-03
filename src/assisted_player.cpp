#include "assisted_player.hpp"

AssistedPlayer::AssistedPlayer(const std::string& name, int colour)
    : Player(name, colour), HumanPlayer(name, colour), BotPlayer(name, colour) {}

int AssistedPlayer::chooseToken(int roll) const {

    int suggestion = BotPlayer::chooseToken(roll);
    if (suggestion >= 0)
        std::cout << "Hint: the computer suggests token " << suggestion + 1 << ".\n";
    return HumanPlayer::chooseToken(roll);
}

int AssistedPlayer::hint(int roll) const {
    return BotPlayer::chooseToken(roll);
}

std::string AssistedPlayer::getTypeName() const {
    return "Assisted";
}

bool AssistedPlayer::isBot() const {
    return false;   
}
