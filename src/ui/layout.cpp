#include "ui/layout.hpp"
#include <algorithm>
#include "exceptions.hpp"

namespace {

// Rotate a point 90 degrees clockwise around the middle of the 15x15 grid.
sf::Vector2f rotate90(sf::Vector2f p) {
    return {15.f - p.y, p.x};
}

sf::Vector2f rotateTimes(sf::Vector2f p, int times) {
    for (int i = 0; i < times; i++) p = rotate90(p);
    return p;
}

// The first 13 track cells (Red's quarter), as grid squares (column, row).
// The other three quarters are this one rotated by 90, 180 and 270 degrees.
const int RED_TRACK[13][2] = {
    {1, 6}, {2, 6}, {3, 6}, {4, 6}, {5, 6},      // along the left arm, top row
    {6, 5}, {6, 4}, {6, 3}, {6, 2}, {6, 1}, {6, 0},   // up the top arm, left column
    {7, 0}, {8, 0}                               // across the top
};

}

BoardLayout::BoardLayout(sf::Vector2f origin, float cellSize) : originPx(origin), cell(cellSize) {
    // main track: cell 13*q + j is Red's cell j rotated q times
    for (int q = 0; q < 4; q++) {
        for (int j = 0; j < 13; j++) {
            sf::Vector2f centre(RED_TRACK[j][0] + 0.5f, RED_TRACK[j][1] + 0.5f);
            track[static_cast<std::size_t>(q * 13 + j)] = rotateTimes(centre, q);
        }
    }

    // yards and home columns for Red, rotated for the other colours
    const sf::Vector2f redYard[4] = {{2.f, 2.f}, {4.f, 2.f}, {2.f, 4.f}, {4.f, 4.f}};
    for (int colour = 0; colour < 4; colour++) {
        for (int s = 0; s < 4; s++) {
            yard[static_cast<std::size_t>(colour)][static_cast<std::size_t>(s)] =
                rotateTimes(redYard[s], colour);
        }
        // after rotating, put the slots back in reading order (1 2 / 3 4) for every colour
        std::sort(yard[static_cast<std::size_t>(colour)].begin(), yard[static_cast<std::size_t>(colour)].end(),
                  [](sf::Vector2f a, sf::Vector2f b) { return a.y != b.y ? a.y < b.y : a.x < b.x; });
        for (int s = 0; s < 5; s++) {               // the home column: row 7, columns 1..5
            homeColumn[static_cast<std::size_t>(colour)][static_cast<std::size_t>(s)] =
                rotateTimes({1.5f + s, 7.5f}, colour);
        }
        // slot 5 is the final home: inside this colour's triangle of the centre block
        homeColumn[static_cast<std::size_t>(colour)][5] = rotateTimes({6.45f, 7.5f}, colour);
    }
}

sf::Vector2f BoardLayout::toPixel(sf::Vector2f grid) const {
    return {originPx.x + grid.x * cell, originPx.y + grid.y * cell};
}

float BoardLayout::cellSize() const { return cell; }
sf::Vector2f BoardLayout::origin() const { return originPx; }
float BoardLayout::size() const { return 15.f * cell; }

sf::Vector2f BoardLayout::centre() const {
    return toPixel({7.5f, 7.5f});
}

sf::Vector2f BoardLayout::trackGrid(int cellNumber) const {
    if (cellNumber < 0 || cellNumber >= TRACK_LENGTH)
        throw InvalidInputException("track cell " + std::to_string(cellNumber) + " does not exist");
    return track[static_cast<std::size_t>(cellNumber)];
}

sf::Vector2f BoardLayout::trackCell(int cellNumber) const {
    return toPixel(trackGrid(cellNumber));
}

sf::Vector2f BoardLayout::yardSlot(int colour, int slot) const {
    if (colour < 0 || colour > 3 || slot < 0 || slot >= TOKENS_PER_PLAYER)
        throw InvalidInputException("no such yard slot");
    return toPixel(yard[static_cast<std::size_t>(colour)][static_cast<std::size_t>(slot)]);
}

sf::Vector2f BoardLayout::homeSlot(int colour, int slot) const {
    if (colour < 0 || colour > 3 || slot < 0 || slot >= HOME_COLUMN_LENGTH)
        throw InvalidInputException("no such home-column slot");
    return toPixel(homeColumn[static_cast<std::size_t>(colour)][static_cast<std::size_t>(slot)]);
}

sf::Vector2f BoardLayout::tokenPosition(const Token& token) const {
    const int colour = ((token.getColour() % 4) + 4) % 4;
    switch (token.getState()) {
        case TokenState::HOME:
            return yardSlot(colour, token.getId() - 1);
        case TokenState::FINISHED:
            return homeSlot(colour, HOME_COLUMN_LENGTH - 1);
        default:
            if (token.isInHomeColumn()) return homeSlot(colour, token.getCell());
            return trackCell(token.getCell());
    }
}
