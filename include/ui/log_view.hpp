#ifndef UI_LOG_VIEW_HPP
#define UI_LOG_VIEW_HPP

#include <string>
#include <vector>
#include "history.hpp"
#include "ui/widget.hpp"

// Shows the newest lines of the game log (History<std::string> from the core Game).
class LogView : public Widget {
private:
    const sf::Font& font;
    sf::Vector2f origin;
    int maxLines;
    float lineHeight;
    int shownCount;                 // log size the lines were built from
    std::vector<sf::Text> lines;

public:
    LogView(const sf::Font& font, sf::Vector2f origin, int maxLines, float lineHeight = 19.f);

    void sync(const History<std::string>& log);

    void draw(sf::RenderWindow& window) const override;
};

#endif
