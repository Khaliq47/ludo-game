#ifndef UI_OVER_SCREEN_HPP
#define UI_OVER_SCREEN_HPP

#include <memory>
#include <string>
#include <vector>
#include "ui/app_context.hpp"
#include "ui/screen.hpp"
#include "ui/widget.hpp"

// Game over: the winner, the standings, and what to do next. The win is
// written to the ScoreBoard (scores.txt) when this screen is created.
class OverScreen : public Screen {
private:
    struct Confetti { float x, y, speed, drift, spin, angle, size; sf::Color colour; };

    AppContext& ctx;
    std::vector<std::unique_ptr<Widget>> widgets;
    std::vector<Confetti> confetti;
    std::string winnerName;
    int winnerColour;
    float time;

    void playAgain();

    static void onAgain(void* self);
    static void onMenu(void* self);
    static void onScores(void* self);

public:
    explicit OverScreen(AppContext& context);

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) const override;
};

#endif
