#ifndef BOT_PLAYER_HPP
#define BOT_PLAYER_HPP

#include "player.hpp"

class BotPlayer : virtual public Player {
public:
    BotPlayer(const std::string& name, int colour);
    int chooseToken(int roll) const override;          // first movable token (yard first)
    std::string getTypeName() const override;          // "Bot"
    bool isBot() const override;                       // true
};

// multilevel inheritance: Player -> BotPlayer -> AggressiveBot / BalancedBot
class AggressiveBot : public BotPlayer {
public:
    AggressiveBot(const std::string& name, int colour);
    int chooseToken(int roll) const override;          // furthest-ahead movable token
    std::string getTypeName() const override;          // "Aggressive bot"
};

class BalancedBot : public BotPlayer {
public:
    BalancedBot(const std::string& name, int colour);
    int chooseToken(int roll) const override;          // rearmost movable token
    std::string getTypeName() const override;          // "Balanced bot"
};

#endif
