#include "Pieces.h"
#include "Board.h"
#include "MoveValidator.h"
using namespace std;

vector<Move> Rook::pseudoLegalMoves(const Board& board, Square from) const {
    vector<Move> moves;

    //go in the north,east,south,west and add pseudolegalmoves as you go
    addSlidingMoves(board, from, 1, 0, moves);    // right
    addSlidingMoves(board, from, -1, 0, moves);   // left
    addSlidingMoves(board, from, 0, 1, moves);    // up
    addSlidingMoves(board, from, 0, -1, moves);   // down
    return moves;
}

vector<Move> Bishop::pseudoLegalMoves(const Board& board, Square from) const {
    vector<Move> moves;
    // Up-left
    addSlidingMoves(board, from, -1, 1, moves);

    //Up-right
    addSlidingMoves(board, from, 1, 1, moves);

    //Down-left
    addSlidingMoves(board, from, -1, -1, moves);

    //Down-right
    addSlidingMoves(board, from, 1, -1, moves);
    return moves;
}

vector<Move> Queen::pseudoLegalMoves(const Board& board, Square from) const {
    vector<Move> moves;
       //diagonal
    addSlidingMoves(board, from, -1,  1, moves); 
    addSlidingMoves(board, from,  1,  1, moves); 
    addSlidingMoves(board, from, -1, -1, moves); 
    addSlidingMoves(board, from,  1, -1, moves); 

    //straight 
    addSlidingMoves(board, from,  0,  1, moves); 
    addSlidingMoves(board, from,  0, -1, moves); 
    addSlidingMoves(board, from,  1,  0, moves); 
    addSlidingMoves(board, from, -1,  0, moves); 
    return moves;
}

vector<Move> King::pseudoLegalMoves(const Board& board, Square from) const {
    vector<Move> moves;

    addStepMove(board, from, -1,  1, moves); 
    addStepMove(board, from,  0,  1, moves); 
    addStepMove(board, from,  1,  1, moves); 
    addStepMove(board, from, -1,  0, moves); 
    addStepMove(board, from,  1,  0, moves); 
    addStepMove(board, from, -1, -1, moves); 
    addStepMove(board, from,  0, -1, moves); 
    addStepMove(board, from,  1, -1, moves); 

    addCastlingMoves(board, from, moves);
    return moves;
}

// Adds possible castling moves (king moves two squares toward a rook, and Board::applyMove moves the rook)
void King::addCastlingMoves(const Board& board, Square from, vector<Move>& moves) const {
    int homeRank = isWhite() ? 0 : 7;

     //the king must never have moved and must be on e1/e8 (white/black). aka file index 4 and rank gotten from line above
    if (hasMoved() || from.file != 4 || from.rank != homeRank) return;   

    bool enemyIsWhite = !isWhite();
    if (MoveValidator::isSquareAttacked(board, from, enemyIsWhite)) return;   //cant castle out of check

    char rookLetter = isWhite() ? 'R' : 'r';

    // Try both sides castling. step +1 goes toward the h-file (kingside), -1 toward the a-file (queenside).
    for (int step = 1; step >= -1; step -= 2) // +1 = kingside, -1 = queenside
    {        
        int rookFile = (step == 1) ? 7 : 0;
        const Piece* rook = board.at(Square{rookFile, homeRank});

        //the rook no longer exists (captured), is the opponent's, or has moved, skip bcs castling not allowed
        if (rook == nullptr || rook->getLetter() != rookLetter || rook->hasMoved()) continue;

        bool pathClear = true; // assume nothing between the king and the rook

        //check the path for obstacle pieces
        for (int file = from.file + step; file != rookFile; file += step) 
        {
            //path is not clear if board has a piece at this square
            if (board.at(Square{file, homeRank}) != nullptr) {pathClear = false;}
        }

        //skip this move bcs cant castle with obstacles
        if (!pathClear) continue;

        //castling allows king to move 2 squares so
        Square crossed{from.file + step, homeRank};      // the square the king passes over
        Square landing{from.file + 2 * step, homeRank};  // where the king ends up

        //you cant castle through a square that would cause check, nor can you castle into a check so skip if thee happen
        if (MoveValidator::isSquareAttacked(board, crossed, enemyIsWhite)) continue;
        if (MoveValidator::isSquareAttacked(board, landing, enemyIsWhite)) continue;

        //add this castling move if it passed all checks
        moves.push_back(Move{from, landing});
    }
}


