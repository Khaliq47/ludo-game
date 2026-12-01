// Ludo Arena - graphical front-end (SFML 3). The main() of the GUI program.
// Run it from the project folder so that "assets/" is found.
#include <exception>
#include <iostream>
#include "ui/app.hpp"

int main() {
    try {
        App app;
        return app.run();
    } catch (const std::exception& e) {           // last line of defence: show it, do not crash
        std::cerr << "Ludo Arena could not start: " << e.what() << "\n";
        return 1;
    }
}
