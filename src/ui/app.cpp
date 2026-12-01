#include "ui/app.hpp"
#include <algorithm>
#include <optional>
#include <stdexcept>
#include "ui/game_screen.hpp"
#include "ui/menu_screen.hpp"
#include "ui/over_screen.hpp"
#include "ui/scores_screen.hpp"
#include "ui/theme.hpp"

namespace {

sf::ContextSettings smoothEdges() {
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 8;
    return settings;
}

}

App::App()
    : window(sf::VideoMode({static_cast<unsigned int>(Theme::windowWidth),
                            static_cast<unsigned int>(Theme::windowHeight)}),
             "Ludo Arena", sf::Style::Titlebar | sf::Style::Close, sf::State::Windowed, smoothEdges()),
      fade(1.f) {
    window.setFramerateLimit(60);
    if (!Theme::loadFonts(ctx.regular, ctx.bold)) {
        throw std::runtime_error("Could not load a font. Run the game from the project folder "
                                 "(assets/arial.ttf is needed).");
    }
    screen = std::make_unique<MenuScreen>(ctx);
}

void App::switchTo(ScreenId id) {
    switch (id) {
        case ScreenId::MENU:   screen = std::make_unique<MenuScreen>(ctx);   break;
        case ScreenId::GAME:   screen = std::make_unique<GameScreen>(ctx);   break;
        case ScreenId::SCORES: screen = std::make_unique<ScoresScreen>(ctx); break;
        case ScreenId::OVER:   screen = std::make_unique<OverScreen>(ctx);   break;
        case ScreenId::QUIT:   window.close();                               break;
        case ScreenId::NONE:                                                 break;
    }
    fade = 1.f;
}

int App::run() {
    sf::Clock clock;
    while (window.isOpen()) {
        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else {
                screen->handleEvent(*event);              // virtual call
            }
        }
        if (!window.isOpen()) break;

        const float dt = std::min(clock.restart().asSeconds(), 0.1f);
        screen->update(dt);                               // virtual call

        const ScreenId next = screen->nextScreen();
        if (next != ScreenId::NONE) {
            switchTo(next);
            if (!window.isOpen()) break;
        }

        window.clear();
        screen->draw(window);                             // virtual call

        if (fade > 0.f) {                                 // fade in from black after a change
            fade -= dt * 3.5f;
            sf::RectangleShape veil({static_cast<float>(Theme::windowWidth),
                                     static_cast<float>(Theme::windowHeight)});
            veil.setFillColor(sf::Color(0, 0, 0, static_cast<std::uint8_t>(std::max(0.f, fade) * 255.f)));
            window.draw(veil);
        }
        window.display();
    }
    return 0;
}