vector<Move> Knight::pseudoLegalMoves(const Board& board, Square from) const {
    vector<Move> moves;
    addStepMove(board, from,  2,  1, moves);
    addStepMove(board, from,  2, -1, moves);
    addStepMove(board, from, -2,  1, moves);
    addStepMove(board, from, -2, -1, moves);

    // Move 2 ranks vertically, 1 file horizontally
    addStepMove(board, from,  1,  2, moves);
    addStepMove(board, from,  1, -2, moves);
    addStepMove(board, from, -1,  2, moves);
    addStepMove(board, from, -1, -2, moves);
    return moves;
}

vector<Move> Pawn::pseudoLegalMoves(const Board& board, Square from) const {
    vector<Move> moves;
    int forward = isWhite() ? 1 : -1;
    int startRank = isWhite() ? 1 : 6;
    int lastRank = isWhite() ? 7 : 0;

    // One step forward onto an empty square, and two from the starting rank.
    Square one{from.file, from.rank + forward};

    //a valid move for a pawn is moving up one onto an empty square (it can't capture through this tho)
    if (one.isValid() && board.at(one) == nullptr) 
    {
        addPawnMove(from, one, lastRank, moves);

        //check if the two step move is legal here since we're already checking if the 1 step move was fine
        //use start rank instead of a "has moved" so pawns placed by setup mode behave correctly too
        Square two{from.file, from.rank + 2 * forward};

        if (from.rank == startRank && two.isValid() && board.at(two) == nullptr) {
            moves.push_back(Move{from, two});
        }
    }

    //diag capture is legal moves too. 
    Square leftDiagonal{from.file - 1, from.rank + forward};

    if (leftDiagonal.isValid()) {
        const Piece* target = board.at(leftDiagonal);

        if (target != nullptr && target->isWhite() != isWhite()) {
            addPawnMove(from, leftDiagonal, lastRank, moves);
        }
    }

    // Diagonal capture to the right
    Square rightDiagonal{from.file + 1, from.rank + forward};

    if (rightDiagonal.isValid()) {
        const Piece* target = board.at(rightDiagonal);

        if (target != nullptr && target->isWhite() != isWhite()) {
            addPawnMove(from, rightDiagonal, lastRank, moves);
        }
    }

    // En passant allows a new movement, diagonal onto an empty
    if (board.hasEnPassantTarget()) {
        Square target = board.enPassantTarget();

        if (target.rank == from.rank + forward && (target.file == from.file + 1 || target.file == from.file - 1)) 
        {
            moves.push_back(Move{from, target});
        }
    }
    return moves;
}

void Pawn::addPawnMove(Square from, Square to, int lastRank, vector<Move>& moves) const {
    //add the move forward involving promotion if the to.rank would be the final rank
    if (to.rank == lastRank) 
    {
        moves.push_back(Move{from, to, 'Q'});
        moves.push_back(Move{from, to, 'R'});
        moves.push_back(Move{from, to, 'B'});
        moves.push_back(Move{from, to, 'N'});
    } 
    else 
    {
        //the only move a pawn can make is go forward
        moves.push_back(Move{from, to});
    }
}
bool King::attacks(const Board&, Square from, Square target) const {
    
    int dFile = target.file - from.file;
    int dRank = target.rank - from.rank;

    //make sure not attacking same square (target-from = 0), make sure file is -1 or 1, and rank is -1 or 1
    return !(dFile == 0 && dRank == 0) && dFile >= -1 && dFile <= 1 && dRank >= -1 && dRank <= 1;
}

// pawn's attack range is different than moveset so finding whether it can attack the target is defined a lil diff
bool Pawn::attacks(const Board&, Square from, Square target) const {
    
    int forward = isWhite() ? 1 : -1;

    return target.rank == from.rank + forward && (target.file == from.file + 1 || target.file == from.file - 1);
}