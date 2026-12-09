#include <iostream>
#include <fcntl.h>
#include <io.h>
#include <functional>
#include <unordered_map>
#include <windows.h>
#include "ChessMoves.h"
#include "Pieces.h"
#include "board.h"

int main() {
    _setmode(_fileno(stdout), _O_U16TEXT);

    bool blackPlaying = false;
    bool endgame = false;
    std::pair<int,int> start;
    std::pair<int, int> end;
    Board& chessBoard = *Board::getInstance();
    ChessMoves<Pieces> chessMoves(start, end, chessBoard.state);



    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(h, &mode);
    SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

    std::unordered_map<Pieces, std::function<bool()>> moveValidators = {
        {Pieces::B_Rook,   [&]() { return chessMoves.Rook();   }},
        {Pieces::W_Rook,   [&]() { return chessMoves.Rook();   }},
        {Pieces::B_Bishop, [&]() { return chessMoves.Bishop(); }},
        {Pieces::W_Bishop, [&]() { return chessMoves.Bishop(); }},
        {Pieces::B_Queen,  [&]() { return chessMoves.Queen();  }},
        {Pieces::W_Queen,  [&]() { return chessMoves.Queen();  }},
        {Pieces::B_Knight, [&]() { return chessMoves.Knight(); }},
        {Pieces::W_Knight, [&]() { return chessMoves.Knight(); }},
        {Pieces::B_King,   [&]() { return chessMoves.King();   }},
        {Pieces::W_King,   [&]() { return chessMoves.King();   }},
        {Pieces::B_Pawn,   [&]() { return chessMoves.Pawn(true);}},
        {Pieces::W_Pawn,   [&]() { return chessMoves.Pawn(false);}},
    };

    do {
        chessBoard.drawBoard();
        std::string init;
        std::string final;

        if (blackPlaying) std::wcout << L"Black move" << L"\n";
        else std::wcout << L"White move \n";

        while (true) {
            std::wcout << L"Piece you want to move : ";
            std::cin >> init;

            if (chessBoard.isValidCoordinate(init)) {
                start = chessBoard.translateToIndex(init);
                if (chessBoard.checkBoard(start.first, start.second) == Pieces::None) {
                    std::wcout << L"There is no piece at that coordinate. Please try again.\n";
                    continue;
                }
                if (chessBoard.isBlack(chessBoard.checkBoard(start.first, start.second)) != blackPlaying) {
                    std::wcout << L"This isn't your piece. Please enter a valid square. \n";
                    continue;
                }
                break;
            }
            std::wcout << L"Invalid coordinate. Please enter a valid square (ex: A5).\n";
        }

        while (true) {
            std::wcout << L"Where do you want to move it : ";
            std::cin >> final;
            if (!chessBoard.isValidCoordinate(final)) {
              std::wcout << L"Invalid coordinate. Please enter a valid square (ex: A5).\n"; 
              continue;
            }
            
            end = chessBoard.translateToIndex(final);
            if (chessBoard.checkBoard(end.first, end.second) != Pieces::None && chessBoard.isBlack(chessBoard.checkBoard(end.first, end.second)) == blackPlaying) {
                std::wcout << L"You cannot move to a square occupied by your own piece. Please try again. \n";
                continue;
            }
            if (start == end) {
                std::wcout << L"You haven't move your piece. Please try again. \n";
                continue;
            }

            Pieces moving = chessBoard.checkBoard(start.first, start.second);
            auto it = moveValidators.find(moving);
            if (it != moveValidators.end() && it->second()) {
                if (chessBoard.checkBoard(end.first, end.second) == Pieces::B_King || chessBoard.checkBoard(end.first, end.second) == Pieces::W_King) endgame = true;
                chessBoard.movePiece(init, final);
                blackPlaying = !blackPlaying;
            }
            else {
                std::wcout << "Your move is illegal. Please try again. \n";
                continue;
            }

            break;
        }
    } while (!endgame);

    if (blackPlaying) std::wcout << L"White wins!\n";
    else std::wcout << L"Black wins!\n";
    return 0;
}