#ifndef UI_GAME_SCREEN_HPP
#define UI_GAME_SCREEN_HPP

#include <memory>
#include <string>
#include <vector>
#include "ui/app_context.hpp"
#include "ui/board_view.hpp"
#include "ui/dice_view.hpp"
#include "ui/label.hpp"
#include "ui/layout.hpp"
#include "ui/log_view.hpp"
#include "ui/player_cards.hpp"
#include "ui/screen.hpp"
#include "ui/token_view.hpp"

// The game itself. It only talks to Game (rollDice, getMovableTokens, applyMove,
// autoMove, getPlayer, ...) and contains no game rules.
class GameScreen : public Screen {
private:
    AppContext& ctx;
    Game& game;
    BoardLayout layout;
    std::vector<std::unique_ptr<Widget>> widgets;     // drawn in this order

    // handles to widgets owned by `widgets`
    TokenView* tokens;
    DiceView* dice;
    PlayerCards* cards;
    LogView* logView;
    Label* turnLabel;
    Label* statusLabel;
    Label* rulesLabel;

    float botTimer;            // pause before the computer acts (so people can follow)
    float overTimer;           // short pause on the final position before the result screen
    std::string notice;        // a message that replaces the hint for a few seconds
    float noticeTimer;
    bool noticeIsError;

    bool isOver() const;
    bool humanTurn() const;
    bool canPickToken() const;
    void setNotice(const std::string& text, bool error);
    void doRoll();
    void doMove(int tokenIndex);
    void botAct();
    void doSave();
    void refreshTexts();

    static void onRoll(void* self);
    static void onSave(void* self);
    static void onMenu(void* self);

public:
    explicit GameScreen(AppContext& context);

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) const override;
};

#endif
