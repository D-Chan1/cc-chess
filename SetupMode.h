//for dealing with setupmode. takes in commands and tells game to validate them
#ifndef SETUPMODE_H
#define SETUPMODE_H

#include <sstream>
#include <string>
#include "Game.h"

class SetupMode {
    void place(std::istringstream& args);           // + K e1 
    void remove(std::istringstream& args);          // - e1
    void setTurn(std::istringstream& args);         // = white
    void done();                                    // cmd to finish setupmode, will check with game for valid setup

    Game& game_;      // the interpreter's Game. SetupMode does not own it
    bool active_ = false;
public:
    explicit SetupMode(Game& game) : game_{game} {}

    void enter();                                   // begin setup (empty board)
    bool isActive() const { return active_; }
    void handleCommand(const std::string& command, std::istringstream& args);

   
};

#endif