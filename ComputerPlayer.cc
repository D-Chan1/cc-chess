#include "ComputerPlayer.h"
#include "MoveValidator.h"

bool ComputerPlayer::chooseMove(Board& board, bool white, Move& chosen) const {
    std::vector<Move> legal = MoveValidator::legalMoves(board, white);
    if (legal.empty()) return false;
    chosen = strategy_->chooseMove(board, white, legal);
    return true;
}