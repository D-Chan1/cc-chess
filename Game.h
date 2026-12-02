//Game controls the session. it owns Board, remembers turns, accepts/reject move, keeps score
#ifndef GAME_H
#define GAME_H

#include <string>
#include "Board.h"
#include "Player.h"
#include "Square.h"

class Game {
  

    Board board_;
    Player* whitePlayer_ = nullptr;  
    Player* blackPlayer_ = nullptr;   
    bool running_ = false;
    bool whiteToMove_ = true;
    bool customStart_ = false;
    bool inCheck_ = false;
    bool checkmate_ = false;
    bool stalemate_ = false;
    double whiteScore_ = 0;
    double blackScore_ = 0;

    void updateStatus();
    void playMove(const Move& move); //carries out a validated move
public:
    Game() = default;
    ~Game();

    // Rule of five but Game owns its two Players so copying and moving are technically not allowed?
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    Game(Game&&) = delete;
    Game& operator=(Game&&) = delete;

    
    void start(Player* white, Player* black);
    void resign();
    bool move(Square from, Square to, char promotion = '\0'); //runs human move thru validator and then applies if valid thru playMove

    bool currentPlayerIsHuman() const;   
    bool playComputerMove();           

    //setup-mode
    void beginSetup();
    bool setupPlace(char letter, Square sq);
    bool setupRemove(Square sq);
    void setupSetTurn(bool white);
    bool finishSetup(std::string& problem);

    bool isRunning() const { return running_; }
    bool whiteToMove() const { return whiteToMove_; }
    bool inCheck() const { return inCheck_; }
    bool isCheckmate() const { return checkmate_; }
    bool isStalemate() const { return stalemate_; }
    double whiteScore() const { return whiteScore_; }
    double blackScore() const { return blackScore_; }
    const Board& board() const { return board_; }

    
};

#endif