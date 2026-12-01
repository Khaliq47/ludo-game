#ifndef UI_TOKEN_VIEW_HPP
#define UI_TOKEN_VIEW_HPP

#include <vector>
#include "game.hpp"
#include "ui/layout.hpp"
#include "ui/widget.hpp"

// Draws every token from the state held by the Game. Tokens glide to their new
// place, the ones that can move glow, and a click can be tested against them.
class TokenView : public Widget {
private:
    struct Slot {
        sf::Vector2f pos;        // where the token is drawn right now
        sf::Vector2f target;     // where it should end up
        bool placed = false;
        int player = 0;          // index of the player in the game
        int index = 0;           // token index 0..3
        int colour = 0;
        float scale = 1.f;       // smaller when several tokens share a square
    };

    const BoardLayout& layout;
    std::vector<Slot> slots;
    std::vector<int> movable;    // token indices (of activePlayer) that can move
    int activePlayer;
    int hint;                    // token index that the assisted hint recommends, or -1
    float time;
    mutable sf::Text label;

    float radius() const;
    bool isMovable(const Slot& s) const;

public:
    TokenView(const BoardLayout& layout, const sf::Font& boldFont);

    void sync(const Game& game);                                   // read the tokens from the game
    void setMovable(const std::vector<int>& tokenIndices, int playerIndex);
    void clearMovable();
    void setHint(int tokenIndex);
    int hitTest(sf::Vector2f point) const;                         // movable token under the point, or -1

    void update(float dt) override;
    void draw(sf::RenderWindow& window) const override;
};

#endif
