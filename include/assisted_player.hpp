#ifndef ASSISTED_PLAYER_HPP
#define ASSISTED_PLAYER_HPP

#include "human_player.hpp"
#include "bot_player.hpp"


class AssistedPlayer : public HumanPlayer, public BotPlayer {
public:
    AssistedPlayer(const std::string& name, int colour);
    int chooseToken(int roll) const override;          // must override: two parents define it
    int hint(int roll) const override;                 // BotPlayer's suggestion
    std::string getTypeName() const override;          // "Assisted"
    bool isBot() const override;                       // false: a human still decides
};

#endif
