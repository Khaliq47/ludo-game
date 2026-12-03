#include "bot_player.hpp"


BotPlayer::BotPlayer(const std::string& name, int colour)
    : Player(name, colour) {}

int BotPlayer::chooseToken(int roll) const {
    // a token still in the yard comes out first, if this roll allows it
    for (int i = 0; i < TOKENS_PER_PLAYER; i++)
        if (tokens[i].getState() == TokenState::HOME && canMove(i, roll)) return i;
    for (int i = 0; i < TOKENS_PER_PLAYER; i++)
        if (canMove(i, roll)) return i;
    return -1;
}

std::string BotPlayer::getTypeName() const {
    return "Bot";
}

bool BotPlayer::isBot() const {
    return true;
}

AggressiveBot::AggressiveBot(const std::string& name, int colour)
    : Player(name, colour), BotPlayer(name, colour) {}

int AggressiveBot::chooseToken(int roll) const {
    int best = -1, bestSteps = -1;
    for (int i = 0; i < TOKENS_PER_PLAYER; i++) {
        if (canMove(i, roll) && tokens[i].getSteps() > bestSteps) {
            best = i;
            bestSteps = tokens[i].getSteps();
        }
    }
    return best;
}

std::string AggressiveBot::getTypeName() const {
    return "Aggressive bot";
}

BalancedBot::BalancedBot(const std::string& name, int colour)
    : Player(name, colour), BotPlayer(name, colour) {}

int BalancedBot::chooseToken(int roll) const {
    int best = -1, bestSteps = FINISH_STEP + 1;
    for (int i = 0; i < TOKENS_PER_PLAYER; i++) {
        if (canMove(i, roll) && tokens[i].getSteps() < bestSteps) {
            best = i;
            bestSteps = tokens[i].getSteps();
        }
    }
    return best;
}

std::string BalancedBot::getTypeName() const {
    return "Balanced bot";
}
