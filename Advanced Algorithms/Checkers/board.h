#pragma once
#include <iostream>
#include <cstdlib>
using namespace std;

enum Piece { EMPTY = 0, RED, RED_KING, BLACK, BLACK_KING };

class Board{
private:
    Piece board[8][8];
    bool redTurn = true;
    int forcedRow = -1, forcedCol = -1;
    int reds = 12, blacks = 12;
public:
    Board(){
        for(int i = 0;i < 8;i++){
            for(int j = 0; j < 8; j++){
                board[i][j] = EMPTY;
                if((i+j) % 2){
                    if(i < 3) board[i][j] = RED;
                    else if(i > 4) board[i][j] = BLACK;
                }
            }
        }
    }
    Piece getPiece(int row, int col) { return board[row][col]; }
    void setPiece(int row, int col, Piece p){ board[row][col] = p;}
    bool isRedTurn() { return redTurn; }
    bool validSquare(int x, int y){
        if(x >= 8 || x < 0 || y < 0 || y >= 8 || (x+y) % 2 == 0) return false;
        return true;
    }
    bool myTurn(Piece p){
        if((p == RED || p == RED_KING) && isRedTurn()) return true;
        if((p == BLACK || p == BLACK_KING) && !isRedTurn()) return true;
        return false;
    }
    void changeTurn() { redTurn = not redTurn;}
    bool promote(int row ,int col){
        if(board[row][col] == RED && row == 7){
            board[row][col] = RED_KING;
            return true;
        }
        if(board[row][col] == BLACK && row == 0){
            board[row][col] = BLACK_KING;
            return true;
        }
        return false;
    }
    bool isLegalJump(int fromRow, int fromCol, int dr, int dc){
        if(!validSquare(fromRow + dr, fromCol + dc)) return false;
        if(getPiece(fromRow + dr, fromCol + dc) != EMPTY) return false;

        int toRow = fromRow + dr, toCol = fromCol + dc, midRow = fromRow + (dr / 2), midCol = fromCol + (dc / 2);
        Piece p = board[fromRow][fromCol];
        Piece between = board[midRow][midCol];

        if(between == EMPTY) return false;
        if((p == RED || p == RED_KING) && (between == RED || between == RED_KING)) return false;
        if((p == BLACK || p == BLACK_KING) && (between == BLACK || between == BLACK_KING)) return false;
        if((p == RED && dr < 0) || (p == BLACK && dr > 0)) return false;
        return true;
    }
    bool canJump(int row, int col){
        int dxn[4][2] = { {2, 2}, {2, -2}, {-2, 2}, {-2, -2}};
        for(int i = 0; i < 4; i++){
            if(isLegalJump(row, col, dxn[i][0], dxn[i][1])) return true;
        }
        return false;
    }
    bool capture(int fromRow, int fromCol, int dr, int dc){
        if(!isLegalJump(fromRow, fromCol, dr, dc)) return false;

        int toRow = fromRow + dr, toCol = fromCol + dc, midRow = fromRow + (dr / 2), midCol = fromCol + (dc / 2);
        setPiece(toRow, toCol, getPiece(fromRow, fromCol));
        setPiece(fromRow, fromCol, EMPTY);
        setPiece(midRow, midCol, EMPTY);
        bool promoted = promote(toRow, toCol);
        if(promoted || !canJump(toRow, toCol)) {
            changeTurn();
            forcedRow = forcedCol = -1;
        }else{
            forcedRow = toRow, forcedCol = toCol;
        }
        return true;
    }
    bool move(int fromRow, int fromCol, int toRow, int toCol){
        if(!validSquare(fromRow, fromCol) || !(validSquare(toRow, toCol))) return false;
        if(!myTurn(board[fromRow][fromCol])) return false;
        if(getPiece(toRow, toCol) != EMPTY) return false;

        int dr = toRow - fromRow;
        int dc = toCol - fromCol;
        if(forcedCol != -1){
            if(fromRow != forcedRow || fromCol != forcedCol) return false;
            if(abs(dr) != 2 || abs(dc) != 2) return false;
            return capture(fromRow, fromCol, dr, dc);
        }
        if(abs(dc) == 2 && abs(dr) == 2) return capture(fromRow, fromCol, dr, dc);
        if(abs(dc) != 1 || abs(dr) != 1) return false;

        Piece p = board[fromRow][fromCol]; 
        if((p == RED && dr != 1) || (p == BLACK && dr != -1)) return false;

        setPiece(toRow, toCol, p);
        setPiece(fromRow, fromCol, EMPTY);
        changeTurn();
        promote(toRow, toCol);
        return true;
    }
    // bool hasLegalMove(bool forRead){

    // }
    void print(){
        cout << "[";
        for(int i = 0; i < 8; i++){
            cout << "[";
            for(int j = 0; j < 8; j++){
                cout << board[i][j] << " ";
            }
            cout << "]\n";
        }
        cout << "]";
    }
};