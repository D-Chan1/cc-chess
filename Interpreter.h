//sends commands to the game or setupmode. Acts as the interface. Misinputs are invalidated by game or setupmode and
//interpreter tells the user what occurred
#ifndef INTERPRETER_H
#define INTERPRETER_H

#include <sstream>
#include <string>
#include "Game.h"
#include "SetupMode.h"

class CommandInterpreter {
    void handleCommand(const std::string& command, std::istringstream& args);
    void handleGame(std::istringstream& args);
    void handleMove(std::istringstream& args);
    void handleResign();
    void handleSetup();
    void printFinalScore() const;
    void printStatus() const;   // check / checkmate / stalemate messages
    Game game_;
    SetupMode setup_{game_};   // must come AFTER game_: it keeps a reference to it
    void handleComputerMove();
    
public:
    void run();


};

#endif