#include "PieceCreator.h"
#include "Pieces.h"

Piece* makePiece(char letter) {
    switch (letter) {
        case 'K': return new King(true);
        case 'k': return new King(false);
        case 'Q': return new Queen(true);
        case 'q': return new Queen(false);
        case 'R': return new Rook(true);
        case 'r': return new Rook(false);
        case 'B': return new Bishop(true);
        case 'b': return new Bishop(false);
        case 'N': return new Knight(true);
        case 'n': return new Knight(false);
        case 'P': return new Pawn(true);
        case 'p': return new Pawn(false);
        default:  return nullptr;
    }
}