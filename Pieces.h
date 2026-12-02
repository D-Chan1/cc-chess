//here we define all the pieces and give their own definitions for pseudolegal moves
#ifndef PIECES_H
#define PIECES_H

#include "Piece.h"

class King : public Piece {
    void addCastlingMoves(const Board& board, Square from, std::vector<Move>& moves) const; //add possible castling moves to be used in pseudoLegalMoves
public:
    explicit King(bool white) : Piece{white ? 'K' : 'k'} {}
    std::vector<Move> pseudoLegalMoves(const Board& board, Square from) const override;
    bool attacks(const Board& board, Square from, Square target) const override; //king attack range is different than moveset, which includes castling

    
};

class Queen : public Piece {
public:
    explicit Queen(bool white) : Piece{white ? 'Q' : 'q'} {}
    std::vector<Move> pseudoLegalMoves(const Board& board, Square from) const override;
};

class Rook : public Piece {
public:
    explicit Rook(bool white) : Piece{white ? 'R' : 'r'} {}
    std::vector<Move> pseudoLegalMoves(const Board& board, Square from) const override;
};

class Bishop : public Piece {
public:
    explicit Bishop(bool white) : Piece{white ? 'B' : 'b'} {}
    std::vector<Move> pseudoLegalMoves(const Board& board, Square from) const override;
};

class Knight : public Piece {
public:
    explicit Knight(bool white) : Piece{white ? 'N' : 'n'} {}
    std::vector<Move> pseudoLegalMoves(const Board& board, Square from) const override;
};

class Pawn : public Piece {
    // Adds the move, or four moves (Q, R, B, N) if it reaches the last rank assuming valid move
    void addPawnMove(Square from, Square to, int lastRank, std::vector<Move>& moves) const;
public:
    explicit Pawn(bool white) : Piece{white ? 'P' : 'p'} {}
    std::vector<Move> pseudoLegalMoves(const Board& board, Square from) const override;
    bool attacks(const Board& board, Square from, Square target) const override; //checking attack range is different than a pawn's moveset

};

#endif