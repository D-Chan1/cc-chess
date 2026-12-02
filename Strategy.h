//strategy parent class to be used for cpu
#ifndef STRATEGY_H
#define STRATEGY_H

#include <vector>
#include "Board.h"
#include "Move.h"

//Decides which move a computer player makes
class Strategy {
public:
    Strategy() = default;
    virtual ~Strategy() = default;

    Strategy(const Strategy&) = delete;
    Strategy& operator=(const Strategy&) = delete;
    Strategy(Strategy&&) = delete;
    Strategy& operator=(Strategy&&) = delete;

    // Picks one from legalMoves for the player of the given colour.
    virtual Move chooseMove(Board& board, bool white, const std::vector<Move>& legalMoves) const = 0;
};

#endif