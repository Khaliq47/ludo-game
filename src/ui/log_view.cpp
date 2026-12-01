#include "ui/log_view.hpp"
#include "ui/theme.hpp"

LogView::LogView(const sf::Font& f, sf::Vector2f topLeft, int lineCount, float height)
    : font(f), origin(topLeft), maxLines(lineCount), lineHeight(height), shownCount(-1) {}

void LogView::sync(const History<std::string>& log) {
    if (log.size() == shownCount) return;
    shownCount = log.size();

    lines.clear();
    const int first = log.size() > maxLines ? log.size() - maxLines : 0;
    for (int i = first; i < log.size(); i++) {
        std::string line = log[i];
        if (line.size() > 40) line = line.substr(0, 38) + "..";

        sf::Text t(font, line, 14);
        const int age = log.size() - 1 - i;                 // 0 = newest
        if (age == 0)      t.setFillColor(Theme::goldLight);
        else if (age < 3)  t.setFillColor(Theme::text);
        else               t.setFillColor(Theme::textDim);
        t.setPosition({origin.x, origin.y + static_cast<float>(i - first) * lineHeight});
        lines.push_back(t);
    }
}

void LogView::draw(sf::RenderWindow& window) const {
    for (const sf::Text& t : lines) window.draw(t);
}
