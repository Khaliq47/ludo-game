#include "utils.hpp"
#include "player.hpp"
#include <iostream>
#include <limits>
#include <cstdlib>
using namespace std;

int readInt(const string& prompt, int low, int high) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= low && value <= high) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a number from " << low << " to " << high << ".\n";
    }
}

int humanChoice(const Player& p, int roll) {
    if (!p.canMoveAny(roll)) return -1;
    int choice;
    while (true) {
        cout << p.getName() << ", move which token (1-4)? ";
        if (!(cin >> choice)) {
            if (cin.eof()) exit(0);        // input closed: stop, like readInt (returning -1 would loop forever)
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number from 1 to 4.\n";
            continue;
        }
        if (choice < 1 || choice > 4) {
            cout << "Token number must be between 1 and 4.\n";
            continue;
        }
        if (!p.canMove(choice - 1, roll)) {
            cout << "Token " << choice << " cannot move with this roll. Pick another.\n";
            continue;
        }
        return choice - 1;
    }
}
