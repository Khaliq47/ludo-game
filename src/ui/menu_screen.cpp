#include "ui/menu_screen.hpp"
#include "exceptions.hpp"
#include "ui/droplets.hpp"
#include "ui/panel.hpp"
#include "ui/shapes.hpp"
#include "ui/theme.hpp"

namespace {

const float ROW_TOP = 224.f;
const float ROW_STEP = 56.f;

}

MenuScreen::MenuScreen(AppContext& context)
    : ctx(context), playersButton{nullptr, nullptr}, diceButton(nullptr), rulesButton(nullptr),
      noticeLabel(nullptr) {
    const sf::Font& regular = ctx.regular;
    const sf::Font& bold = ctx.bold;

    // callbacks get a Hook: which screen, and which row/option
    for (int i = 0; i < 12; i++) hooks[i] = Hook{this, i};

    // background condensation, title, subtitle
    widgets.push_back(std::make_unique<Droplets>(
        sf::FloatRect({0.f, 0.f}, {1000.f, 700.f}), 90, 8, 5));

    auto title = std::make_unique<Label>(bold, "LUDO ARENA", Theme::titleSize,
                                         sf::Vector2f(500.f, 16.f), Theme::goldLight, Align::CENTER);
    title->setShadow();
    widgets.push_back(std::move(title));
    widgets.push_back(std::make_unique<Label>(regular, "Roll the dice. Race your tokens home.",
                      Theme::bodySize - 2, sf::Vector2f(500.f, 88.f), Theme::textDim, Align::CENTER));

    // the card everything sits on
    widgets.push_back(std::make_unique<Panel>(sf::FloatRect({250.f, 140.f}, {500.f, 520.f})));
    widgets.push_back(std::make_unique<Droplets>(
        sf::FloatRect({250.f, 140.f}, {500.f, 520.f}), 26, 3, 11));

    // number of players
    widgets.push_back(std::make_unique<Label>(bold, "Players", Theme::bodySize - 2,
                      sf::Vector2f(280.f, 170.f), Theme::textDim));
    auto two = std::make_unique<Button>(bold, "2 Players", sf::FloatRect({440.f, 160.f}, {135.f, 44.f}),
                                        onPlayers, &hooks[2], ButtonStyle::PRIMARY);
    auto four = std::make_unique<Button>(bold, "4 Players", sf::FloatRect({585.f, 160.f}, {135.f, 44.f}),
                                         onPlayers, &hooks[4], ButtonStyle::SECONDARY);
    playersButton[0] = two.get();
    playersButton[1] = four.get();
    widgets.push_back(std::move(two));
    widgets.push_back(std::move(four));

    // one row per player: name box and type button
    for (int i = 0; i < 4; i++) {
        const float y = ROW_TOP + i * ROW_STEP;
        nameBox[i] = std::make_unique<TextBox>(bold, sf::FloatRect({316.f, y}, {200.f, 44.f}),
                                               ctx.setup.names[i], 12);
        typeButton[i] = std::make_unique<Button>(bold, "", sf::FloatRect({526.f, y}, {194.f, 44.f}),
                                                 onType, &hooks[i], ButtonStyle::SECONDARY);
    }
    hintLabel = std::make_unique<Label>(regular, "2-player games use Red and Yellow.", Theme::smallSize,
                                        sf::Vector2f(500.f, ROW_TOP + 2 * ROW_STEP + 14.f),
                                        Theme::textDim, Align::CENTER);

    // dice and rules
    auto dice = std::make_unique<Button>(bold, "", sf::FloatRect({280.f, 456.f}, {215.f, 44.f}),
                                         onDice, &hooks[0], ButtonStyle::SECONDARY);
    auto rules = std::make_unique<Button>(bold, "", sf::FloatRect({505.f, 456.f}, {215.f, 44.f}),
                                          onRules, &hooks[0], ButtonStyle::SECONDARY);
    diceButton = dice.get();
    rulesButton = rules.get();
    widgets.push_back(std::move(dice));
    widgets.push_back(std::move(rules));

    // main actions
    widgets.push_back(std::make_unique<Button>(bold, "START GAME", sf::FloatRect({280.f, 516.f}, {220.f, 52.f}),
                                               onStart, &hooks[0], ButtonStyle::PRIMARY));
    widgets.push_back(std::make_unique<Button>(bold, "Load Game", sf::FloatRect({510.f, 516.f}, {210.f, 52.f}),
                                               onLoad, &hooks[0], ButtonStyle::SECONDARY));
    widgets.push_back(std::make_unique<Button>(bold, "High Scores", sf::FloatRect({280.f, 580.f}, {220.f, 48.f}),
                                               onScores, &hooks[0], ButtonStyle::SECONDARY));
    widgets.push_back(std::make_unique<Button>(bold, "Quit", sf::FloatRect({510.f, 580.f}, {210.f, 48.f}),
                                               onQuit, &hooks[0], ButtonStyle::DANGER));

    auto notice = std::make_unique<Label>(regular, "", Theme::smallSize, sf::Vector2f(500.f, 636.f),
                                          sf::Color(255, 140, 120), Align::CENTER);
    noticeLabel = notice.get();
    widgets.push_back(std::move(notice));

    widgets.push_back(std::make_unique<Label>(regular, "OOP End-Sem Project  |  Team 10", 14,
                      sf::Vector2f(500.f, 674.f), Theme::textDim, Align::CENTER));

    refresh();
}

