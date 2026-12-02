#include "Interpreter.h"
#include "PlayerMaker.h"
#include <iostream>
#include <string>

void CommandInterpreter::run() {
    std::string line;
    // while getline accepts input and tries to put it into line. it fails if CTRL+D or reach end of a textfile(?)(not possible in our case)
    // reading a whole line first (instead of cin >> input) keeps one command per line, so a typo
    // on one line cannot leave leftover words that get mistaken for the next command
    while (std::getline(std::cin, line)) 
    {
        std::istringstream args{line};   //this gives us line to play with like cin >> line. 
        std::string command;
        args >> command; //extract from args aka line until first space
        if (command.empty()) continue;           // blank line

        if (setup_.isActive()) 
        {
            setup_.handleCommand(command, args); // in setup mode, only setup commands are understood
        }
        else 
        {
            handleCommand(command, args);
        }
    }

    //handle commands until the end where you always print final score
    printFinalScore();
}


void CommandInterpreter::handleCommand(const std::string& command, std::istringstream& args) {
    if (command == "game") {
        handleGame(args);
    } else if (command == "move") {
        handleMove(args);
    } else if (command == "resign") {
        handleResign();
    } else if (command == "setup") {
        handleSetup();
    } else {
        std::cout << "Unknown command.\n";
    }
}

void CommandInterpreter::handleSetup() {
    if (game_.isRunning()) {
        std::cout << "Cannot enter setup mode while a game is running.\n";
        return;
    }
    setup_.enter();
}

void CommandInterpreter::handleGame(std::istringstream& args) {
    std::string whiteName;
    std::string blackName;

    if (!(args >> whiteName >> blackName)) {
        //user didn't provide text in the format 'string1 string2' after 'game'
        std::cout << "Command is: game <white-player> <black-player>   (human, computer1, computer2, computer3, or computer4)\n";
        return;
    }

    if (game_.isRunning()) {
        std::cout << "A game is already running.\n";
        return;
    }

    //user provided right number of strings. attempt to make the players
    Player* whitePlayer = makePlayer(whiteName);
    Player* blackPlayer = makePlayer(blackName);

    if (whitePlayer == nullptr || blackPlayer == nullptr) {
        //failed to create player bcs user didn't give the right parameters
        delete whitePlayer;      // deleting nullptr is harmless but this frees whichever mightve been created
        delete blackPlayer;
        std::cout << "Unknown player. Use human, computer1, computer2, computer3 or computer4\n";
        return;
    }

    game_.start(whitePlayer, blackPlayer);   
    std::cout << game_.board();
    printStatus(); //i allow setup position to start a game in check or stalemate so need to tell the user that
}

void CommandInterpreter::handleMove(std::istringstream& args) {
    if (!game_.isRunning()) {
        std::cout << "No game is running.\n";
        return;
    }

    std::string fromText;
    //there was no text after "move", so it must be an attempt to get computerplayer to move. 
    if (!(args >> fromText)) 
    {  
       
        handleComputerMove();
        return;
    }

    if (!game_.currentPlayerIsHuman()) {
        std::cout << "It is the computer's turn. Type 'move'\n";
        return;
    }

    //there was text after 'move', which we assume is the from square for human moves. now check if there's text after that
    //for the to square
    std::string toText;
    if (!(args >> toText)) {
        //there was no destination square listed. not valid
        std::cout << "Command is: move <from> <to> [promotion] (ex. move e2 e4, or move e7 e8 Q)\n";
        return;
    }

    //get here means user inputted something in the format move <letter><number> <letter><number>. now validate the two squares
    Square from{0, 0};
    Square to{0, 0};
    if (!parseSquare(fromText, from) || !parseSquare(toText, to)) {
        std::cout << "Invalid square.\n";
        return;
    }

    char promotion = '\0';
    std::string promotionText;
    if (args >> promotionText) //if there was text after move from to, it must be an attempt to promote. we check the verity not falsity here bcs its optional
    {
        char letter = (promotionText.length() == 1) ? promotionText[0] : '?'; //make sure the text is a one letter

        if (letter >= 'a' && letter <= 'z') {letter = static_cast<char>(letter - 'a' + 'A');} //convert to uppercase as required by pdf

        if (letter != 'Q' && letter != 'R' && letter != 'B' && letter != 'N') 
        {
            std::cout << "Invalid promotion piece.\n";
            return;
        }

        promotion = letter;
    }

    //so now user has given a command that can be parsed correctly. now check if it's legal. if it is, game.move will do its thing
    if (!game_.move(from, to, promotion)) {
        //illegal move. 
        std::cout << "Invalid move.\n";
        return;
    }
    std::cout << game_.board(); //print the game board which should be now updated
    printStatus(); //check for states and print
}

void CommandInterpreter::handleResign() {
    if (!game_.isRunning()) {
        std::cout << "No game is running.\n";
        return;
    }
    bool whiteResigns = game_.whiteToMove();   //make interpreter knows who resigned by finding out who current turn is
    game_.resign();
    std::cout << (whiteResigns ? "Black wins!" : "White wins!") << '\n';
}

void CommandInterpreter::printFinalScore() const {
    std::cout << "Final Score:\n";
    std::cout << "White: " << game_.whiteScore() << '\n';
    std::cout << "Black: " << game_.blackScore() << '\n';
}

void CommandInterpreter::printStatus() const {
    if (game_.isCheckmate()) 
    {
        
        std::cout << "Checkmate! " << (game_.whiteToMove() ? "Black" : "White") << " wins!\n";
    }
    else if (game_.isStalemate()) 
    {
        std::cout << "Stalemate!\n";
    }
    else if (game_.inCheck()) 
    {
        std::cout << (game_.whiteToMove() ? "White" : "Black") << " is in check.\n";
    }
}

void CommandInterpreter::handleComputerMove() {
    if (game_.currentPlayerIsHuman()) {
        std::cout << "It is a human player's turn. Usage: move from to\n";
        return;
    }
    if (!game_.playComputerMove()) {
        std::cout << "The computer could not make a move.\n";
        return;
    }
    std::cout << game_.board();
    printStatus();
}