#include "Board.h"
#include "PieceCreator.h"
#include "MoveRecord.h"

Board::~Board() {
    clear();
}

void Board::clear() {
    for (int rank = 0; rank < 8; ++rank) 
    {
        for (int file = 0; file < 8; ++file) 
        {
            delete grid_[rank][file];
            grid_[rank][file] = nullptr;
        }
    }

    hasEnPassant_ = false;
}

const Piece* Board::at(Square sq) const {
    if (!sq.isValid()) {return nullptr;}

    return grid_[sq.rank][sq.file];
}


// Puts `piece` on `sq`. I expect anything that uses place will no longer use the Piece* piece they gave.
//  the caller must not delete or reuse that pointer afterwards. I'm expecting Board to be responsible for this pointer now and delete it when time to etc.
//replaces if a piece already on sq
void Board::place(Square sq, Piece* piece) {
    // off-board target: there is nowhere to store the piece. Board should have responsibility to delete it. 
    //  delete on nullptr is chill
    if (!sq.isValid()) {
        delete piece;
        return;
    }

    //same piece already on the square, do nothing
    if (grid_[sq.rank][sq.file] == piece) return;

    delete grid_[sq.rank][sq.file];   //free the replaced piece (harmless if the square was empty)
    grid_[sq.rank][sq.file] = piece; //place
}


void Board::remove(Square sq) {
    if (!sq.isValid()) {return;}

    delete grid_[sq.rank][sq.file];
    grid_[sq.rank][sq.file] = nullptr;  //set to nullptr after a delete, bcs delete only frees the memory. the pointer is still pointing to the address(which does not contain acessable memory anymore) if u dont = nullptr           
}


//function to setup the basic chess positions
void Board::setupStandard() {
    clear();

    const char* whiteBack = "RNBQKBNR";
    const char* blackBack = "rnbqkbnr";

    //go thru each square and place a piece made by PieceCreator on the square
    for (int file = 0; file < 8; ++file) 
    {
        place({file, 0}, makePiece(whiteBack[file]));
        place({file, 1}, makePiece('P'));
        place({file, 6}, makePiece('p'));
        place({file, 7}, makePiece(blackBack[file]));
    }
}

//return a piece from board and give responsibility to the caller
Piece* Board::take(Square sq) {
    if (!sq.isValid())
    {
         return nullptr;
    }

    Piece* piece = grid_[sq.rank][sq.file];
    grid_[sq.rank][sq.file] = nullptr;

    return piece;
}

namespace {
// helper functions for board.cc. since these don't rely on stuff from board.h or anything else, we shouldn't define them in.h
//instead we use namespace or static. choose to use namespace.
    bool isPawn(const Piece* piece) {
        return piece != nullptr && (piece->getLetter() == 'P' || piece->getLetter() == 'p');
    }

    bool isKing(const Piece* piece) {
        return piece != nullptr && (piece->getLetter() == 'K' || piece->getLetter() == 'k');
    }
}

int Board::count(char letter) const {
    int total = 0;

    for (int rank = 0; rank < 8; ++rank) 
    {
        for (int file = 0; file < 8; ++file) 
        {
            if (grid_[rank][file] != nullptr && grid_[rank][file]->getLetter() == letter) 
            {
                ++total;
            }
        }
    }

    return total;
}

bool Board::hasPawnOnEdgeRank() const {
    for (int file = 0; file < 8; ++file) 
    {
        if (isPawn(grid_[0][file]) || isPawn(grid_[7][file])) {return true;}   // ranks 1 and 8 aka rank index 0 and 7, pawns cant be here accordig to rules
    }
    return false;
}

