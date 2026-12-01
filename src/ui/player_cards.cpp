#include "ui/player_cards.hpp"
#include "ui/shapes.hpp"
#include "ui/theme.hpp"
#include <cmath>

PlayerCards::PlayerCards(const sf::Font& regularFont, const sf::Font& boldFont,
                         sf::Vector2f topLeft, float w, float h, float g)
    : regular(regularFont), bold(boldFont), origin(topLeft), width(w), rowHeight(h), gap(g), time(0.f) {}

void PlayerCards::sync(const Game& game) {
    // rebuild only when something shown on the cards has changed
    std::string sig = std::to_string(game.getCurrentPlayerIndex()) + "/" +
                      std::to_string(static_cast<int>(game.getPhase()));
    for (int i = 0; i < game.getNumPlayers(); i++) {
        const Player& p = game.getPlayer(i);
        sig += "|" + p.getName() + "," + std::to_string(p.getFinishedCount());
    }
    if (sig == signature) return;
    signature = sig;

    rows.clear();
    const int current = game.getPhase() == TurnPhase::GAME_OVER ? game.getWinnerIndex()
                                                                 : game.getCurrentPlayerIndex();
    for (int i = 0; i < game.getNumPlayers(); i++) {
        const Player& p = game.getPlayer(i);
        const float y = origin.y + i * (rowHeight + gap);

        Row r{RoundedRect({width, rowHeight}, 14.f),
              sf::Text(bold, p.getName(), 18),
              sf::Text(regular, game.describePlayer(p), 13),
              sf::Text(bold, std::to_string(p.getFinishedCount()) + " / 4 home", 14),
              {origin.x + 24.f, y + rowHeight / 2.f},
              Theme::playerColour(p.getColour()),
              i == current};

        r.box.setPosition({origin.x, y});
        r.box.setFillColor(r.current ? sf::Color(34, 30, 20) : Theme::surface);
        r.box.setOutlineThickness(r.current ? 2.f : 1.f);
        r.box.setOutlineColor(r.current ? Theme::goldLight : Theme::border);

        r.name.setFillColor(Theme::text);
        r.name.setPosition({origin.x + 46.f, y + 6.f});
        r.type.setFillColor(Theme::textDim);
        r.type.setPosition({origin.x + 46.f, y + 29.f});
        r.home.setFillColor(r.current ? Theme::goldLight : Theme::textDim);
        sf::FloatRect b = r.home.getLocalBounds();
        r.home.setOrigin({b.position.x + b.size.x, 0.f});
        r.home.setPosition({origin.x + width - 14.f, y + 15.f});

        rows.push_back(r);
    }
}

void PlayerCards::update(float dt) {
    time += dt;
}

void PlayerCards::draw(sf::RenderWindow& window) const {
    const float pulse = 0.5f + 0.5f * std::sin(time * 4.f);
    for (const Row& r : rows) {
        if (r.current) {                       // soft glow behind the active card
            RoundedRect glow = r.box;
            glow.setFillColor(sf::Color(255, 210, 90, static_cast<std::uint8_t>(18 + 22 * pulse)));
            glow.setOutlineThickness(5.f);
            glow.setOutlineColor(sf::Color(255, 210, 90, static_cast<std::uint8_t>(20 + 30 * pulse)));
            window.draw(glow);
        }
        window.draw(r.box);
        drawDisc(window, r.dot, 11.f, Theme::lerp(r.dotColour, sf::Color::Black, 0.4f));
        drawDisc(window, r.dot, 9.f, r.dotColour);
        drawDisc(window, {r.dot.x - 3.f, r.dot.y - 3.f}, 3.f, sf::Color(255, 255, 255, 130));
        window.draw(r.name);
        window.draw(r.type);
        window.draw(r.home);
    }
}
