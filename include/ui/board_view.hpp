#ifndef UI_BOARD_VIEW_HPP
#define UI_BOARD_VIEW_HPP

#include <vector>
#include "board.hpp"
#include "ui/layout.hpp"
#include "ui/rounded_rect.hpp"
#include "ui/widget.hpp"

// Draws the Ludo board: four yards, the 52-cell track, the home columns, the centre
// and a star on every safe cell (asked from the core Board, so the GUI has no rules).
class BoardView : public Widget {
private:
    const BoardLayout& layout;
    RoundedRect shadow;
    RoundedRect backdrop;
    std::vector<RoundedRect> yardShapes;      // outer + inner square of each yard
    std::vector<RoundedRect> tiles;           // track cells and home-column cells
    std::vector<sf::ConvexShape> triangles;   // the four triangles of the centre
    std::vector<sf::Vector2f> holderPos;      // the 16 round token holders in the yards
    std::vector<sf::Color> holderColour;
    std::vector<int> safeCells;
    std::vector<sf::Vector2f> safePos;

public:
    BoardView(const BoardLayout& layout, const Board& board);

    void draw(sf::RenderWindow& window) const override;
};

#endif