// Carries out a move including anything extra (such as castling moving the rook as well) 
//Game uses it for the real move, while MoveValidator and the computer strategies use it to
// attempt a move and take it back. 
// WHY NOT COPY THE BOARD TO TRY A MOVE: Board owns raw pointers and cannot be copied, and apply/undo is easier i think
// PRECONDITION: `move` came from a piece's pseudoLegalMoves (so a piece really is on move.from).
void Board::applyMove(const Move& move, MoveRecord& record) {

    //save the state this move is about to overwrite, so undoMove can restore it 
    record.move_ = move;
    record.oldHasEnPassant_ = hasEnPassant_;
    record.oldEnPassant_ = enPassant_;
    record.castled_ = false;
    record.promotedPawn_ = nullptr;

    //note everything about the piece to be moved. important bcs the piece might change thru promotion
    Piece* movingPiece = take(move.from);
    record.moverHadMoved_ = movingPiece->hasMoved();
    bool moverIsPawn = isPawn(movingPiece);
    bool moverIsKing = isKing(movingPiece);
    bool moverIsWhite = movingPiece->isWhite();

    //Remove the captured piece if exists
    // for En passant, a pawn A moving diagonally onto an empty square captures the pawn B
    //standing beside pawn A's og location
    if (moverIsPawn && move.from.file != move.to.file && at(move.to) == nullptr) 
    {
        //in this case, a pawn moved diagonally (file!=file) which means it must have captured a piece. if at(move.to) is null it means it moved 
        // diagonally to a blank square, therefore it must have been an en passant
        record.capturedSquare_ = Square{move.to.file, move.from.rank}; //so the captureSquare would be the file the pawn moved to but the same rank as its og location
    } 
    else 
    {
        //every other move. whatever stands on the destination (possibly nothing) is what gets "captured".
        //  this test runs before the destination is messed with, otherwise at(move.to) would return the moving piece
        record.capturedSquare_ = move.to;
    }


    record.captured_ = take(record.capturedSquare_);

    // for castling
    int fileChange = move.to.file - move.from.file;

    //castling
    if (moverIsKing && (fileChange == 2 || fileChange == -2)) //if the file movement is 2, this means a castle bcs kings can usually only move 1
    {
        //determine the direction of the castle -- positive (+2) is kingside  negative (-2) is queenside 
        bool kingside = fileChange > 0;

        // if king went toward the h-file then the h-file rook is the one involved
        //rook starts in its corner (file 7 or 0) and lands on the square the king jumped over (file 5 or 3), same rank
        record.rookFrom_ = Square{kingside ? 7 : 0, move.from.rank};
        record.rookTo_ = Square{kingside ? 5 : 3, move.from.rank};

        Piece* rook = take(record.rookFrom_);

        if (rook != nullptr) {rook->setMoved(true);}
        place(record.rookTo_, rook);
        record.castled_ = true;
    }

    //promotion. swap the pawn for a new piece, keeping the pawn so it can be restored.
    if (move.promotion != '\0') 
    {
        // Pieces have colour in the letter's case (uppercase = white, lowercase = black) and the interpreter always
        // stores the promotion letter in uppercase. so for a white pawn no change needed but for a black pawn convert it
        // to lowercase. 
        // In ASCII all capitals sit in one block and all lowercase letters in another right? so
        // (letter - 'A') is the letter's position in the alphabet Ex. Q is 16 and adding 'a' brings you to
        // the lowercase block (16 + 'a' -> 'q'). char arithmetic returns int, so static_cast back to char.
        //think i could use std::tolower but it  needs <cctype> and an unsigned char cast(?) or smth
        char letter = moverIsWhite ? move.promotion : static_cast<char>(move.promotion - 'A' + 'a');
        
        Piece* promoted = makePiece(letter); //making the new piece to promote to

        if (promoted != nullptr) //make sure valid
        {
            record.promotedPawn_ = movingPiece; //movingPiece is a pawn
            movingPiece = promoted;
        }
    }

    // put piece on the destination
    movingPiece->setMoved(true);
    place(move.to, movingPiece);

    // remember a pawn using the two square intitial move so the opponent may capture en passant next turn
    hasEnPassant_ = false;
    int rankChange = move.to.rank - move.from.rank;

    if (moverIsPawn && (rankChange == 2 || rankChange == -2)) 
    {
        hasEnPassant_ = true;
        enPassant_ = Square{move.from.file, (move.from.rank + move.to.rank) / 2};
    }
}

//reverse apply move yo. anything that was recorded is set to a nullptr
void Board::undoMove(MoveRecord& record) {
    const Move& move = record.move_;

    // lift the piece off its destination 
    Piece* mover = take(move.to);

    //reset pawn promotion
    if (record.promotedPawn_ != nullptr) 
    {
        delete mover;                      // mover is the piece we promoted to, delete that
        mover = record.promotedPawn_;      //the og mover is the pawn
        record.promotedPawn_ = nullptr;    
    }

    //restores abilitiy to castle
    if (mover != nullptr) {mover->setMoved(record.moverHadMoved_);}
    place(move.from, mover);

    //undo castling by put the rook back 
    if (record.castled_) 
    {
        Piece* rook = take(record.rookTo_);
        if (rook != nullptr) {rook->setMoved(false);}
        place(record.rookFrom_, rook);
        record.castled_ = false;
    }

    // give back the captured piece, on its og square 
    place(record.capturedSquare_, record.captured_);
    record.captured_ = nullptr;            

    // revert  en passant state.
    hasEnPassant_ = record.oldHasEnPassant_;
    enPassant_ = record.oldEnPassant_;
}


std::ostream& operator<<(std::ostream& os, const Board& board) {
    for (int rank = 7; rank >= 0; --rank) {
        os << rank + 1 << ' ';
        for (int file = 0; file < 8; ++file) {
            const Piece* p = board.at({file, rank});
            if (p != nullptr) {
                os << p->getLetter();
            } else if ((file + rank) % 2 == 0) {
                os << '_';   // black square (a1 is dark)
            } else {
                os << ' ';   //white square
            }
        }
        os << '\n';
    }
    os << "\n  abcdefgh\n";
    return os;
}