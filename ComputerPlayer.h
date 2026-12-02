#ifndef COMPUTERPLAYER_H
#define COMPUTERPLAYER_H

#include "Player.h"
#include "Strategy.h"

class ComputerPlayer : public Player {
public:
    explicit ComputerPlayer(Strategy* strategy) : strategy_{strategy} {}   // takes ownership
    ~ComputerPlayer() override { delete strategy_; }

    // Rule of five: owns a raw pointer, so copying and moving are forbidden.
    ComputerPlayer(const ComputerPlayer&) = delete;
    ComputerPlayer& operator=(const ComputerPlayer&) = delete;
    ComputerPlayer(ComputerPlayer&&) = delete;
    ComputerPlayer& operator=(ComputerPlayer&&) = delete;

    bool isHuman() const override { return false; }
    bool chooseMove(Board& board, bool white, Move& chosen) const override;

private:
    Strategy* strategy_;   // owned
};

#endif