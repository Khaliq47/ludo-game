#include "ui/textbox.hpp"
#include <cmath>

TextBox::TextBox(const sf::Font& font, sf::FloatRect area, const std::string& initial,
                 std::size_t maxLen)
    : box(area.size, Theme::radius - 2.f), text(font, initial, Theme::bodySize - 2),
      position(area.position), size(area.size), value(initial), maxLength(maxLen),
      focused(false), caretTimer(0.f) {
    box.setPosition(position);
    box.setFillColor(sf::Color(10, 10, 13));
    box.setOutlineThickness(1.5f);
    box.setOutlineColor(Theme::border);
    text.setFillColor(Theme::text);
    refreshText();
}

bool TextBox::contains(sf::Vector2i mouse) const {
    sf::Vector2f p(static_cast<float>(mouse.x), static_cast<float>(mouse.y));
    return sf::FloatRect(position, size).contains(p);
}

void TextBox::refreshText() {
    text.setString(value);
    sf::FloatRect b = text.getLocalBounds();
    text.setOrigin({0.f, b.position.y + b.size.y / 2.f});
    if (value.empty()) text.setOrigin({0.f, text.getCharacterSize() * 0.35f});
    text.setPosition({position.x + 14.f, position.y + size.y / 2.f});
}

const std::string& TextBox::getText() const {
    return value;
}

void TextBox::setText(const std::string& newText) {
    value = newText.substr(0, maxLength);
    refreshText();
}

void TextBox::setFocused(bool v) {
    focused = v;
    caretTimer = 0.f;
    box.setOutlineColor(focused ? Theme::goldLight : Theme::border);
}

void TextBox::update(float dt) {
    caretTimer += dt;
}

void TextBox::draw(sf::RenderWindow& window) const {
    window.draw(box);
    window.draw(text);

    // blinking caret after the last character
    if (focused && std::fmod(caretTimer, 1.0f) < 0.55f) {
        sf::FloatRect b = text.getGlobalBounds();
        float x = value.empty() ? position.x + 14.f : b.position.x + b.size.x + 3.f;
        sf::RectangleShape caret({2.f, size.y * 0.5f});
        caret.setPosition({x, position.y + size.y * 0.25f});
        caret.setFillColor(Theme::goldLight);
        window.draw(caret);
    }
}

void TextBox::handleEvent(const sf::Event& event) {
    if (const auto* down = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (down->button == sf::Mouse::Button::Left) {
            setFocused(contains(down->position));
        }
    } else if (const auto* typed = event.getIf<sf::Event::TextEntered>()) {
        if (!focused) return;
        char32_t c = typed->unicode;
        if (c == 8) {                                   // backspace
            if (!value.empty()) value.pop_back();
        } else if (c >= 32 && c < 127 && value.size() < maxLength) {
            value.push_back(static_cast<char>(c));
        }
        refreshText();
        caretTimer = 0.f;
    } else if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (focused && (key->code == sf::Keyboard::Key::Enter ||
                        key->code == sf::Keyboard::Key::Escape)) {
            setFocused(false);
        }
    }
}
