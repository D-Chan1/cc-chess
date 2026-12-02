// helpful class
#ifndef PLAYERMAKER_H
#define PLAYERMAKER_H

#include <string>
#include "Player.h"

// Creates a player from its name: "human", "computer1" or "computer2".
// Returns nullptr for anything else. The caller owns the result.
Player* makePlayer(const std::string& name);

#endif