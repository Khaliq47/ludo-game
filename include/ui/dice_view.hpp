#ifndef UI_DICE_VIEW_HPP
#define UI_DICE_VIEW_HPP

#include "ui/button.hpp"
#include "ui/rounded_rect.hpp"
#include "ui/widget.hpp"

// The die (with a short rolling animation) and the Roll button beside it.
class DiceView : public Widget {
private:
    RoundedRect shadow;
    RoundedRect face;
    Button rollButton;
    sf::Vector2f position;
    float dieSize;

    int value;                 // the face that counts (1..6), 0 = nothing rolled yet
    int shownFace;             // the face drawn right now (changes while rolling)
    bool rolling;
    float rollTimer;
    float faceTimer;
    unsigned int seed;

public:
    DiceView(const sf::Font& boldFont, sf::Vector2f diePosition, float dieSize,
             sf::FloatRect buttonArea, ButtonCallback callback, void* userData);

    void roll(int result);               // play the animation, then show result
    void setValue(int result);           // show a face at once
    bool isRolling() const;
    void setRollEnabled(bool enabled);

    void draw(sf::RenderWindow& window) const override;
    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
};

#endif
