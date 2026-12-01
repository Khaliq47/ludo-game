#include "ui/game_screen.hpp"
#include "exceptions.hpp"
#include "ui/button.hpp"
#include "ui/panel.hpp"
#include "ui/shapes.hpp"
#include "ui/theme.hpp"

namespace {

const float BOT_PAUSE_AFTER_MOVE = 0.60f;
const float BOT_PAUSE_AFTER_ROLL = 0.35f;
const float OVER_PAUSE = 1.6f;

}

GameScreen::GameScreen(AppContext& context)
    : ctx(context), game(*context.game), layout({36.f, 64.f}, 40.f),
      tokens(nullptr), dice(nullptr), cards(nullptr), logView(nullptr),
      turnLabel(nullptr), statusLabel(nullptr), rulesLabel(nullptr),
      botTimer(0.8f), overTimer(0.f), noticeTimer(0.f), noticeIsError(false) {
    const sf::Font& regular = ctx.regular;
    const sf::Font& bold = ctx.bold;
    const int n = game.getNumPlayers();

    // right-hand column, stacked from the top; it adapts to 2 or 4 players
    const float colX = 668.f, colW = 316.f;
    const float cardsY = 56.f;
    const float diceY = cardsY + n * 58.f + 6.f;
    const float logY = diceY + 176.f;
    const float logH = 626.f - logY;
    const int logLines = static_cast<int>((logH - 22.f) / 19.f);

    widgets.push_back(std::make_unique<BoardView>(layout, game.getBoard()));

    auto tokenView = std::make_unique<TokenView>(layout, bold);
    tokens = tokenView.get();
    widgets.push_back(std::move(tokenView));

    // header: whose turn it is, and the rules in force (read from the static RuleSet::active())
    auto turn = std::make_unique<Label>(bold, "", 26, sf::Vector2f(70.f, 10.f), Theme::text);
    turnLabel = turn.get();
    widgets.push_back(std::move(turn));
    auto rules = std::make_unique<Label>(regular, "", Theme::smallSize, sf::Vector2f(984.f, 20.f),
                                         Theme::textDim, Align::RIGHT);
    rulesLabel = rules.get();
    widgets.push_back(std::move(rules));

    auto cardView = std::make_unique<PlayerCards>(regular, bold, sf::Vector2f(colX, cardsY), colW);
    cards = cardView.get();
    widgets.push_back(std::move(cardView));

    // dice panel
    widgets.push_back(std::make_unique<Panel>(sf::FloatRect({colX, diceY}, {colW, 140.f})));
    auto diceView = std::make_unique<DiceView>(bold, sf::Vector2f(colX + 24.f, diceY + 22.f), 96.f,
                                               sf::FloatRect({colX + 144.f, diceY + 40.f}, {148.f, 60.f}),
                                               onRoll, this);
    dice = diceView.get();
    widgets.push_back(std::move(diceView));

    auto status = std::make_unique<Label>(regular, "", 15, sf::Vector2f(colX + colW / 2.f, diceY + 150.f),
                                          Theme::textDim, Align::CENTER);
    statusLabel = status.get();
    widgets.push_back(std::move(status));

    // log panel
    widgets.push_back(std::make_unique<Panel>(sf::FloatRect({colX, logY}, {colW, logH})));
    auto log = std::make_unique<LogView>(regular, sf::Vector2f(colX + 16.f, logY + 12.f), logLines);
    logView = log.get();
    widgets.push_back(std::move(log));

    widgets.push_back(std::make_unique<Button>(bold, "Save", sf::FloatRect({colX, 640.f}, {150.f, 44.f}),
                                               onSave, this, ButtonStyle::SECONDARY));
    widgets.push_back(std::make_unique<Button>(bold, "Menu", sf::FloatRect({colX + 166.f, 640.f}, {150.f, 44.f}),
                                               onMenu, this, ButtonStyle::SECONDARY));

    if (game.getLastRoll() >= 1) dice->setValue(game.getLastRoll());   // a loaded game shows its last roll
    tokens->sync(game);
    cards->sync(game);
    logView->sync(game.getLog());
    refreshTexts();
}

bool GameScreen::isOver() const {
    return game.getPhase() == TurnPhase::GAME_OVER;
}

bool GameScreen::humanTurn() const {
    return !isOver() && !game.getPlayer(game.getCurrentPlayerIndex()).isBot();
}

bool GameScreen::canPickToken() const {
    return humanTurn() && game.getPhase() == TurnPhase::WAIT_MOVE && !dice->isRolling();
}

void GameScreen::setNotice(const std::string& text, bool error) {
    notice = text;
    noticeTimer = 3.5f;
    noticeIsError = error;
}

void GameScreen::doRoll() {
    try {
        int value = game.rollDice();
        dice->roll(value);
        botTimer = BOT_PAUSE_AFTER_ROLL;
    } catch (const LudoException& e) {
        setNotice(e.what(), true);
    }
}

void GameScreen::doMove(int tokenIndex) {
    try {
        MoveResult r = game.applyMove(tokenIndex);
        botTimer = BOT_PAUSE_AFTER_MOVE;
        if (r.captured > 0) setNotice("Captured! Back to the yard.", false);
        else if (r.tokenFinished) setNotice("A token reached home!", false);
        else if (r.extraTurn) setNotice("Extra turn!", false);
    } catch (const LudoException& e) {         // exceptions stop at the UI boundary
        setNotice(e.what(), true);
    }
}

