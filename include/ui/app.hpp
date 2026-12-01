#ifndef UI_APP_HPP
#define UI_APP_HPP

#include <memory>
#include <SFML/Graphics.hpp>
#include "ui/app_context.hpp"
#include "ui/screen.hpp"

// The window, the shared AppContext and the current screen (CONCEPT: unique_ptr to a
// polymorphic base). run() is the main loop; screens ask for a change with nextScreen().
class App {
private:
    sf::RenderWindow window;
    AppContext ctx;
    std::unique_ptr<Screen> screen;
    float fade;                 // 1 right after a change, fades to 0 (a smooth cross-fade)

    void switchTo(ScreenId id);

public:
    App();                      // throws std::runtime_error if the font cannot be loaded
    int run();
};

#endif
