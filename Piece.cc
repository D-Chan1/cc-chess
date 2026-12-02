#include "Piece.h"
#include "Board.h"

void Piece::addSlidingMoves(const Board& board, Square from, int dFile, int dRank,  std::vector<Move>& moves) const {
    
    if (dFile == 0 && dRank == 0) return;   // causes loop forever

    Square to{from.file + dFile, from.rank + dRank};

    while (to.isValid()) 
    {
        const Piece* occupant = board.at(to);
        if (occupant == nullptr) 
        {
            moves.push_back(Move{from, to});          // square is vacant so reachable
        } 
        else 
        {
            //square occupied. it is reachable if capturable ie diff color
            if (occupant->isWhite() != isWhite()) 
            {
                moves.push_back(Move{from, to});     
            }
            return;                                  
        }
        to.file += dFile;
        to.rank += dRank;
    }

    //to get here means reached end of the board
}

void Piece::addStepMove(const Board& board, Square from, int dFile, int dRank, std::vector<Move>& moves) const {
    
    Square to{from.file + dFile, from.rank + dRank};
    if (!to.isValid()) return;

    const Piece* occupant = board.at(to);
    if (occupant == nullptr || occupant->isWhite() != isWhite()) 
    {
        moves.push_back(Move{from, to}); //reachable if vacant or can capture
    }
}

bool Piece::attacks(const Board& board, Square from, Square target) const {
    std::vector<Move> moves = pseudoLegalMoves(board, from);
    
    for (const Move& m : moves) 
    {
        if (m.to == target) return true;
    }
    return false;
}