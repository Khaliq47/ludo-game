#ifndef UI_BUTTON_HPP
#define UI_BUTTON_HPP

#include <string>
#include "ui/widget.hpp"
#include "ui/rounded_rect.hpp"
#include "ui/theme.hpp"

// CONCEPT: function pointer used as a callback.
// The void* lets one callback function serve many buttons (pass anything you need).
typedef void (*ButtonCallback)(void* userData);

enum class ButtonStyle { PRIMARY, SECONDARY, DANGER };   // gold, dark glass, red

class Button : public Widget {
private:
    RoundedRect shadow;
    RoundedRect face;           // used for the outline; the fill is a gradient
    sf::Text label;
    sf::Vector2f position;
    sf::Vector2f size;
    ButtonCallback onClick;
    void* userData;
    ButtonStyle style;

    bool hovered;
    bool pressed;
    bool enabled;
    float hoverAmount;          // 0..1, eased towards the hover state

    sf::Color topColour;        // gradient colours, recomputed every frame
    sf::Color bottomColour;

    bool contains(sf::Vector2i mouse) const;
    void applyVisuals();

public:
    Button(const sf::Font& font, const std::string& text, sf::FloatRect area,
           ButtonCallback callback, void* userData = nullptr,
           ButtonStyle style = ButtonStyle::PRIMARY);

    void setText(const std::string& text);
    void setStyle(ButtonStyle newStyle);
    void setEnabled(bool value);
    bool isEnabled() const;

    void draw(sf::RenderWindow& window) const override;
    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
};

#endif
