#include "ui/theme.hpp"
#include <algorithm>
#include <filesystem>

namespace Theme {

sf::Color lerp(sf::Color a, sf::Color b, float t) {
    t = std::max(0.f, std::min(1.f, t));
    auto mix = [t](std::uint8_t x, std::uint8_t y) {
        return static_cast<std::uint8_t>(x + (y - x) * t);
    };
    return sf::Color(mix(a.r, b.r), mix(a.g, b.g), mix(a.b, b.b), mix(a.a, b.a));
}

sf::Color playerColour(int colourIndex) {
    switch (colourIndex) {
        case 0:  return playerRed;
        case 1:  return playerGreen;
        case 2:  return playerYellow;
        default: return playerBlue;
    }
}

bool loadFonts(sf::Font& regular, sf::Font& bold) {
    const char* regularFiles[] = {
        "assets/ui_regular.ttf", "C:/Windows/Fonts/segoeui.ttf", "assets/arial.ttf"
    };
    const char* boldFiles[] = {
        "assets/ui_bold.ttf", "C:/Windows/Fonts/segoeuib.ttf", "C:/Windows/Fonts/arialbd.ttf",
        "assets/arial.ttf"
    };

    // only try files that exist, so a missing optional font does not print errors
    bool okRegular = false;
    for (const char* f : regularFiles) {
        if (std::filesystem::exists(f) && regular.openFromFile(f)) { okRegular = true; break; }
    }
    bool okBold = false;
    for (const char* f : boldFiles) {
        if (std::filesystem::exists(f) && bold.openFromFile(f)) { okBold = true; break; }
    }
    return okRegular && okBold;
}

void drawBackground(sf::RenderTarget& target) {
    sf::Vector2f s(target.getSize());
    sf::VertexArray bg(sf::PrimitiveType::TriangleStrip, 4);
    bg[0].position = {0.f, 0.f};  bg[0].color = bgTop;
    bg[1].position = {s.x, 0.f};  bg[1].color = bgTop;
    bg[2].position = {0.f, s.y};  bg[2].color = bgBottom;
    bg[3].position = {s.x, s.y};  bg[3].color = bgBottom;
    target.draw(bg);
}

void drawGlow(sf::RenderTarget& target, sf::Vector2f centre, float radius, sf::Color colour) {
    const int steps = 20;
    sf::CircleShape c(1.f, 64);
    c.setFillColor(colour);
    for (int i = 0; i < steps; i++) {
        float r = radius * (1.f - static_cast<float>(i) / steps);
        c.setRadius(r);
        c.setOrigin({r, r});
        c.setPosition(centre);
        target.draw(c);
    }
}

void drawDivider(sf::RenderTarget& target, float centreX, float y, float width, sf::Color colour) {
    sf::Color clear(colour.r, colour.g, colour.b, 0);
    float l = centreX - width / 2.f, r = centreX + width / 2.f;
    sf::VertexArray line(sf::PrimitiveType::TriangleStrip, 6);
    line[0].position = {l, y};           line[0].color = clear;
    line[1].position = {l, y + 2.f};     line[1].color = clear;
    line[2].position = {centreX, y};     line[2].color = colour;
    line[3].position = {centreX, y + 2.f}; line[3].color = colour;
    line[4].position = {r, y};           line[4].color = clear;
    line[5].position = {r, y + 2.f};     line[5].color = clear;
    target.draw(line);
}

}
