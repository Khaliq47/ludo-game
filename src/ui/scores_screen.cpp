#include "ui/scores_screen.hpp"
#include "exceptions.hpp"
#include "ui/button.hpp"
#include "ui/droplets.hpp"
#include "ui/label.hpp"
#include "ui/panel.hpp"
#include "ui/rounded_rect.hpp"
#include "ui/shapes.hpp"
#include "ui/theme.hpp"

namespace {

const int MAX_ROWS = 8;

}

ScoresScreen::ScoresScreen(AppContext& context) : ctx(context) {
    std::string problem;
    try {
        ctx.scores.load(SCORE_FILE_NAME);          // a missing file is just an empty board
        ranking = ctx.scores.ranking();
    } catch (const LudoException& e) {
        problem = e.what();
    }

    widgets.push_back(std::make_unique<Droplets>(sf::FloatRect({0.f, 0.f}, {1000.f, 700.f}), 90, 8, 21));
    auto title = std::make_unique<Label>(ctx.bold, "HIGH SCORES", 48, sf::Vector2f(500.f, 24.f),
                                         Theme::goldLight, Align::CENTER);
    title->setShadow();
    widgets.push_back(std::move(title));
    // the card grows with the number of rows (at least enough for the empty-state text)
    const int rowCount = static_cast<int>(ranking.size()) < MAX_ROWS ? static_cast<int>(ranking.size()) : MAX_ROWS;
    const float cardHeight = rowCount > 0 ? 28.f + rowCount * 54.f : 190.f;
    widgets.push_back(std::make_unique<Panel>(sf::FloatRect({240.f, 120.f}, {520.f, cardHeight})));

    if (!problem.empty()) {
        widgets.push_back(std::make_unique<Label>(ctx.regular, problem, Theme::smallSize,
                          sf::Vector2f(500.f, 200.f), sf::Color(255, 140, 120), Align::CENTER));
    } else if (ranking.empty()) {
        widgets.push_back(std::make_unique<Label>(ctx.bold, "No games played yet", Theme::headSize - 4,
                          sf::Vector2f(500.f, 170.f), Theme::textDim, Align::CENTER));
        widgets.push_back(std::make_unique<Label>(ctx.regular, "Finish a game and the winner shows up here.",
                          Theme::smallSize + 1, sf::Vector2f(500.f, 216.f), Theme::textDim, Align::CENTER));
    }

    widgets.push_back(std::make_unique<Button>(ctx.bold, "Back", sf::FloatRect({400.f, 120.f + cardHeight + 30.f}, {200.f, 52.f}),
                                               onBack, this, ButtonStyle::PRIMARY));
}

void ScoresScreen::onBack(void* self) {
    static_cast<ScoresScreen*>(self)->requested = ScreenId::MENU;
}

void ScoresScreen::handleEvent(const sf::Event& event) {
    for (auto& w : widgets) w->handleEvent(event);
}

void ScoresScreen::update(float dt) {
    for (auto& w : widgets) w->update(dt);
}

void ScoresScreen::draw(sf::RenderWindow& window) const {
    Theme::drawBackground(window);
    Theme::drawGlow(window, {500.f, 360.f}, 400.f, sf::Color(230, 176, 52, 3));
    for (const auto& w : widgets) w->draw(window);

    // the ranking rows: medal colours for the top three
    const sf::Color medal[3] = {sf::Color(255, 205, 70), sf::Color(205, 210, 220), sf::Color(205, 130, 70)};
    const int shown = static_cast<int>(ranking.size()) < MAX_ROWS ? static_cast<int>(ranking.size()) : MAX_ROWS;
    for (int i = 0; i < shown; i++) {
        const float y = 140.f + i * 54.f;
        RoundedRect row({480.f, 46.f}, 12.f);
        row.setPosition({260.f, y});
        row.setFillColor(i == 0 ? sf::Color(40, 34, 18) : sf::Color(22, 22, 28));
        row.setOutlineThickness(1.f);
        row.setOutlineColor(i == 0 ? Theme::goldLight : Theme::border);
        window.draw(row);

        sf::Color badge = i < 3 ? medal[i] : sf::Color(70, 74, 92);
        drawDisc(window, {292.f, y + 23.f}, 15.f, badge);

        sf::Text rank(ctx.bold, std::to_string(i + 1), 17);
        rank.setFillColor(sf::Color(20, 14, 6));
        sf::FloatRect rb = rank.getLocalBounds();
        rank.setOrigin({rb.position.x + rb.size.x / 2.f, rb.position.y + rb.size.y / 2.f});
        rank.setPosition({292.f, y + 23.f});
        window.draw(rank);

        sf::Text name(ctx.bold, ranking[static_cast<std::size_t>(i)].first, 20);
        name.setFillColor(Theme::text);
        name.setPosition({324.f, y + 9.f});
        window.draw(name);

        const int wins = ranking[static_cast<std::size_t>(i)].second;
        sf::Text w(ctx.bold, std::to_string(wins) + (wins == 1 ? " win" : " wins"), 18);
        w.setFillColor(i == 0 ? Theme::goldLight : Theme::textDim);
        sf::FloatRect wb = w.getLocalBounds();
        w.setOrigin({wb.position.x + wb.size.x, 0.f});
        w.setPosition({728.f, y + 11.f});
        window.draw(w);
    }
}
