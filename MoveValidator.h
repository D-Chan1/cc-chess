#ifndef MOVEVALIDATOR_H
#define MOVEVALIDATOR_H

#include <vector>
#include "Board.h"
#include "Move.h"

class MoveValidator {
    
    static bool leavesKingInCheck(Board& board, const Move& move, bool white);
public:
    // return wheter any piece of the given colour attack `target`
    static bool isSquareAttacked(const Board& board, Square target, bool byWhite);

    // return wheteger the king of the given colour under attack. false if that color has no king
    static bool isInCheck(const Board& board, bool white);

    // Every fully legal move for the given colour. bnoard not const bcs we're going to try moves on the board itself, see
    //if valid, then undo
    static std::vector<Move> legalMoves(Board& board, bool white);

};

#endif