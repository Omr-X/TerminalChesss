#pragma once
enum class Pieces : wchar_t {
    None = 0,
    B_Pawn = L'\u2659',
    B_Rook = L'\u2656',
    B_Knight = L'\u2658',
    B_Bishop = L'\u2657',
    B_Queen = L'\u2655',
    B_King = L'\u2654',
    W_Pawn = B_Pawn + 6,
    W_Rook = B_Rook + 6,
    W_Knight = B_Knight + 6,
    W_Bishop = B_Bishop + 6,
    W_Queen = B_Queen + 6,
    W_King = B_King + 6
};