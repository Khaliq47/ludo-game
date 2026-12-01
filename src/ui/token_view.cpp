#include "ui/token_view.hpp"
#include "ui/shapes.hpp"
#include "ui/theme.hpp"
#include <algorithm>
#include <cmath>

TokenView::TokenView(const BoardLayout& lay, const sf::Font& boldFont)
    : layout(lay), activePlayer(-1), hint(-1), time(0.f), label(boldFont, "1", 15) {}

float TokenView::radius() const {
    return layout.cellSize() * 0.375f;
}

bool TokenView::isMovable(const Slot& s) const {
    if (s.player != activePlayer) return false;
    return std::find(movable.begin(), movable.end(), s.index) != movable.end();
}

void TokenView::sync(const Game& game) {
    const int n = game.getNumPlayers();
    if (slots.size() != static_cast<std::size_t>(n * TOKENS_PER_PLAYER)) {
        slots.assign(static_cast<std::size_t>(n * TOKENS_PER_PLAYER), Slot());
    }

    for (int p = 0; p < n; p++) {
        const Player& player = game.getPlayer(p);
        for (int t = 0; t < TOKENS_PER_PLAYER; t++) {
            Slot& s = slots[static_cast<std::size_t>(p * TOKENS_PER_PLAYER + t)];
            s.player = p;
            s.index = t;
            s.colour = player.getColour();
            s.target = layout.tokenPosition(player[t]);
            s.scale = 1.f;
            if (!s.placed) {                    // first time: appear in place, no gliding
                s.pos = s.target;
                s.placed = true;
            }
        }
    }

    // tokens that share a square are drawn slightly apart and a little smaller
    const float apart = layout.cellSize() * 0.20f;
    for (std::size_t i = 0; i < slots.size(); i++) {
        std::vector<std::size_t> group;
        for (std::size_t j = 0; j < slots.size(); j++) {
            float dx = slots[i].target.x - slots[j].target.x;
            float dy = slots[i].target.y - slots[j].target.y;
            if (std::fabs(dx) < 1.f && std::fabs(dy) < 1.f) group.push_back(j);
        }
        if (group.size() > 1) {
            std::size_t k = static_cast<std::size_t>(
                std::find(group.begin(), group.end(), i) - group.begin());
            float angle = 6.2831853f * static_cast<float>(k) / static_cast<float>(group.size());
            slots[i].target.x += apart * std::cos(angle);
            slots[i].target.y += apart * std::sin(angle);
            slots[i].scale = 0.82f;
        }
    }
}

void TokenView::setMovable(const std::vector<int>& tokenIndices, int playerIndex) {
    movable = tokenIndices;
    activePlayer = playerIndex;
}

void TokenView::clearMovable() {
    movable.clear();
}

void TokenView::setHint(int tokenIndex) {
    hint = tokenIndex;
}

int TokenView::hitTest(sf::Vector2f point) const {
    int best = -1;
    float bestDistance = radius() + 8.f;
    for (const Slot& s : slots) {
        if (!isMovable(s)) continue;
        float dx = point.x - s.pos.x, dy = point.y - s.pos.y;
        float d = std::sqrt(dx * dx + dy * dy);
        if (d <= bestDistance) {
            bestDistance = d;
            best = s.index;
        }
    }
    return best;
}

void TokenView::update(float dt) {
    time += dt;
    for (Slot& s : slots) {
        float dx = s.target.x - s.pos.x, dy = s.target.y - s.pos.y;
        float dist = std::sqrt(dx * dx + dy * dy);
        if (dist < 0.6f) {
            s.pos = s.target;
        } else {
            float k = std::min(1.f, dt * 10.f);          // ease-out glide
            s.pos.x += dx * k;
            s.pos.y += dy * k;
        }
    }
}

void TokenView::draw(sf::RenderWindow& window) const {
    // lower tokens first so they overlap naturally; glowing ones last, on top
    std::vector<const Slot*> order;
    for (const Slot& s : slots) order.push_back(&s);
    std::sort(order.begin(), order.end(), [this](const Slot* a, const Slot* b) {
        bool ma = isMovable(*a), mb = isMovable(*b);
        if (ma != mb) return mb;
        return a->pos.y < b->pos.y;
    });

    const float pulse = 0.5f + 0.5f * std::sin(time * 6.f);

    for (const Slot* sp : order) {
        const Slot& s = *sp;
        const float r = radius() * s.scale;
        const sf::Color col = Theme::playerColour(s.colour);
        const bool glowing = isMovable(s);

        // soft shadow under the token
        drawDisc(window, {s.pos.x + 1.5f, s.pos.y + 3.5f}, r, sf::Color(0, 0, 0, 120));

        if (glowing) {          // pulsing gold ring
            drawDisc(window, s.pos, r + 5.f + 2.f * pulse, sf::Color::Transparent, 3.f,
                     sf::Color(255, 222, 120, static_cast<std::uint8_t>(150 + 100 * pulse)));
        }

        // rim, body, and a glossy highlight
        drawDisc(window, s.pos, r, Theme::lerp(col, sf::Color::Black, 0.45f));
        drawDisc(window, s.pos, r * 0.82f, col);
        drawDisc(window, {s.pos.x - r * 0.28f, s.pos.y - r * 0.34f}, r * 0.30f, sf::Color(255, 255, 255, 120));

        // token number
        label.setString(std::to_string(s.index + 1));
        label.setCharacterSize(static_cast<unsigned int>(r * 0.95f));
        label.setFillColor(sf::Color(20, 14, 6, 230));
        sf::FloatRect b = label.getLocalBounds();
        label.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
        label.setPosition({s.pos.x, s.pos.y + r * 0.08f});
        window.draw(label);

        // the assisted player's recommended token gets a star above it
        if (glowing && s.index == hint) {
            drawStar(window, {s.pos.x, s.pos.y - r - 14.f - 2.f * pulse}, 11.f, Theme::goldLight);
        }
    }
}
