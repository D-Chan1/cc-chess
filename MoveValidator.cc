#include "MoveValidator.h"
#include "MoveRecord.h"
bool MoveValidator::isSquareAttacked(const Board& board, Square target, bool byWhite) {
    //go thru each squre  and see if a piece can attack the target square
    for (int rank = 0; rank < 8; ++rank) 
    {
        for (int file = 0; file < 8; ++file) 
        {
            Square from{file, rank};
            const Piece* piece = board.at(from);

            //check to see if the piece exists, matches the current player's color and if it can attack the target
            if (piece != nullptr && piece->isWhite() == byWhite && piece->attacks(board, from, target)) 
            {
                return true;
            }
        }
    }
    return false;
}

bool MoveValidator::isInCheck(const Board& board, bool white) {
    char kingLetter = white ? 'K' : 'k';
    for (int rank = 0; rank < 8; ++rank) {
        for (int file = 0; file < 8; ++file) {
            Square sq{file, rank};
            const Piece* piece = board.at(sq);
            if (piece != nullptr && piece->getLetter() == kingLetter) {
                return isSquareAttacked(board, sq, !white);
            }
        }
    }
    return false;   // no king on the board
}

bool MoveValidator::leavesKingInCheck(Board& board, const Move& move, bool white) {
    MoveRecord record;                  //create a record to pass to applyMove that can keep the current state of board
    board.applyMove(move, record);      // try the move
    bool inCheck = isInCheck(board, white); //see if this move casues check for current player's ow nking
    board.undoMove(record);             //undo it
    return inCheck;
}

//legal moves for a player based off board
std::vector<Move> MoveValidator::legalMoves(Board& board, bool white) {
    std::vector<Move> legal;

    for (int rank = 0; rank < 8; ++rank) 
    {
        for (int file = 0; file < 8; ++file) 
        {
            //examine the peice on this square
            Square from{file, rank};
            const Piece* piece = board.at(from);

            //make sure it's a piece matching current player color
            if (piece == nullptr || piece->isWhite() != white) continue;

            std::vector<Move> candidates = piece->pseudoLegalMoves(board, from);

            //add moves that don't cause check to self
            for (const Move& m : candidates) 
            {
                if (!leavesKingInCheck(board, m, white)) 
                {
                    legal.push_back(m);
                }
            }
        }
    }
    return legal;
}