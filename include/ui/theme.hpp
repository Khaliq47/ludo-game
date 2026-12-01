#ifndef UI_THEME_HPP
#define UI_THEME_HPP

#include <SFML/Graphics.hpp>

// One place for every colour and size used by the GUI, so the whole
// look can be changed by editing this file only.
// Theme: "black and gold" with glassy water droplets.
namespace Theme {

    // ---- background ----
    inline const sf::Color bgTop      (5, 5, 7);
    inline const sf::Color bgBottom   (22, 16, 8);

    // ---- surfaces (dark glass) ----
    inline const sf::Color surface    (14, 14, 17, 238);
    inline const sf::Color surfaceHi  (28, 27, 31);
    inline const sf::Color border     (150, 118, 48, 170);

    // ---- text ----
    inline const sf::Color text       (246, 240, 226);
    inline const sf::Color textDim    (158, 148, 128);

    // ---- gold ----
    inline const sf::Color gold       (230, 176, 52);
    inline const sf::Color goldLight  (255, 218, 112);
    inline const sf::Color goldDark   (168, 118, 22);
    inline const sf::Color onGold     (26, 17, 4);        // dark text used on gold

    // ---- other ----
    inline const sf::Color danger     (196, 40, 48);
    inline const sf::Color disabled   (44, 44, 48);
    inline const sf::Color success    (80, 200, 120);

    // ---- player colours (index = Colour enum: RED, GREEN, YELLOW, BLUE) ----
    inline const sf::Color playerRed    (239, 83, 80);
    inline const sf::Color playerGreen  (67, 190, 110);
    inline const sf::Color playerYellow (250, 204, 21);
    inline const sf::Color playerBlue   (59, 130, 246);

    // ---- window ----
    const int windowWidth  = 1000;
    const int windowHeight = 700;

    // ---- sizes ----
    const float radius      = 12.f;     // corner radius of buttons
    const float panelRadius = 22.f;     // corner radius of cards
    const unsigned titleSize  = 58;
    const unsigned headSize   = 30;
    const unsigned bodySize   = 22;
    const unsigned smallSize  = 16;

    // linear blend of two colours, t = 0 gives a, t = 1 gives b
    sf::Color lerp(sf::Color a, sf::Color b, float t);

    sf::Color playerColour(int colourIndex);

    // Loads a regular and a bold font. Tries assets/ first, then Windows fonts.
    bool loadFonts(sf::Font& regular, sf::Font& bold);

    // Vertical black-to-warm-brown gradient behind everything.
    void drawBackground(sf::RenderTarget& target);

    // Soft round spotlight (many faint circles stacked). colour.a = strength of each layer.
    void drawGlow(sf::RenderTarget& target, sf::Vector2f centre, float radius, sf::Color colour);

    // Thin horizontal line that fades out at both ends.
    void drawDivider(sf::RenderTarget& target, float centreX, float y, float width, sf::Color colour);
}

#endif
