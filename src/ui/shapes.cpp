#include "ui/shapes.hpp"
#include <cmath>

void drawStar(sf::RenderTarget& target, sf::Vector2f centre, float outerRadius, sf::Color fill) {
    const float pi = 3.14159265f;
    const float innerRadius = outerRadius * 0.45f;
    sf::ConvexShape star(10);
    for (int i = 0; i < 10; i++) {
        float angle = -pi / 2.f + i * pi / 5.f;           // start at the top
        float r = (i % 2 == 0) ? outerRadius : innerRadius;
        star.setPoint(static_cast<std::size_t>(i),
                      {centre.x + r * std::cos(angle), centre.y + r * std::sin(angle)});
    }
    star.setFillColor(fill);
    target.draw(star);
}

void drawDisc(sf::RenderTarget& target, sf::Vector2f centre, float radius, sf::Color fill,
              float outline, sf::Color outlineColour) {
    sf::CircleShape c(radius, 32);
    c.setOrigin({radius, radius});
    c.setPosition(centre);
    c.setFillColor(fill);
    if (outline > 0.f) {
        c.setOutlineThickness(outline);
        c.setOutlineColor(outlineColour);
    }
    target.draw(c);
}
