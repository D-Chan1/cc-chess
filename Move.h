#ifndef MOVE_H
#define MOVE_H

#include "Square.h"

struct Move {
    Square from;
    Square to;
    char promotion = '\0';   // 'Q', 'R', 'B' or 'N' for a pawn promotion; '\0' means none

    bool operator==(const Move&) const = default;   
};

#endif