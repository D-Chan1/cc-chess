//substrategies for cpu
#ifndef STRATEGIES_H
#define STRATEGIES_H

#include "Strategy.h"

//a random legal move.
class Level1Strategy : public Strategy {
public:
    Move chooseMove(Board& board, bool white, const std::vector<Move>& legalMoves) const override;
};

// parent method for level2 and 3, which make moves that are a higher 'score'
class ScoringStrategy : public Strategy {
    
    //a higher scoring move is preferred. may try the move on the board, but must undo it before returning
    virtual int scoreMove(Board& board, bool white, const Move& move) const = 0;
public:
    Move chooseMove(Board& board, bool white, const std::vector<Move>& legalMoves) const override; //override 

};

// Level 2: subclass of ScoringStrategy. capturing moves and checks
class Level2Strategy : public ScoringStrategy {

    int scoreMove(Board& board, bool white, const Move& move) const override;
};

// Level 3 prefers avoiding capture, capturing moves and checks
class Level3Strategy : public ScoringStrategy {

    int scoreMove(Board& board, bool white, const Move& move) const override;
};

// Level 4is similar to Level 3's ideas, but weighing capturing pieces by value, valuing promotion and checkmate
class Level4Strategy : public ScoringStrategy {
    
    int scoreMove(Board& board, bool white, const Move& move) const override;
};
#endif