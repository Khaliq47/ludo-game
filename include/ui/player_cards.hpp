#ifndef UI_PLAYER_CARDS_HPP
#define UI_PLAYER_CARDS_HPP

#include <string>
#include <vector>
#include "game.hpp"
#include "ui/rounded_rect.hpp"
#include "ui/widget.hpp"

// One card per player: colour dot, name, type, tokens home. The player whose turn
// it is gets a glowing gold edge.
class PlayerCards : public Widget {
private:
    struct Row {
        RoundedRect box;
        sf::Text name;
        sf::Text type;
        sf::Text home;
        sf::Vector2f dot;
        sf::Color dotColour;
        bool current;
    };

    const sf::Font& regular;
    const sf::Font& bold;
    sf::Vector2f origin;
    float width;
    float rowHeight;
    float gap;
    std::vector<Row> rows;
    std::string signature;       // what the cards currently show, to rebuild only on change
    float time;

public:
    PlayerCards(const sf::Font& regularFont, const sf::Font& boldFont, sf::Vector2f origin,
                float width, float rowHeight = 50.f, float gap = 8.f);

    void sync(const Game& game);

    void update(float dt) override;
    void draw(sf::RenderWindow& window) const override;
};

#endif
