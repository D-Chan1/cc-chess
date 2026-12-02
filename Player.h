//parent class for player, can be human or computer
#ifndef PLAYER_H
#define PLAYER_H

#include "Move.h"

class Board; 

class Player {
public:
    Player() = default;
    virtual ~Player() = default;

    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;
    Player(Player&&) = delete;
    Player& operator=(Player&&) = delete;

    virtual bool isHuman() const = 0;

    virtual bool chooseMove(Board& board, bool white, Move& chosen) const = 0;
};

class HumanPlayer : public Player {
public:
    bool isHuman() const override { return true; }
    bool chooseMove(Board&, bool, Move&) const override { return false; }
};

#endif