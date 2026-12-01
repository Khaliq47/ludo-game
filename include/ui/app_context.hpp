#ifndef UI_APP_CONTEXT_HPP
#define UI_APP_CONTEXT_HPP

#include <memory>
#include <string>
#include <SFML/Graphics.hpp>
#include "game.hpp"
#include "scoreboard.hpp"

inline constexpr const char* SAVE_FILE_NAME  = "ludo_save.txt";   // same file as the console game
inline constexpr const char* SCORE_FILE_NAME = "scores.txt";

// What the menu collects: used to build a game, and again for "Play again".
struct GameSetup {
    int numPlayers = 2;
    std::string names[4] = {"Player 1", "Player 2", "Player 3", "Player 4"};
    PlayerType types[4] = {PlayerType::HUMAN, PlayerType::BOT_AGGRESSIVE,
                           PlayerType::HUMAN, PlayerType::BOT_BALANCED};
    DiceType dice = DiceType::FAIR;
    RuleType rules = RuleType::CLASSIC;
};

// Everything the screens share. App owns one and hands every screen a reference.
struct AppContext {
    sf::Font regular;
    sf::Font bold;
    std::unique_ptr<Game> game;          // the game being played (CONCEPT: smart pointer)
    GameSetup setup;
    ScoreBoard scores;
};

std::unique_ptr<Game> buildGame(const GameSetup& setup);   // throws LudoException on bad input
std::string playerTypeName(PlayerType type);

#endif
