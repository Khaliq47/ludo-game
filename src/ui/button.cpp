#include "ui/button.hpp"
#include <algorithm>

Button::Button(const sf::Font& font, const std::string& text, sf::FloatRect area,
               ButtonCallback callback, void* data, ButtonStyle buttonStyle)
    : shadow(area.size, Theme::radius), face(area.size, Theme::radius),
      label(font, text, Theme::bodySize),
      position(area.position), size(area.size),
      onClick(callback), userData(data), style(buttonStyle),
      hovered(false), pressed(false), enabled(true), hoverAmount(0.f),
      topColour(Theme::gold), bottomColour(Theme::goldDark) {
    shadow.setFillColor(sf::Color(0, 0, 0, 140));
    face.setFillColor(sf::Color::Transparent);
    face.setOutlineThickness(1.5f);

    sf::FloatRect b = label.getLocalBounds();
    label.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
    applyVisuals();
}

bool Button::contains(sf::Vector2i mouse) const {
    sf::Vector2f p(static_cast<float>(mouse.x), static_cast<float>(mouse.y));
    return sf::FloatRect(position, size).contains(p);
}

void Button::applyVisuals() {
    sf::Color top, bottom, topHi, bottomHi, textColour, outline;
    switch (style) {
        case ButtonStyle::SECONDARY:
            top = sf::Color(40, 40, 44);    bottom = sf::Color(22, 22, 25);
            topHi = sf::Color(66, 58, 42);  bottomHi = sf::Color(36, 31, 20);
            textColour = Theme::goldLight;  outline = sf::Color(160, 126, 52);
            break;
        case ButtonStyle::DANGER:
            top = sf::Color(214, 52, 60);   bottom = sf::Color(128, 16, 24);
            topHi = sf::Color(240, 84, 90); bottomHi = sf::Color(160, 26, 34);
            textColour = Theme::text;       outline = sf::Color(255, 150, 150, 140);
            break;
        default:   // PRIMARY: metallic gold
            top = sf::Color(244, 196, 72);  bottom = sf::Color(176, 124, 24);
            topHi = sf::Color(255, 226, 132); bottomHi = sf::Color(214, 158, 42);
            textColour = Theme::onGold;     outline = sf::Color(255, 226, 140);
            break;
    }

    topColour    = Theme::lerp(top, topHi, hoverAmount);
    bottomColour = Theme::lerp(bottom, bottomHi, hoverAmount);
    if (pressed) {
        topColour    = Theme::lerp(topColour, sf::Color::Black, 0.22f);
        bottomColour = Theme::lerp(bottomColour, sf::Color::Black, 0.22f);
    }
    if (!enabled) {
        topColour = sf::Color(52, 52, 56);
        bottomColour = sf::Color(36, 36, 40);
        textColour = Theme::textDim;
        outline = sf::Color(70, 70, 76);
    }

    // the button rises slightly on hover and sinks when pressed
    float lift = enabled ? (-3.f * hoverAmount + (pressed ? 4.f : 0.f)) : 0.f;

    face.setOutlineColor(outline);
    face.setPosition({position.x, position.y + lift});
    shadow.setPosition({position.x, position.y + 6.f});

    label.setFillColor(textColour);
    label.setPosition({position.x + size.x / 2.f, position.y + size.y / 2.f + lift});
}

void Button::setText(const std::string& text) {
    label.setString(text);
    sf::FloatRect b = label.getLocalBounds();
    label.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
    applyVisuals();
}

void Button::setStyle(ButtonStyle newStyle) {
    style = newStyle;
    applyVisuals();
}

void Button::setEnabled(bool value) {
    enabled = value;
    if (!enabled) { hovered = false; pressed = false; }
    applyVisuals();
}

bool Button::isEnabled() const {
    return enabled;
}

void Button::update(float dt) {
    float target = hovered ? 1.f : 0.f;
    hoverAmount += (target - hoverAmount) * std::min(1.f, dt * 14.f);   // smooth easing
    applyVisuals();
}

void Button::draw(sf::RenderWindow& window) const {
    if (enabled) window.draw(shadow);
    drawGradient(window, face, topColour, bottomColour);   // metallic fill
    window.draw(face);                                     // outline
    window.draw(label);
}

void Button::handleEvent(const sf::Event& event) {
    if (!enabled) return;

    if (const auto* moved = event.getIf<sf::Event::MouseMoved>()) {
        hovered = contains(moved->position);
    } else if (const auto* down = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (down->button == sf::Mouse::Button::Left && contains(down->position)) {
            pressed = true;
        }
    } else if (const auto* up = event.getIf<sf::Event::MouseButtonReleased>()) {
        if (up->button == sf::Mouse::Button::Left) {
            // a click = press and release both inside the button
            if (pressed && contains(up->position) && onClick != nullptr) {
                onClick(userData);       // call the function pointer
            }
            pressed = false;
        }
    }
}
