#include "Game.h"
#include "PieceCreator.h"
#include "MoveValidator.h"
#include "MoveRecord.h"

Game::~Game() {
    delete whitePlayer_;
    delete blackPlayer_;
}

void Game::start(Player* white, Player* black) {
    delete whitePlayer_;           //delete the old players 
    delete blackPlayer_;
    whitePlayer_ = white; //make the new players according to the given players white and black which may be human or computr
    blackPlayer_ = black;

    //default board config if not setupMode
    if (!customStart_) {
        board_.setupStandard();
        whiteToMove_ = true;
    }

    customStart_ = false;
    running_ = true;
    updateStatus();
}

void Game::beginSetup() {
    if (running_) {return;}

    board_.clear();
    whiteToMove_ = true;
    customStart_ = false; 
}

void Game::resign() {
    if (!running_) {return;}

    if (whiteToMove_) 
    {
        blackScore_ += 1;  
    } 
    else 
    {
        whiteScore_ += 1;
    }
    running_ = false;
}


bool Game::setupPlace(char letter, Square sq) {
    if (running_ || !sq.isValid()) return false;

    Piece* piece = makePiece(letter);
    if (piece == nullptr) return false;   // not a real piece letter

    board_.place(sq, piece);              //place and let board be responsible now
    return true; //return true if successfully placed
}

bool Game::setupRemove(Square sq) {
    if (running_ || board_.at(sq) == nullptr) return false;
    board_.remove(sq);
    return true;
}

void Game::setupSetTurn(bool white) {
    if (!running_) whiteToMove_ = white;
}

bool Game::finishSetup(std::string& problem) {
    if (board_.count('K') != 1) {
        problem = "There must be exactly one white king.";
        return false;
    }
    
    if (board_.count('k') != 1) {
        problem = "There must be exactly one black king.";
        return false;
    }

    if (board_.hasPawnOnEdgeRank()) {
        problem = "Pawns cannot be on the first/last rank.";
        return false;
    }
    
    //check if any check occurs before starting. true for white, fasle for black
    if (MoveValidator::isInCheck(board_, true) || MoveValidator::isInCheck(board_, false)) 
    {
        problem = "Neither king may be in check.";
        return false;
    }
    customStart_ = true;
    return true;
}

bool Game::move(Square from, Square to, char promotion) {
    if (!running_) {return false;}
    if (!from.isValid() || !to.isValid()) {return false;}

    const Piece* mover = board_.at(from);
    if (mover == nullptr) {return false; }                   
    if (mover->isWhite() != whiteToMove_) {return false; }   //piece doesn't belong to current player

    //onyl allow legal move
    Move requested{from, to, promotion};

    //get all legal moves possible for this player. 
    std::vector<Move> legal = MoveValidator::legalMoves(board_, whiteToMove_);
    bool allowed = false;


    for (const Move& m : legal) 
    {
        if (m == requested) 
        {
            allowed = true;
        }
    }
    if (!allowed) { return false;}

    playMove(requested);
    return true;
}

void Game::playMove(const Move& move) {
    MoveRecord record;                 // owns any captured piece until this function ends
    board_.applyMove(move, record);     //reusing the same applyMove and record method as MoveValidator
    whiteToMove_ = !whiteToMove_; //change turn
    updateStatus();
}   // record's destructor i think deletes the old piece once out of scope

void Game::updateStatus() {
    inCheck_ = MoveValidator::isInCheck(board_, whiteToMove_);
    checkmate_ = false;
    stalemate_ = false;

    if (!MoveValidator::legalMoves(board_, whiteToMove_).empty()) {return; } //contionue game if current turn still has legal moves  

    //to get here means no more legal moves for the current player, which means either stalemate or checkamte
    running_ = false;

    if (inCheck_) 
    {
        checkmate_ = true;  //no more moves and check means checkmate
        if (whiteToMove_) 
        {
            blackScore_ += 1;
        }
        else 
        {
            whiteScore_ += 1;
        }
    } 
    else 
    {
        stalemate_ = true;
        whiteScore_ += 0.5;
        blackScore_ += 0.5;
    }
}

bool Game::currentPlayerIsHuman() const {
    const Player* player = whiteToMove_ ? whitePlayer_ : blackPlayer_;
    return player != nullptr && player->isHuman();
}

bool Game::playComputerMove() {
    if (!running_) return false;
    Player* player = whiteToMove_ ? whitePlayer_ : blackPlayer_;
    if (player->isHuman()) return false;

    Move chosen{};
    if (!player->chooseMove(board_, whiteToMove_, chosen)) return false;
    playMove(chosen);   //try the move like a human
    return true;
}