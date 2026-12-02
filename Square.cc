#include "Square.h"

bool parseSquare(const std::string& text, Square& out) {
    if (text.length() != 2) 
    {
        return false;
    }
    char fileChar = text[0];
    char rankChar = text[1];

    if (fileChar < 'a' || fileChar > 'h')
    {
        return false;
    } 
    if (rankChar < '1' || rankChar > '8')
    {
        return false;
    } 
    
    out.file = fileChar - 'a';
    out.rank = rankChar - '1';

    return true;
}