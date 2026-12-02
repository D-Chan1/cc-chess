#include "Strategies.h"
#include "MoveValidator.h"
#include "MoveRecord.h"
#include "Randomizer.h"
#include "Piece.h"

//using the randomizer, pick a random move from the list of legalmoves 
Move Level1Strategy::chooseMove(Board&, bool, const std::vector<Move>& legalMoves) const {
    return legalMoves[randomIndex(static_cast<int>(legalMoves.size()))];
}

//choose move is different and based on a score
Move ScoringStrategy::chooseMove(Board& board, bool white, const std::vector<Move>& legalMoves) const {
    int bestScore = 0;
    std::vector<Move> best;

    for (const Move& m : legalMoves) 
    {
        int score = scoreMove(board, white, m);

        if (best.empty() || score > bestScore) 
        {   
            bestScore = score;
            best.clear();
        }

        if (score == bestScore) best.push_back(m);
    }
    return best[randomIndex(static_cast<int>(best.size()))];
}

// Level 2: +1 if the move captures, +1 if it gives check.
int Level2Strategy::scoreMove(Board& board, bool white, const Move& move) const {
    MoveRecord record;
    board.applyMove(move, record);                          // try the move

    int score = 0;
    if (record.capturedPiece()) score += 1;
    if (MoveValidator::isInCheck(board, !white)) score += 1; //see if the move causes check of the opponent
    board.undoMove(record);                                 // and undo it
    return score;
}

// Level 3: Level 2's scoring, plus: -2 for moving onto an attacked square,
// +2 for moving a threatened piece to a safe square.
int Level3Strategy::scoreMove(Board& board, bool white, const Move& move) const {
    //check b4 the move: is the piece we are about to move under attack rn
    bool wasThreatened = MoveValidator::isSquareAttacked(board, move.from, !white);

    MoveRecord record;
    board.applyMove(move, record);                          // try the move
    int score = 0;
    if (record.capturedPiece()) score += 1;
    if (MoveValidator::isInCheck(board, !white)) score += 1;

    if (MoveValidator::isSquareAttacked(board, move.to, !white)) 
    {
        score -= 2;                                         // we could be captured there
    }
    else if (wasThreatened) //square we moved to is safe. if we were threatened as well,
    {
        score += 2;                                         // we escaped a threat
    }
    board.undoMove(record);                                 // undo it
    return score;
}

//piece values 
// using static here unlike namespace in board.cc bcs it's just one function
static int pieceValue(char letter) {
    switch (letter) {
        case 'P': case 'p': return 1;
        case 'N': case 'n': return 3;
        case 'B': case 'b': return 3;
        case 'R': case 'r': return 5;
        case 'Q': case 'q': return 9;
        default: return 0;   // kings cant never captured), '\0' (no promotion)
    }
}

int Level4Strategy::scoreMove(Board& board, bool white, const Move& move) const {
    
    bool wasThreatened = MoveValidator::isSquareAttacked(board, move.from, !white);
    const Piece* victim = board.at(move.to);          // nullptr unless this is an ordinary capture
    int score = 0;
    if (victim != nullptr) score += pieceValue(victim->getLetter());

    MoveRecord record;
    board.applyMove(move, record);                    //try the move

    //if this move caused capture but it was a nullptr it must be an en passant which gets a score of 1 for cap pawn
    if (victim == nullptr && record.capturedPiece()) score += 1;

    //the possible move was for promotion.  ranks them Q > R > B = N.
    if (move.promotion != '\0') score += pieceValue(move.promotion) - 1;

    //read the piece after the move, so a promoted pawn counts as its new piece
    int movedValue = pieceValue(board.at(move.to)->getLetter());
    if (MoveValidator::isSquareAttacked(board, move.to, !white)) 
    {
        score -= movedValue;                          // we could lose it there
    }
    else if (wasThreatened) 
    {
        score += movedValue;                          //the peice is no longer threatened
    }

    if (MoveValidator::isInCheck(board, !white)) {
        score += 1;
       
        //since checkmate means check, let's look for checkmate in this if statement
        if (MoveValidator::legalMoves(board, !white).empty()) score += 100;
    }

    board.undoMove(record);                           // undooo
    return score;
}