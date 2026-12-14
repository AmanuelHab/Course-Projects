#include <SFML/Graphics.hpp>
#include "board.h"
#include <iostream>
#include <string>
using namespace std;
using namespace sf;

const float TILE = 100.f;
const float radius = 40.f;
const float offset = (TILE - 2 * radius) / 2;

const Color dark = Color(125, 75, 25);
const Color light = Color(200, 150, 100);
const Color clicked = Color(165, 120, 65);
const Color forced_tile = Color(210, 155, 50);
const Color red_men_color = Color(200, 50, 60);
const Color black_men_color = Color(35, 35, 50);
const Color king_crown_color = Color(245, 205, 70);
const Color hint_color = Color(100, 220, 120, 190);

RectangleShape tile(Vector2f(TILE, TILE));
CircleShape piece(radius);
CircleShape king_ring(radius * 0.64f);
CircleShape hint_dot(14.f);
int selected_col = -1, selected_row = -1;

static string buildWindowTitle(const Board& board) {
    string status = "Checkers Engine | Red: " + to_string(board.getReds()) +
                    " | Black: " + to_string(board.getBlacks());
    if (board.isGameOver()) {
        string winner = (board.getReds() == 0 || (board.isRedTurn() && !board.hasLegalMove(true)))
                        ? "Black Wins!"
                        : "Red Wins!";
        return status + " | GAME OVER - " + winner;
    }
    status += board.isRedTurn() ? " | Turn: Red" : " | Turn: Black";
    if (board.getForcedCol() != -1) {
        status += " (MULTI-JUMP REQUIRED)";
    }
    return status;
}

int main() {
    Board board;
    board.print();
    RenderWindow window(VideoMode({800, 800}), buildWindowTitle(board));

    king_ring.setFillColor(Color::Transparent);
    king_ring.setOutlineThickness(5.f);
    king_ring.setOutlineColor(king_crown_color);
    hint_dot.setFillColor(hint_color);

    while(window.isOpen()){
        while(const optional e = window.pollEvent()){
            if(e->is<Event::Closed>()) window.close();
            if(const auto* click = e->getIf<Event::MouseButtonPressed>()){
                if(click->button != Mouse::Button::Left || board.isGameOver()) continue;

                int col = click->position.x / int(TILE);
                int row = click->position.y / int(TILE);
                if(col < 0 || col >= 8 || row < 0 || row >= 8) continue;

                if(selected_col != -1 && board.move(selected_row, selected_col, row, col)){
                    if(board.getForcedCol() != -1){
                        selected_row = board.getForcedRow();
                        selected_col = board.getForcedCol();
                    }else{
                        selected_row = -1;
                        selected_col = -1;
                    }
                    window.setTitle(buildWindowTitle(board));
                }else{
                    if(board.getForcedCol() != -1){
                        selected_row = board.getForcedRow();
                        selected_col = board.getForcedCol();
                    }else if(board.myTurn(board.getPiece(row, col))){
                        selected_row = row;
                        selected_col = col;
                    }else{
                        selected_row = -1;
                        selected_col = -1;
                    }
                }
            }
        }
        window.clear(Color::Black);
        for(int row = 0; row < 8; row++){
            for(int col = 0; col < 8; col++){
                tile.setPosition({col * TILE, row * TILE});
                if(board.getForcedRow() == row && board.getForcedCol() == col) tile.setFillColor(forced_tile);
                else if(selected_col == col && selected_row == row) tile.setFillColor(clicked);
                else if((row + col) % 2) tile.setFillColor(dark);
                else tile.setFillColor(light);
                window.draw(tile);

                if(selected_col != -1 && board.isLegalDestination(selected_row, selected_col, row, col)){
                    float hintOffset = (TILE - 2 * hint_dot.getRadius()) / 2.f;
                    hint_dot.setPosition({col * TILE + hintOffset, row * TILE + hintOffset});
                    window.draw(hint_dot);
                }
            }
        }
        for(int row = 0; row < 8; row++){
            for(int col = 0; col < 8; col++){
                Piece val = board.getPiece(row, col);
                piece.setPosition({col * TILE + offset, row * TILE + offset});
                if(val == RED || val == RED_KING){
                    piece.setFillColor(red_men_color);
                    window.draw(piece);
                }else if(val == BLACK || val == BLACK_KING){
                    piece.setFillColor(black_men_color);
                    window.draw(piece);
                }
                if(val == RED_KING || val == BLACK_KING){
                    float ringOffset = (TILE - 2 * king_ring.getRadius()) / 2.f;
                    king_ring.setPosition({col * TILE + ringOffset, row * TILE + ringOffset});
                    window.draw(king_ring);
                }
            }
        }
        window.display();
    }
    return 0;
}
