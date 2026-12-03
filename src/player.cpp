#include "player.hpp"
#include "rules.hpp"
using namespace std;

static const char* COLOUR_NAMES[4] = { "RED", "GREEN", "YELLOW", "BLUE" };

Player::Player(const string& name, int colour)
    : name(name), colour(colour), finishedCount(0) {
    for (int i = 0; i < TOKENS_PER_PLAYER; i++)
        tokens[i] = Token(i + 1, colour);
}

Player::~Player() {
    if (!name.empty())
        cout << "[Player " << name << " destroyed]\n";
}

bool Player::isBot() const {
    return false;
}

int Player::hint(int) const {
    return -1;
}

Token& Player::operator[](int i) {
    // CONCEPT: exception handling - a bad index is an error, not a silent fallback
    if (i < 0 || i >= TOKENS_PER_PLAYER)
        throw InvalidInputException("token index " + to_string(i) + " is not in 0..3");
    return tokens[i];
}

const Token& Player::operator[](int i) const {
    if (i < 0 || i >= TOKENS_PER_PLAYER)
        throw InvalidInputException("token index " + to_string(i) + " is not in 0..3");
    return tokens[i];
}

bool Player::hasWon() const {
    return finishedCount == TOKENS_PER_PLAYER;
}

void Player::tokenFinished() {
    if (finishedCount < TOKENS_PER_PLAYER) finishedCount++;
}

bool Player::canMove(int index, int roll) const {
    if (index < 0 || index >= TOKENS_PER_PLAYER) return false;
    return tokenCanMove(tokens[index], roll);
}

bool Player::canMoveAny(int roll) const {
    for (int i = 0; i < TOKENS_PER_PLAYER; i++)
        if (canMove(i, roll)) return true;
    return false;
}

string Player::getName() const { return name; }
int Player::getColour() const { return colour; }
int Player::getFinishedCount() const { return finishedCount; }

string Player::getColourName() const {
    return COLOUR_NAMES[((colour % 4) + 4) % 4];
}

// CONCEPT: Printable - the same text is used by operator<<
void Player::print(ostream& out) const {
    out << getColourName() << " (" << name << ")\n";
    for (int i = 0; i < TOKENS_PER_PLAYER; i++)
        out << "  " << tokens[i] << "\n";
}

// CONCEPT: Serializable + file handling.
// Format: the name on its own line, then "colour finishedCount", then one line per token.
void Player::save(ostream& out) const {
    out << name << '\n';
    out << colour << ' ' << finishedCount << '\n';
    for (int i = 0; i < TOKENS_PER_PLAYER; i++)
        tokens[i].save(out);
}

void Player::load(istream& in) {
    string loadedName;
    if (!getline(in, loadedName))
        throw FileException("player name is missing");

    int loadedColour = 0, loadedFinished = 0;
    if (!(in >> loadedColour >> loadedFinished))
        throw FileException("player colour and finished count are missing");
    if (loadedColour < 0 || loadedColour > 3 || loadedFinished < 0 || loadedFinished > TOKENS_PER_PLAYER)
        throw FileException("player data is out of range");

    // read into temporaries first, so a damaged file leaves this player unchanged
    Token loadedTokens[TOKENS_PER_PLAYER];
    for (int i = 0; i < TOKENS_PER_PLAYER; i++) {
        loadedTokens[i].load(in);
        if (!in)
            throw FileException("token data of player " + loadedName + " is damaged");
    }

    name = loadedName;
    colour = loadedColour;
    finishedCount = loadedFinished;
    for (int i = 0; i < TOKENS_PER_PLAYER; i++)
        tokens[i] = loadedTokens[i];
}

ostream& operator<<(ostream& out, const Player& p) {
    p.print(out);
    return out;
}