void MenuScreen::refresh() {
    playersButton[0]->setStyle(ctx.setup.numPlayers == 2 ? ButtonStyle::PRIMARY : ButtonStyle::SECONDARY);
    playersButton[1]->setStyle(ctx.setup.numPlayers == 4 ? ButtonStyle::PRIMARY : ButtonStyle::SECONDARY);

    for (int i = 0; i < 4; i++) typeButton[i]->setText(playerTypeName(ctx.setup.types[i]));

    diceButton->setText(ctx.setup.dice == DiceType::FAIR ? "Dice: Fair" : "Dice: Loaded");
    rulesButton->setText(ctx.setup.rules == RuleType::CLASSIC ? "Rules: Classic" : "Rules: Quick");
}

void MenuScreen::showNotice(const std::string& text) {
    noticeLabel->setText(text);
}

void MenuScreen::setPlayers(int count) {
    ctx.setup.numPlayers = count;
    refresh();
}

void MenuScreen::cycleType(int row) {
    switch (ctx.setup.types[row]) {
        case PlayerType::HUMAN:          ctx.setup.types[row] = PlayerType::BOT_AGGRESSIVE; break;
        case PlayerType::BOT_AGGRESSIVE: ctx.setup.types[row] = PlayerType::BOT_BALANCED;   break;
        case PlayerType::BOT_BALANCED:   ctx.setup.types[row] = PlayerType::ASSISTED;       break;
        case PlayerType::ASSISTED:       ctx.setup.types[row] = PlayerType::HUMAN;          break;
    }
    refresh();
}

void MenuScreen::toggleDice() {
    ctx.setup.dice = ctx.setup.dice == DiceType::FAIR ? DiceType::LOADED : DiceType::FAIR;
    refresh();
}

void MenuScreen::toggleRules() {
    ctx.setup.rules = ctx.setup.rules == RuleType::CLASSIC ? RuleType::QUICK : RuleType::CLASSIC;
    refresh();
}

void MenuScreen::start() {
    for (int i = 0; i < 4; i++) ctx.setup.names[i] = nameBox[i]->getText();
    try {
        ctx.game = buildGame(ctx.setup);
        requested = ScreenId::GAME;
    } catch (const LudoException& e) {         // exceptions stop at the UI boundary
        showNotice(e.what());
    }
}

void MenuScreen::load() {
    try {
        std::unique_ptr<Game> loaded = std::make_unique<Game>(2);   // load() sets the real size
        loaded->load(SAVE_FILE_NAME);
        ctx.game = std::move(loaded);
        requested = ScreenId::GAME;
    } catch (const LudoException& e) {         // missing or corrupt save file: show it, do not crash
        showNotice(e.what());
    }
}

void MenuScreen::onPlayers(void* h) { auto* k = static_cast<Hook*>(h); k->self->setPlayers(k->arg); }
void MenuScreen::onType(void* h)    { auto* k = static_cast<Hook*>(h); k->self->cycleType(k->arg); }
void MenuScreen::onDice(void* h)    { static_cast<Hook*>(h)->self->toggleDice(); }
void MenuScreen::onRules(void* h)   { static_cast<Hook*>(h)->self->toggleRules(); }
void MenuScreen::onStart(void* h)   { static_cast<Hook*>(h)->self->start(); }
void MenuScreen::onLoad(void* h)    { static_cast<Hook*>(h)->self->load(); }
void MenuScreen::onScores(void* h)  { static_cast<Hook*>(h)->self->requested = ScreenId::SCORES; }
void MenuScreen::onQuit(void* h)    { static_cast<Hook*>(h)->self->requested = ScreenId::QUIT; }

void MenuScreen::handleEvent(const sf::Event& event) {
    for (auto& w : widgets) w->handleEvent(event);
    for (int i = 0; i < ctx.setup.numPlayers; i++) {
        nameBox[i]->handleEvent(event);
        typeButton[i]->handleEvent(event);
    }
}

void MenuScreen::update(float dt) {
    for (auto& w : widgets) w->update(dt);
    for (int i = 0; i < ctx.setup.numPlayers; i++) {
        nameBox[i]->update(dt);
        typeButton[i]->update(dt);
    }
}

void MenuScreen::draw(sf::RenderWindow& window) const {
    Theme::drawBackground(window);
    Theme::drawGlow(window, {500.f, 400.f}, 420.f, sf::Color(230, 176, 52, 3));

    // widgets are drawn in order; the player rows sit on the card, so draw them after it
    // (they do not overlap any button, so the order between them does not matter)
    for (const auto& w : widgets) w->draw(window);

    const bool four = ctx.setup.numPlayers == 4;
    const int colours[4] = {RED, four ? GREEN : YELLOW, YELLOW, BLUE};
    for (int i = 0; i < ctx.setup.numPlayers; i++) {
        const float y = ROW_TOP + i * ROW_STEP;
        sf::Color c = Theme::playerColour(colours[i]);
        drawDisc(window, {292.f, y + 22.f}, 12.f, Theme::lerp(c, sf::Color::Black, 0.4f));
        drawDisc(window, {292.f, y + 22.f}, 10.f, c);
        drawDisc(window, {289.f, y + 19.f}, 3.f, sf::Color(255, 255, 255, 130));
        nameBox[i]->draw(window);
        typeButton[i]->draw(window);
    }

    if (!four) hintLabel->draw(window);
    Theme::drawDivider(window, 500.f, 130.f, 380.f, Theme::gold);
}
