#ifndef PIECE_H
#define PIECE_H

#include <vector>
#include "Move.h"

class Board;   // forward declaration instead of #include <Board.h" is better? Piece.h only needs the name

class Piece {
    
    char letter_;  // uppercase = white, lowercase = black. rbnkqp
    bool hasMoved_ = false;   // needed for castling but not pawn 2 step (uses its rank instead)
public:
    explicit Piece(char letter) : letter_{letter} {}
    virtual ~Piece() = default;

    Piece(const Piece&) = delete;
    Piece& operator=(const Piece&) = delete;
    Piece(Piece&&) = delete;
    Piece& operator=(Piece&&) = delete;

    char getLetter() const { return letter_; }
    bool isWhite() const { return letter_ >= 'A' && letter_ <= 'Z'; }

    //Every move this piece could make from `from`, following only its own
    // moveset. doesnt check whether the move leaves its king in check.
    virtual std::vector<Move> pseudoLegalMoves(const Board& board, Square from) const = 0;
    
    // could this piece capture an enemy piece standing on target?
    //will be overriden by pieces whose attacks differ from their moveset (pawn and king)
    virtual bool attacks(const Board& board, Square from, Square target) const;

    bool hasMoved() const { return hasMoved_; }
    void setMoved(bool moved) { hasMoved_ = moved; }

protected:
    //walks in direction (dFile, dRank) until blocked and adds to moves each reachable square
    // blocked also means sqaure w enemy piece, in which it will consider it a reachable square. (0, 0) is not a direction.
    void addSlidingMoves(const Board& board, Square from, int dFile, int dRank, std::vector<Move>& moves) const;

    //adds one move (from + (dFile, dRank)) 
    void addStepMove(const Board& board, Square from, int dFile, int dRank, std::vector<Move>& moves) const;

};

#endif