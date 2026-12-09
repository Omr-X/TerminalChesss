#include "Pieces.h"

struct Board {
    static Board* getInstance() {
        if(!board) {
            board = new Board();
        }
        return board;
    }

    public:
    static Board* board;
    Pieces state[8][8] = {
    {Pieces::B_Rook, Pieces::B_Knight, Pieces::B_Bishop, Pieces::B_Queen, Pieces::B_King, Pieces::B_Bishop, Pieces::B_Knight, Pieces::B_Rook},
    {Pieces::B_Pawn, Pieces::B_Pawn, Pieces::B_Pawn, Pieces::B_Pawn, Pieces::B_Pawn, Pieces::B_Pawn, Pieces::B_Pawn, Pieces::B_Pawn},
    {Pieces::None, Pieces::None, Pieces::None, Pieces::None, Pieces::None, Pieces::None, Pieces::None, Pieces::None},
    {Pieces::None, Pieces::None, Pieces::None, Pieces::None, Pieces::None, Pieces::None, Pieces::None, Pieces::None},
    {Pieces::None,Pieces::None,Pieces::None,Pieces::None,Pieces::None,Pieces::None,Pieces::None,Pieces::None},
    {Pieces::None,Pieces::None,Pieces::None,Pieces::None,Pieces::None,Pieces::None,Pieces::None,Pieces::None},
    {Pieces::W_Pawn, Pieces::W_Pawn, Pieces::W_Pawn, Pieces::W_Pawn, Pieces::W_Pawn, Pieces::W_Pawn, Pieces::W_Pawn, Pieces::W_Pawn},
    {Pieces::W_Rook, Pieces::W_Knight, Pieces::W_Bishop, Pieces::W_Queen, Pieces::W_King, Pieces::W_Bishop, Pieces::W_Knight, Pieces::W_Rook}};
    
    Board() : state() {}

    std::pair<int, int> translateToIndex(const std::string& coor);
    Pieces checkBoard(const int row, const int col);
    void movePiece(const std::string& actual, const std::string& move);
    bool isValidCoordinate(const std::string& coor);
    bool isBlack(Pieces piece);
    void drawBoardHighlight(std::pair<int, int> highlight);
    void drawBoard();


};
