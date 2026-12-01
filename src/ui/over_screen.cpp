#include "ui/over_screen.hpp"
#include "exceptions.hpp"
#include "ui/button.hpp"
#include "ui/droplets.hpp"
#include "ui/label.hpp"
#include "ui/panel.hpp"
#include "ui/shapes.hpp"
#include "ui/theme.hpp"
#include <cmath>

OverScreen::OverScreen(AppContext& context) : ctx(context), winnerColour(0), time(0.f) {
    const Game& game = *ctx.game;
    const int w = game.getWinnerIndex();
    const Player& winner = game.getPlayer(w);
    winnerName = winner.getName();
    winnerColour = winner.getColour();

    // record the win in the ScoreBoard; a file problem is shown, never fatal
    std::string problem;
    try {
        ctx.scores.load(SCORE_FILE_NAME);
        ctx.scores.recordWin(winnerName);
        ctx.scores.save(SCORE_FILE_NAME);
    } catch (const LudoException& e) {
        problem = e.what();
    }

    widgets.push_back(std::make_unique<Droplets>(sf::FloatRect({0.f, 0.f}, {1000.f, 700.f}), 80, 7, 33));
    widgets.push_back(std::make_unique<Panel>(sf::FloatRect({270.f, 150.f}, {460.f, 430.f})));

    auto title = std::make_unique<Label>(ctx.bold, "VICTORY", 52, sf::Vector2f(500.f, 175.f),
                                         Theme::goldLight, Align::CENTER);
    title->setShadow();
    widgets.push_back(std::move(title));

    auto name = std::make_unique<Label>(ctx.bold, winnerName, 36, sf::Vector2f(500.f, 244.f),
                                        Theme::playerColour(winnerColour), Align::CENTER);
    name->setShadow();
    widgets.push_back(std::move(name));
    widgets.push_back(std::make_unique<Label>(ctx.regular, game.describePlayer(winner), Theme::smallSize + 1,
                      sf::Vector2f(500.f, 292.f), Theme::textDim, Align::CENTER));

    // final standings: tokens home per player
    for (int i = 0; i < game.getNumPlayers(); i++) {
        const Player& p = game.getPlayer(i);
        const float y = 336.f + i * 30.f;
        widgets.push_back(std::make_unique<Label>(ctx.bold, p.getName(), 18, sf::Vector2f(340.f, y),
                          i == w ? Theme::goldLight : Theme::text));
        widgets.push_back(std::make_unique<Label>(ctx.regular, std::to_string(p.getFinishedCount()) + " / 4 home",
                          17, sf::Vector2f(660.f, y), Theme::textDim, Align::RIGHT));
    }

    if (!problem.empty()) {
        widgets.push_back(std::make_unique<Label>(ctx.regular, problem, 14, sf::Vector2f(500.f, 466.f),
                          sf::Color(255, 140, 120), Align::CENTER));
    }

    widgets.push_back(std::make_unique<Button>(ctx.bold, "PLAY AGAIN", sf::FloatRect({300.f, 490.f}, {400.f, 52.f}),
                                               onAgain, this, ButtonStyle::PRIMARY));
    widgets.push_back(std::make_unique<Button>(ctx.bold, "Main Menu", sf::FloatRect({300.f, 604.f}, {195.f, 46.f}),
                                               onMenu, this, ButtonStyle::SECONDARY));
    widgets.push_back(std::make_unique<Button>(ctx.bold, "High Scores", sf::FloatRect({505.f, 604.f}, {195.f, 46.f}),
                                               onScores, this, ButtonStyle::SECONDARY));

    // gold and player-coloured confetti
    unsigned int seed = 777u;
    auto next = [&seed]() { seed = seed * 1664525u + 1013904223u; return static_cast<float>((seed >> 8) & 0xFFFF) / 65535.f; };
    const sf::Color palette[5] = {Theme::goldLight, Theme::gold, Theme::playerColour(winnerColour),
                                  sf::Color(255, 245, 220), Theme::playerColour((winnerColour + 2) % 4)};
    for (int i = 0; i < 70; i++) {
        Confetti c;
        c.x = next() * 1000.f;
        c.y = next() * 700.f - 700.f;
        c.speed = 60.f + next() * 120.f;
        c.drift = (next() - 0.5f) * 50.f;
        c.spin = (next() - 0.5f) * 360.f;
        c.angle = next() * 360.f;
        c.size = 5.f + next() * 7.f;
        c.colour = palette[i % 5];
        confetti.push_back(c);
    }
}

void OverScreen::playAgain() {
    try {
        ctx.game = buildGame(ctx.setup);
        requested = ScreenId::GAME;
    } catch (const LudoException&) {
        requested = ScreenId::MENU;
    }
}

void OverScreen::onAgain(void* self)  { static_cast<OverScreen*>(self)->playAgain(); }
void OverScreen::onMenu(void* self)   { static_cast<OverScreen*>(self)->requested = ScreenId::MENU; }
void OverScreen::onScores(void* self) { static_cast<OverScreen*>(self)->requested = ScreenId::SCORES; }

void OverScreen::handleEvent(const sf::Event& event) {
    for (auto& w : widgets) w->handleEvent(event);
}

void OverScreen::update(float dt) {
    time += dt;
    for (auto& w : widgets) w->update(dt);
    for (Confetti& c : confetti) {
        c.y += c.speed * dt;
        c.x += c.drift * dt;
        c.angle += c.spin * dt;
        if (c.y > 720.f) { c.y = -10.f; }
    }
}

void OverScreen::draw(sf::RenderWindow& window) const {
    Theme::drawBackground(window);
    Theme::drawGlow(window, {500.f, 330.f}, 380.f, sf::Color(230, 176, 52, 4));

    for (const auto& w : widgets) w->draw(window);

    // a gold crown over the title
    const float bob = std::sin(time * 2.5f) * 3.f;
    sf::ConvexShape crown(7);
    const sf::Vector2f pts[7] = {{0.f, 44.f}, {0.f, 10.f}, {20.f, 28.f}, {40.f, 0.f}, {60.f, 28.f}, {80.f, 10.f}, {80.f, 44.f}};
    for (int i = 0; i < 7; i++) crown.setPoint(static_cast<std::size_t>(i), pts[i]);
    crown.setPosition({460.f, 122.f + bob});
    crown.setFillColor(Theme::goldLight);
    crown.setOutlineThickness(2.f);
    crown.setOutlineColor(Theme::goldDark);
    window.draw(crown);

    for (const Confetti& c : confetti) {
        sf::RectangleShape r({c.size, c.size * 0.6f});
        r.setOrigin({c.size / 2.f, c.size * 0.3f});
        r.setPosition({c.x, c.y});
        r.setRotation(sf::degrees(c.angle));
        r.setFillColor(c.colour);
        window.draw(r);
    }
}
