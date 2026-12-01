#ifndef UI_MENU_SCREEN_HPP
#define UI_MENU_SCREEN_HPP

#include <memory>
#include <vector>
#include "ui/app_context.hpp"
#include "ui/button.hpp"
#include "ui/label.hpp"
#include "ui/screen.hpp"
#include "ui/textbox.hpp"

// Start screen: number of players, a name and a type for each, dice, rules,
// then Start / Load / High scores / Quit.
class MenuScreen : public Screen {
private:
    struct Hook { MenuScreen* self; int arg; };      // lets one callback serve many buttons

    AppContext& ctx;
    std::vector<std::unique_ptr<Widget>> widgets;    // always visible, in drawing order
    std::unique_ptr<TextBox> nameBox[4];             // one row per player
    std::unique_ptr<Button> typeButton[4];
    Button* playersButton[2];                        // "2 Players" / "4 Players" (owned by widgets)
    Button* diceButton;
    Button* rulesButton;
    Label* noticeLabel;
    std::unique_ptr<Label> hintLabel;                // only shown for 2-player games
    Hook hooks[12];

    void refresh();                                  // update button texts and styles
    void setPlayers(int count);
    void cycleType(int row);
    void toggleDice();
    void toggleRules();
    void start();
    void load();
    void showNotice(const std::string& text);

    static void onPlayers(void* hook);
    static void onType(void* hook);
    static void onDice(void* hook);
    static void onRules(void* hook);
    static void onStart(void* hook);
    static void onLoad(void* hook);
    static void onScores(void* hook);
    static void onQuit(void* hook);

public:
    explicit MenuScreen(AppContext& context);

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& window) const override;
};

#endif
