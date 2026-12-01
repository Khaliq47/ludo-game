#ifndef UI_SCORES_SCREEN_HPP
#define UI_SCORES_SCREEN_HPP

#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "ui/app_context.hpp"
#include "ui/screen.hpp"
#include "ui/widget.hpp"

// High scores: the ScoreBoard ranking (most wins first), read from scores.txt.
class ScoresScreen : public Screen {
private:
    AppContext& ctx;
    std::vector<std::unique_ptr<Widget>> widgets;
    std::vector<std::pair<std::string, int>> ranking;

    static void onBack(void* self);

public:
    explicit ScoresScreen(AppContext& context);

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) const override;
};

#endif
