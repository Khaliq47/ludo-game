#ifndef UI_SHAPES_HPP
#define UI_SHAPES_HPP

#include <SFML/Graphics.hpp>

// Small drawing helpers shared by the board and the screens.

// A five-pointed star (used for safe cells and the assisted-player hint).
void drawStar(sf::RenderTarget& target, sf::Vector2f centre, float outerRadius, sf::Color fill);

// A filled circle with an optional outline.
void drawDisc(sf::RenderTarget& target, sf::Vector2f centre, float radius, sf::Color fill,
              float outline = 0.f, sf::Color outlineColour = sf::Color::Transparent);

#endif
