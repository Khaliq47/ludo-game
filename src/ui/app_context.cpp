#include "ui/app_context.hpp"

std::unique_ptr<Game> buildGame(const GameSetup& setup) {
    std::unique_ptr<Game> game = std::make_unique<Game>(setup.numPlayers);
    for (int i = 0; i < setup.numPlayers; i++) {
        std::string name = setup.names[i].empty() ? "Player " + std::to_string(i + 1) : setup.names[i];
        game->addPlayer(name, setup.types[i]);
    }
    game->setDice(setup.dice);
    game->setRules(setup.rules);
    return game;
}

std::string playerTypeName(PlayerType type) {
    switch (type) {
        case PlayerType::HUMAN:          return "Human";
        case PlayerType::BOT_AGGRESSIVE: return "Aggressive bot";
        case PlayerType::BOT_BALANCED:   return "Balanced bot";
        case PlayerType::ASSISTED:       return "Assisted (hints)";
    }
    return "Human";
}
