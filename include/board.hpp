#ifndef BOARD_HPP
#define BOARD_HPP

#include <iostream>
#include <set>
#include <string>
#include "types.hpp"

class Token;
class Player;

class Board {
private:
    std::set<int> safeCells;      // CONCEPT: STL set (replaces bool safeCell[52])
    int startCells[4];   

    std::string cellText(int cell, const Player* const players[], int numPlayers) const;
    void drawTrack(const Player* const players[], int numPlayers) const;

public:
    Board();                    
    ~Board();               

    Board& markSafe(int cell);   // throws InvalidInputException if cell not 0..51
    bool isSafe(int cell) const;
    int getStartCell(int colour) const;

    // players is an array of pointers (the Game keeps unique_ptr<Player>, polymorphic players)
    int checkCapture(const Token& mover, Player* const players[], int numPlayers) const;

    void display() const;      
    void display(const Player& player) const;                    
    void display(const Player* const players[], int numPlayers) const; 

    friend std::ostream& operator<<(std::ostream& out, const Board& board);
};

#endif