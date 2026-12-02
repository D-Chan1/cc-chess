#include "PlayerMaker.h"
#include "ComputerPlayer.h"
#include "Strategies.h"

Player* makePlayer(const std::string& name) {
    if (name == "human") return new HumanPlayer();
    if (name == "computer1") return new ComputerPlayer(new Level1Strategy());
    if (name == "computer2") return new ComputerPlayer(new Level2Strategy());
    if (name == "computer3") return new ComputerPlayer(new Level3Strategy());
    if (name == "computer4") return new ComputerPlayer(new Level4Strategy());
    return nullptr;
}