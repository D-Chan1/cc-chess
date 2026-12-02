#ifndef MOVERECORD_H
#define MOVERECORD_H

#include "Move.h"
#include "Piece.h"

// Everything needed to undo one move. Filled in by Board::applyMove and consumed by
// Board::undoMove. It temporarily OWNS the piece the move captured and, for a promotion,
// the pawn that was replaced. If the move is never undone, the destructor deletes them.
class MoveRecord {
    friend class Board;   // only Board reads and writes these

    Move move_{};
    Piece* captured_ = nullptr;        // piece removed by the move (capture or en passant)
    Square capturedSquare_{0, 0};      // where that piece was standing
    Piece* promotedPawn_ = nullptr;    // for promotion: the pawn that was replaced
    bool moverHadMoved_ = false;       // the mover's hasMoved flag before the move
    bool castled_ = false;
    Square rookFrom_{0, 0};
    Square rookTo_{0, 0};
    bool oldHasEnPassant_ = false;
    Square oldEnPassant_{0, 0};
public:
    MoveRecord() = default;
    ~MoveRecord() {
        delete captured_;
        delete promotedPawn_;
    }

    // Rule of five: owns raw pointers, so copying and moving are forbidden.
    MoveRecord(const MoveRecord&) = delete;
    MoveRecord& operator=(const MoveRecord&) = delete;
    MoveRecord(MoveRecord&&) = delete;
    MoveRecord& operator=(MoveRecord&&) = delete;

    bool capturedPiece() const { return captured_ != nullptr; }   // did this move capture something?
};

#endif