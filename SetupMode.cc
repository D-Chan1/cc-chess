#include "SetupMode.h"
#include <iostream>

void SetupMode::enter() {
    game_.beginSetup();
    active_ = true;
}

void SetupMode::handleCommand(const std::string& command, std::istringstream& args) {
    if (command == "+") {
        place(args);
    } else if (command == "-") {
        remove(args);
    } else if (command == "=") {
        setTurn(args);
    } else if (command == "done") {
        done();
    } else {
        std::cout << "Unknown setup command. Command: + piece square, - square, = colour, done\n";
    }
}

void SetupMode::place(std::istringstream& args) {
    std::string pieceText;
    std::string squareText;

    //check if input is not in the riught format (three strings0)
    if (!(args >> pieceText >> squareText)) {
        std::cout << "Command: + piece square   (for example: + K e1)\n";
        return;
    }

    //user inputted the parameters square and piece, validate
    Square sq{0, 0};
    if (!parseSquare(squareText, sq)) {
        std::cout << "Invalid square.\n";
        return;
    }
    if (pieceText.length() != 1 || !game_.setupPlace(pieceText[0], sq)) {
        std::cout << "Invalid piece.\n";
        return;
    }

    //passed checks means the game added the piece, so print
    std::cout << game_.board();
}

void SetupMode::remove(std::istringstream& args) {
    std::string squareText;
    if (!(args >> squareText)) {
        std::cout << "Command: - square   (for example: - e1)\n";
        return;
    }
    Square sq{0, 0};
    if (!parseSquare(squareText, sq)) {
        std::cout << "Invalid square.\n";
        return;
    }

    if (game_.setupRemove(sq)) {
        std::cout << game_.board();   // if the square was empty, do nothing
    }
}

void SetupMode::setTurn(std::istringstream& args) {
    std::string colour;
    if (!(args >> colour)) {
        std::cout << "Command: = colour   (white or black)\n";
        return;
    }
    
    if (colour == "white") {
        game_.setupSetTurn(true);
    } else if (colour == "black") {
        game_.setupSetTurn(false);
    } else {
        std::cout << "Colour must be white or black.\n";
    }
}

void SetupMode::done() {
    std::string problem;
    if (game_.finishSetup(problem)) {
        active_ = false;
    } else {
        std::cout << problem << '\n';   // stay in setup mode until it's fixed
    }
}