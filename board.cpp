#pragma once
#include <iostream>
#include <cmath>
#include "Pieces.h"
#include "board.h"

static constexpr wchar_t* ORANGE = L"\033[92m";
static constexpr wchar_t* WHITE   = L"\033[97m";
static constexpr wchar_t* RESET = L"\033[0m";
static constexpr wchar_t sep = L'\u2502'; 
static constexpr wchar_t empty = L'\uFF0D';

Board& chessBoard = *Board::getInstance();


/**
 * Translates a chess coordinate (e.g., "A5") to a pair of indices (row, column) for the board array.
 * the row start from 0 to 7 where 0 is the top row (8 in chess notation) and 7 is the bottom row (1 in chess notation).
 * the column start from 0 to 7 where 0 is the leftmost column (A in chess notation) and 7 is the rightmost column (H in chess notation).
 * If the coordinate is invalid, it returns (-1, -1).
 * 
 * @param coor The chess coordinate as a string (e.g., "A5").
 */
std::pair<int, int> Board::translateToIndex(const std::string& coor) {
    if (coor.length() != 2) return std::pair<int, int>(-1, -1);
    char col = std::toupper(coor.at(0));
    if (!(col >= 'A' && col <= 'H')) return std::pair<int, int>(-1, -1);
    if (!(coor.at(1) >= '1' && coor.at(1) <= '8')) return std::pair<int, int>(-1, -1);

    return std::pair<int, int>(std::abs(coor.at(1) - 56), col - 65);
}


/**
 * Returns the piece at the given row and column on the board.
 * If the coordinates are out of bounds, it returns None.
 * 
 * @param row The row index (0-7) of the board.
 * @param col The column index (0-7) of the board.
 */
Pieces Board::checkBoard(const int row, const int col) {
    if (row < 0 || row > 7 || col < 0 || col > 7) return Pieces::None;
    return chessBoard.state[row][col];
}


void Board::movePiece(const std::string& actual, const std::string& move) {
    std::pair<int, int> from = translateToIndex(actual);
    std::pair<int, int> to = translateToIndex(move);

    chessBoard.state[to.first][to.second] = chessBoard.state[from.first][from.second];
    chessBoard.state[from.first][from.second] = Pieces::None;
}


bool Board::isValidCoordinate(const std::string& coor) {
    std::pair<int, int> index = translateToIndex(coor);
    return index.first != -1 && index.second != -1;
}


bool Board::isBlack(Pieces piece) {
    return piece != Pieces::None && static_cast<int>(piece) < 9818;
}


void Board::drawBoardHighlight(std::pair<int, int> highlight){
    std::wcout << "\033[H\033[J"; // Clear the console screen

    for (int i = 0; i < 17; i++) {

           if(i % 2 == 1) std::wcout << 8 - (i / 2) << L" ";
            int row = i / 2;

        for (int j = 0; j < 8; j++) {

           if (i % 2 == 0) {
                if (j == 0) {
                    bool lineHl = (i == 2 * highlight.first || i == 2 * highlight.first + 2);
                    std::wcout << L"   ";
                    for (int x = 0; x <= 40; x++) {
                        bool hl = lineHl && x >= 5 * highlight.second && x <= 5 * (highlight.second + 1);
                        std::wcout << (hl ? ORANGE : WHITE) << L"\u2500";
                    }
                    std::wcout << RESET;
                }
                continue;                                
            }

            bool hl = (row == highlight.first) && (j >= highlight.second && j <= highlight.second + 1);
            std::wcout << L" "  << (hl ? ORANGE : WHITE) << sep << RESET << L" ";
            if (chessBoard.state[row][j] != Pieces::None)
                std::wcout << static_cast<wchar_t>(chessBoard.state[row][j]) << L" ";
            else
                std::wcout << empty;
        }

        if(i % 2 == 1) std::wcout << L" " << (highlight.first == row ? ORANGE : WHITE) << sep << RESET;
        std::wcout << L"\n";
    }

    std::wcout << L"     A    B    C    D    E    F    G    H\n";

/**
    std::wcout << '\n';
    for(const auto &i : board){
        std::wcout << sep;
        for(const auto y : i) {
            if (y != None)
                std::wcout << static_cast<wchar_t>(y);
            else
                std::wcout << empty;
            std::wcout << sep;
        }
        std::wcout << L"\n";
    }
    std::wcout << std::endl;
    */
}


void Board::drawBoard() {
  drawBoardHighlight(std::pair<int, int>(-1, -1)); 
}