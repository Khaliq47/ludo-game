#ifndef UI_LAYOUT_HPP
#define UI_LAYOUT_HPP

#include <SFML/System/Vector2.hpp>
#include <array>
#include "token.hpp"
#include "types.hpp"

// Maps every place a token can stand to a pixel position on the 15x15 Ludo grid.
//
// Track cell numbers match the core game: Red starts on cell 0, Green on 13,
// Yellow on 26 and Blue on 39, going clockwise. Each colour has 4 yard slots and
// 6 home-column slots (0..4 are the column, 5 is the final home in the centre).
//
//        Red (top-left)      Green (top-right)
//        Blue (bottom-left)  Yellow (bottom-right)
class BoardLayout {
private:
    sf::Vector2f originPx;     // top-left corner of the 15x15 grid, in pixels
    float cell;                // size of one grid square, in pixels

    // positions in grid units (the centre of a square is x + 0.5, y + 0.5)
    std::array<sf::Vector2f, TRACK_LENGTH> track;
    std::array<std::array<sf::Vector2f, TOKENS_PER_PLAYER>, 4> yard;
    std::array<std::array<sf::Vector2f, HOME_COLUMN_LENGTH>, 4> homeColumn;

    sf::Vector2f toPixel(sf::Vector2f grid) const;

public:
    BoardLayout(sf::Vector2f origin = {0.f, 0.f}, float cellSize = 40.f);

    float cellSize() const;
    sf::Vector2f origin() const;
    float size() const;                       // width = height of the whole grid in pixels

    // all of these throw InvalidInputException for an index out of range
    sf::Vector2f trackCell(int cellNumber) const;                // 0..51
    sf::Vector2f yardSlot(int colour, int slot) const;           // slot 0..3
    sf::Vector2f homeSlot(int colour, int slot) const;           // slot 0..5
    sf::Vector2f centre() const;

    // where a token is drawn, from its state (yard, track, home column, finished)
    sf::Vector2f tokenPosition(const Token& token) const;

    // grid position (centre of the square) of a track cell, in grid units: used by tests
    sf::Vector2f trackGrid(int cellNumber) const;
};

#endif
