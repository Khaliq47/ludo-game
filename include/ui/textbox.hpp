#ifndef UI_TEXTBOX_HPP
#define UI_TEXTBOX_HPP

#include <string>
#include "ui/widget.hpp"
#include "ui/rounded_rect.hpp"
#include "ui/theme.hpp"

// A one-line text field: click it, then type. Used for player names.
class TextBox : public Widget {
private:
    RoundedRect box;
    sf::Text text;
    sf::Vector2f position;
    sf::Vector2f size;
    std::string value;
    std::size_t maxLength;
    bool focused;
    float caretTimer;

    bool contains(sf::Vector2i mouse) const;
    void refreshText();

public:
    TextBox(const sf::Font& font, sf::FloatRect area, const std::string& initial,
            std::size_t maxLength = 12);

    const std::string& getText() const;
    void setText(const std::string& newText);
    void setFocused(bool value);

    void draw(sf::RenderWindow& window) const override;
    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
};

#endif