void GameScreen::botAct() {
    try {
        if (game.getPhase() == TurnPhase::WAIT_ROLL) {
            doRoll();
        } else if (game.getPhase() == TurnPhase::WAIT_MOVE) {
            MoveResult r = game.autoMove();
            botTimer = BOT_PAUSE_AFTER_MOVE;
            if (r.captured > 0) setNotice("Captured! Back to the yard.", false);
        }
    } catch (const LudoException& e) {
        setNotice(e.what(), true);
        botTimer = 1.5f;
    }
}

void GameScreen::doSave() {
    try {
        game.save(SAVE_FILE_NAME);
        setNotice(std::string("Game saved to ") + SAVE_FILE_NAME, false);
    } catch (const LudoException& e) {
        setNotice(e.what(), true);
    }
}

void GameScreen::onRoll(void* self) {
    GameScreen* s = static_cast<GameScreen*>(self);
    if (s->humanTurn() && s->game.getPhase() == TurnPhase::WAIT_ROLL && !s->dice->isRolling()) {
        s->doRoll();
    }
}
void GameScreen::onSave(void* self) { static_cast<GameScreen*>(self)->doSave(); }
void GameScreen::onMenu(void* self) { static_cast<GameScreen*>(self)->requested = ScreenId::MENU; }

void GameScreen::handleEvent(const sf::Event& event) {
    for (auto& w : widgets) w->handleEvent(event);

    if (const auto* down = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (down->button == sf::Mouse::Button::Left && canPickToken()) {
            int index = tokens->hitTest(sf::Vector2f(static_cast<float>(down->position.x),
                                                     static_cast<float>(down->position.y)));
            if (index >= 0) doMove(index);
        }
    } else if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Space || key->code == sf::Keyboard::Key::Enter) {
            onRoll(this);
        } else if (canPickToken()) {
            int index = -1;
            switch (key->code) {
                case sf::Keyboard::Key::Num1: case sf::Keyboard::Key::Numpad1: index = 0; break;
                case sf::Keyboard::Key::Num2: case sf::Keyboard::Key::Numpad2: index = 1; break;
                case sf::Keyboard::Key::Num3: case sf::Keyboard::Key::Numpad3: index = 2; break;
                case sf::Keyboard::Key::Num4: case sf::Keyboard::Key::Numpad4: index = 3; break;
                default: break;
            }
            if (index >= 0) {
                std::vector<int> movable = game.getMovableTokens();
                for (int m : movable) if (m == index) doMove(index);
            }
        }
    }
}

void GameScreen::refreshTexts() {
    const int cur = game.getCurrentPlayerIndex();
    if (isOver()) {
        const Player& w = game.getPlayer(game.getWinnerIndex());
        turnLabel->setText(w.getName() + " wins!");
        turnLabel->setColour(Theme::goldLight);
    } else {
        const Player& p = game.getPlayer(cur);
        turnLabel->setText(p.getName() + "'s turn");
        turnLabel->setColour(Theme::text);
    }
    rulesLabel->setText(RuleSet::active().getName() + " rules");

    // the status line: a message if there is one, otherwise a hint about what to do
    if (noticeTimer > 0.f) {
        statusLabel->setText(notice.size() > 44 ? notice.substr(0, 42) + ".." : notice);
        statusLabel->setColour(noticeIsError ? sf::Color(255, 140, 120) : Theme::goldLight);
        return;
    }
    statusLabel->setColour(Theme::textDim);
    if (isOver())                                    statusLabel->setText("Game over");
    else if (dice->isRolling())                      statusLabel->setText("Rolling...");
    else if (humanTurn() && game.getPhase() == TurnPhase::WAIT_ROLL)
                                                     statusLabel->setText("Press ROLL (or Space)");
    else if (humanTurn())                            statusLabel->setText("Pick a glowing token (click or 1-4)");
    else                                             statusLabel->setText(game.getPlayer(cur).getName() + " is playing...");
}

void GameScreen::update(float dt) {
    for (auto& w : widgets) w->update(dt);
    if (noticeTimer > 0.f) noticeTimer -= dt;

    // roll button only when a human may roll
    dice->setRollEnabled(humanTurn() && game.getPhase() == TurnPhase::WAIT_ROLL && !dice->isRolling());

    // glowing tokens (and the assisted hint) only while a human is choosing
    tokens->sync(game);
    if (canPickToken()) {
        const int cur = game.getCurrentPlayerIndex();
        tokens->setMovable(game.getMovableTokens(), cur);
        tokens->setHint(game.getPlayer(cur).hint(game.getLastRoll()));
    } else {
        tokens->clearMovable();
        tokens->setHint(-1);
    }
    cards->sync(game);
    logView->sync(game.getLog());

    // the computer plays by itself, with pauses so people can follow
    if (!isOver() && !humanTurn() && !dice->isRolling()) {
        botTimer -= dt;
        if (botTimer <= 0.f) botAct();
    }

    if (isOver()) {
        overTimer += dt;
        if (overTimer > OVER_PAUSE) requested = ScreenId::OVER;
    }
    refreshTexts();
}

void GameScreen::draw(sf::RenderWindow& window) const {
    Theme::drawBackground(window);

    // a colour dot beside the "whose turn" text
    const int shown = isOver() ? game.getWinnerIndex() : game.getCurrentPlayerIndex();
    sf::Color c = Theme::playerColour(game.getPlayer(shown).getColour());
    drawDisc(window, {46.f, 30.f}, 14.f, Theme::lerp(c, sf::Color::Black, 0.4f));
    drawDisc(window, {46.f, 30.f}, 11.5f, c);
    drawDisc(window, {42.f, 26.f}, 3.5f, sf::Color(255, 255, 255, 130));

    for (const auto& w : widgets) w->draw(window);
}
