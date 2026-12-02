#ifndef SQUARE_H
#define SQUARE_H

#include <string>

struct Square {
    //format is file,rank like a1 is {0,0}, a2 etc. our board is zero based but the board will display starting at 1
    int file;  // 0..7 means a..h, columns
    int rank;  // 0..7 means ranks 1..8. the rows

    bool isValid() const {
        return file >= 0 && file < 8 && rank >= 0 && rank < 8;
    }
    
    bool operator==(const Square&) const = default;
};

//return false is given text (e2, a1 etc.) is not a valid square
bool parseSquare(const std::string& text, Square& out);
#endif