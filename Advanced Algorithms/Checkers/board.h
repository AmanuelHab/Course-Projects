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
    Piece getPiece(int row, int col) const { return board[row][col]; }
    void setPiece(int row, int col, Piece p){ board[row][col] = p;}
    bool isRedTurn() const { return redTurn; }
    int getReds() const { return reds; }
    int getBlacks() const { return blacks; }
    int getForcedRow() const { return forcedRow; }
    int getForcedCol() const { return forcedCol; }
    bool validSquare(int x, int y) const {
        if(x >= 8 || x < 0 || y < 0 || y >= 8 || (x+y) % 2 == 0) return false;
        return true;
    }
    bool belongsTo(Piece p, bool forRed) const {
        if(forRed) return p == RED || p == RED_KING;
        return p == BLACK || p == BLACK_KING;
    }
    bool myTurn(Piece p) const {
        return belongsTo(p, isRedTurn());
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
    bool isLegalStep(int fromRow, int fromCol, int toRow, int toCol) const {
        if(!validSquare(fromRow, fromCol) || !validSquare(toRow, toCol)) return false;
        if(getPiece(toRow, toCol) != EMPTY) return false;

        int dr = toRow - fromRow;
        int dc = toCol - fromCol;
        if(abs(dc) != 1 || abs(dr) != 1) return false;

        Piece p = board[fromRow][fromCol];
        if(p == EMPTY) return false;
        if((p == RED && dr != 1) || (p == BLACK && dr != -1)) return false;
        return true;
    }
    bool isLegalJump(int fromRow, int fromCol, int dr, int dc) const {
        if(abs(dr) != 2 || abs(dc) != 2) return false;
        int toRow = fromRow + dr, toCol = fromCol + dc;
        if(!validSquare(toRow, toCol)) return false;
        if(getPiece(toRow, toCol) != EMPTY) return false;

        int midRow = fromRow + (dr / 2), midCol = fromCol + (dc / 2);
        Piece p = board[fromRow][fromCol];
        if(p == EMPTY) return false;
        Piece between = board[midRow][midCol];

        if(between == EMPTY) return false;
        if(belongsTo(p, true) && belongsTo(between, true)) return false;
        if(belongsTo(p, false) && belongsTo(between, false)) return false;
        if((p == RED && dr < 0) || (p == BLACK && dr > 0)) return false;
        return true;
    }
    bool canJump(int row, int col) const {
        int dxn[4][2] = { {2, 2}, {2, -2}, {-2, 2}, {-2, -2}};
        for(int i = 0; i < 4; i++){
            if(isLegalJump(row, col, dxn[i][0], dxn[i][1])) return true;
        }
        return false;
    }
    bool capture(int fromRow, int fromCol, int dr, int dc){
        if(!isLegalJump(fromRow, fromCol, dr, dc)) return false;

        int toRow = fromRow + dr, toCol = fromCol + dc, midRow = fromRow + (dr / 2), midCol = fromCol + (dc / 2);
        Piece captured = getPiece(midRow, midCol);
        if(captured == RED || captured == RED_KING) reds--;
        else if(captured == BLACK || captured == BLACK_KING) blacks--;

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
    bool isLegalDestination(int fromRow, int fromCol, int toRow, int toCol) const {
        if(!validSquare(fromRow, fromCol) || !validSquare(toRow, toCol)) return false;
        if(!myTurn(board[fromRow][fromCol])) return false;
        if(getPiece(toRow, toCol) != EMPTY) return false;

        int dr = toRow - fromRow;
        int dc = toCol - fromCol;
        if(forcedCol != -1){
            if(fromRow != forcedRow || fromCol != forcedCol) return false;
            return isLegalJump(fromRow, fromCol, dr, dc);
        }
        if(abs(dc) == 2 && abs(dr) == 2) return isLegalJump(fromRow, fromCol, dr, dc);
        return isLegalStep(fromRow, fromCol, toRow, toCol);
    }
    bool move(int fromRow, int fromCol, int toRow, int toCol){
        if(!validSquare(fromRow, fromCol) || !(validSquare(toRow, toCol))) return false;
        if(!myTurn(board[fromRow][fromCol])) return false;
        if(getPiece(toRow, toCol) != EMPTY) return false;

        int dr = toRow - fromRow;
        int dc = toCol - fromCol;
        if(forcedCol != -1){
            if(fromRow != forcedRow || fromCol != forcedCol) return false;
            return capture(fromRow, fromCol, dr, dc);
        }
        if(abs(dc) == 2 && abs(dr) == 2) return capture(fromRow, fromCol, dr, dc);
        if(!isLegalStep(fromRow, fromCol, toRow, toCol)) return false;

        setPiece(toRow, toCol, board[fromRow][fromCol]);
        setPiece(fromRow, fromCol, EMPTY);
        changeTurn();
        promote(toRow, toCol);
        return true;
    }
    bool hasLegalMove(bool forRed) const {
        if(forcedCol != -1) return belongsTo(board[forcedRow][forcedCol], forRed) && canJump(forcedRow, forcedCol);
        int stepDirs[4][2] = { {1, 1}, {1, -1}, {-1, 1}, {-1, -1} };
        for(int r = 0; r < 8; r++){
            for(int c = 0; c < 8; c++){
                if((r + c) % 2 == 0) continue;
                if(!belongsTo(board[r][c], forRed)) continue;
                if(canJump(r, c)) return true;
                for(int d = 0; d < 4; d++){
                    if(isLegalStep(r, c, r + stepDirs[d][0], c + stepDirs[d][1])) return true;
                }
            }
        }
        return false;
    }
    bool isGameOver() const {
        return reds == 0 || blacks == 0 || !hasLegalMove(redTurn);
    }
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
