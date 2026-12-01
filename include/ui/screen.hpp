#ifndef UI_SCREEN_HPP
#define UI_SCREEN_HPP

#include <SFML/Graphics.hpp>

enum class ScreenId { NONE, MENU, GAME, SCORES, OVER, QUIT };

// CONCEPT: abstract class + polymorphism. App only knows this interface; each
// screen decides for itself what to draw and when to ask for another screen.
class Screen {
protected:
    ScreenId requested;                  // set by the screen when it wants to change

public:
    Screen() : requested(ScreenId::NONE) {}
    virtual ~Screen() {}

    virtual void handleEvent(const sf::Event& event) = 0;
    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow& window) const = 0;

    ScreenId nextScreen() const { return requested; }
};

#endif
