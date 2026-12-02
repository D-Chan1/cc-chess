#ifndef BOARD_H
#define BOARD_H

#include <iostream>
#include "Piece.h"
#include "Square.h"
#include "Move.h"
#include "MoveRecord.h"

class Board {

    Piece* grid_[8][8] = {};  // [rank] [file]
    bool hasEnPassant_ = false;
    Square enPassant_{0, 0};   // the square a pawn just skipped over with a two-square advance
public:
    Board() = default; //though i allow creating Board(), i need = default bcs once you have something like copy constructor it gets rid of C++'s default constructor so now i have to define one myself
    ~Board();

    // cpying a Board would copy the pointers, not the pieces, and two boards
    // would then delete the same pieces. = delete prevents C++ from copying at anytime. and the move and move assigmnet there because rule of big five
    Board(const Board&) = delete;
    Board& operator=(const Board&) = delete;
    Board(Board&&) = delete;
    Board& operator=(Board&&) = delete;

    const Piece* at(Square sq) const;      //return ptr to the  piece at a square. nullptr if empty or off the board
    void place(Square sq, Piece* piece);   //place a piece
    void remove(Square sq);                //deletes the piece on sq, if any
    void clear();                          //deletes all pieces
    void setupStandard();                   

    Piece* take(Square sq);                //removes the piece from sq and returns taken piece
    
    int count(char letter) const;          // how many pieces with this letter are on the board
    bool hasPawnOnEdgeRank() const;        //true if a pawn is on rank 1 or rank 8

    //Carries out a move plus other movements or results that may occur from it like captures (also en passant),
    // castling (moves the rook too), promotion
    // PRECONDITION: `move` must be a legal move. from a piece's pseudoLegalMoves/MoveValidator::legalMoves
    void applyMove(const Move& move, MoveRecord& record);
    void undoMove(MoveRecord& record);   // restores the board exactly as it was before applyMove

    bool hasEnPassantTarget() const { 
        return hasEnPassant_; 
    }
    Square enPassantTarget() const { 
        return enPassant_; 
    }
};

std::ostream& operator<<(std::ostream& os, const Board& board);

#endif