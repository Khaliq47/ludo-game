#include "ui/dice_view.hpp"
#include "ui/shapes.hpp"
#include "ui/theme.hpp"
#include <cmath>

namespace {

const float ROLL_TIME = 0.55f;

// pip positions inside the die as fractions of its size (columns 0.25 / 0.5 / 0.75)
const int PIPS[7][6][2] = {
    {},
    {{2, 2}},
    {{1, 1}, {3, 3}},
    {{1, 1}, {2, 2}, {3, 3}},
    {{1, 1}, {3, 1}, {1, 3}, {3, 3}},
    {{1, 1}, {3, 1}, {2, 2}, {1, 3}, {3, 3}},
    {{1, 1}, {3, 1}, {1, 2}, {3, 2}, {1, 3}, {3, 3}}
};
const int PIP_COUNT[7] = {0, 1, 2, 3, 4, 5, 6};

}

DiceView::DiceView(const sf::Font& boldFont, sf::Vector2f diePosition, float size,
                   sf::FloatRect buttonArea, ButtonCallback callback, void* userData)
    : shadow({size, size}, size * 0.2f), face({size, size}, size * 0.2f),
      rollButton(boldFont, "ROLL", buttonArea, callback, userData),
      position(diePosition), dieSize(size),
      value(0), shownFace(0), rolling(false), rollTimer(0.f), faceTimer(0.f), seed(12345u) {
    shadow.setFillColor(sf::Color(0, 0, 0, 130));
    face.setOutlineThickness(2.f);
    face.setOutlineColor(Theme::goldLight);
}

void DiceView::roll(int result) {
    value = result;
    rolling = true;
    rollTimer = ROLL_TIME;
    faceTimer = 0.f;
}

void DiceView::setValue(int result) {
    value = result;
    shownFace = result;
    rolling = false;
}

bool DiceView::isRolling() const {
    return rolling;
}

void DiceView::setRollEnabled(bool enabled) {
    rollButton.setEnabled(enabled);
}

void DiceView::update(float dt) {
    rollButton.update(dt);
    if (!rolling) return;

    rollTimer -= dt;
    faceTimer -= dt;
    if (faceTimer <= 0.f) {                    // flick to a random face
        seed = seed * 1664525u + 1013904223u;
        shownFace = 1 + static_cast<int>((seed >> 16) % 6u);
        faceTimer = 0.06f;
    }
    if (rollTimer <= 0.f) {
        rolling = false;
        shownFace = value;
    }
}

void DiceView::handleEvent(const sf::Event& event) {
    rollButton.handleEvent(event);
}

void DiceView::draw(sf::RenderWindow& window) const {
    // the die bounces while it rolls
    float lift = 0.f;
    if (rolling) lift = -std::fabs(std::sin(rollTimer * 20.f)) * 14.f * (rollTimer / ROLL_TIME);

    RoundedRect s = shadow;
    s.setPosition({position.x, position.y + 6.f});
    window.draw(s);

    RoundedRect f = face;
    f.setPosition({position.x, position.y + lift});
    drawGradient(window, f, sf::Color(252, 247, 232), sf::Color(214, 203, 176));
    f.setFillColor(sf::Color::Transparent);
    window.draw(f);

    if (shownFace >= 1 && shownFace <= 6) {
        for (int i = 0; i < PIP_COUNT[shownFace]; i++) {
            sf::Vector2f p(position.x + dieSize * PIPS[shownFace][i][0] * 0.25f,
                           position.y + lift + dieSize * PIPS[shownFace][i][1] * 0.25f);
            drawDisc(window, p, dieSize * 0.085f, sf::Color(30, 22, 10));
        }
    } else {
        drawDisc(window, {position.x + dieSize / 2.f, position.y + dieSize / 2.f + lift},
                 dieSize * 0.06f, sf::Color(150, 140, 120));
    }

    rollButton.draw(window);
}
