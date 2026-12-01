#include "ui/board_view.hpp"
#include "ui/shapes.hpp"
#include "ui/theme.hpp"

namespace {

sf::Color darker(sf::Color c, float amount) {
    return Theme::lerp(c, sf::Color(8, 8, 10), amount);
}

}

BoardView::BoardView(const BoardLayout& lay, const Board& board) : layout(lay) {
    const float S = layout.cellSize();
    const sf::Vector2f O = layout.origin();
    const float whole = layout.size();

    // dark backdrop with a gold edge
    shadow = RoundedRect({whole + 28.f, whole + 28.f}, 26.f);
    shadow.setPosition({O.x - 14.f, O.y - 14.f + 8.f});
    shadow.setFillColor(sf::Color(0, 0, 0, 130));

    backdrop = RoundedRect({whole + 28.f, whole + 28.f}, 26.f);
    backdrop.setPosition({O.x - 14.f, O.y - 14.f});
    backdrop.setFillColor(sf::Color(10, 10, 13));
    backdrop.setOutlineThickness(2.f);
    backdrop.setOutlineColor(Theme::border);

    // yards: top-left Red, top-right Green, bottom-right Yellow, bottom-left Blue
    const sf::Vector2f yardCorner[4] = {{0.f, 0.f}, {9.f, 0.f}, {9.f, 9.f}, {0.f, 9.f}};
    for (int c = 0; c < 4; c++) {
        sf::Color col = Theme::playerColour(c);

        RoundedRect outer({6.f * S - 6.f, 6.f * S - 6.f}, 20.f);
        outer.setPosition({O.x + yardCorner[c].x * S + 3.f, O.y + yardCorner[c].y * S + 3.f});
        outer.setFillColor(darker(col, 0.60));
        outer.setOutlineThickness(2.f);
        outer.setOutlineColor(darker(col, 0.15));
        yardShapes.push_back(outer);

        RoundedRect inner({4.4f * S, 4.4f * S}, 16.f);
        inner.setPosition({O.x + (yardCorner[c].x + 0.8f) * S, O.y + (yardCorner[c].y + 0.8f) * S});
        inner.setFillColor(darker(col, 0.82));
        yardShapes.push_back(inner);

        for (int s = 0; s < TOKENS_PER_PLAYER; s++) {
            holderPos.push_back(layout.yardSlot(c, s));
            holderColour.push_back(col);
        }
    }

    // the 52 track cells; the four start cells carry their player's colour
    for (int i = 0; i < TRACK_LENGTH; i++) {
        RoundedRect t({S - 5.f, S - 5.f}, 7.f);
        sf::Vector2f centre = layout.trackCell(i);
        t.setPosition({centre.x - (S - 5.f) / 2.f, centre.y - (S - 5.f) / 2.f});
        if (i % 13 == 0) t.setFillColor(darker(Theme::playerColour(i / 13), 0.25f));
        else             t.setFillColor(sf::Color(26, 26, 32));
        t.setOutlineThickness(1.f);
        t.setOutlineColor(sf::Color(52, 52, 64));
        tiles.push_back(t);

        if (board.isSafe(i)) {
            safeCells.push_back(i);
            safePos.push_back(centre);
        }
    }

    // home columns (slots 0..4); slot 5 is the centre
    for (int c = 0; c < 4; c++) {
        sf::Color col = Theme::playerColour(c);
        for (int s = 0; s < HOME_COLUMN_LENGTH - 1; s++) {
            RoundedRect t({S - 5.f, S - 5.f}, 7.f);
            sf::Vector2f centre = layout.homeSlot(c, s);
            t.setPosition({centre.x - (S - 5.f) / 2.f, centre.y - (S - 5.f) / 2.f});
            t.setFillColor(darker(col, 0.40f));
            t.setOutlineThickness(1.f);
            t.setOutlineColor(darker(col, 0.10f));
            tiles.push_back(t);
        }
    }

    // the centre block: four coloured triangles that meet in the middle
    const sf::Vector2f A(O.x + 6.f * S, O.y + 6.f * S), B(O.x + 9.f * S, O.y + 6.f * S);
    const sf::Vector2f C(O.x + 9.f * S, O.y + 9.f * S), D(O.x + 6.f * S, O.y + 9.f * S);
    const sf::Vector2f M = layout.centre();
    const sf::Vector2f tri[4][3] = {{A, D, M}, {A, B, M}, {B, C, M}, {D, C, M}};   // R, G, Y, B
    for (int c = 0; c < 4; c++) {
        sf::ConvexShape t(3);
        for (int k = 0; k < 3; k++) t.setPoint(static_cast<std::size_t>(k), tri[c][k]);
        t.setFillColor(darker(Theme::playerColour(c), 0.10f));
        t.setOutlineThickness(-1.5f);
        t.setOutlineColor(sf::Color(10, 10, 13));
        triangles.push_back(t);
    }
}

void BoardView::draw(sf::RenderWindow& window) const {
    window.draw(shadow);
    window.draw(backdrop);

    for (const RoundedRect& y : yardShapes) window.draw(y);
    for (std::size_t i = 0; i < holderPos.size(); i++) {
        drawDisc(window, holderPos[i], layout.cellSize() * 0.60f, darker(holderColour[i], 0.72f),
                 2.f, darker(holderColour[i], 0.30f));
    }

    for (const RoundedRect& t : tiles) window.draw(t);
    for (const sf::ConvexShape& t : triangles) window.draw(t);

    // gold hub in the middle
    drawDisc(window, layout.centre(), layout.cellSize() * 0.30f, sf::Color(12, 12, 15),
             2.5f, Theme::goldLight);

    // stars on the safe cells (the start cells get a pale star on their colour)
    for (std::size_t i = 0; i < safeCells.size(); i++) {
        bool isStart = safeCells[i] % 13 == 0;
        drawStar(window, safePos[i], layout.cellSize() * 0.34f,
                 isStart ? sf::Color(255, 255, 255, 215) : Theme::gold);
    }
}
