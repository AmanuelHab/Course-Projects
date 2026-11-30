#include <SFML/Graphics.hpp>
#include "board.h"
#include <iostream>
#include <vector>
using namespace std;
using namespace sf;

const float TILE = 100.f;
const float radius = 40.f;
const float offset = (TILE - 2 * radius) / 2;

const Color dark = Color(125, 75, 25);
const Color light = Color(200, 150, 100);
const Color clicked = Color(165, 120, 65);
const Color red_men_color = Color(200, 50, 60);
const Color black_men_color = Color(35, 35, 50);

RectangleShape tile(Vector2f(TILE, TILE));
CircleShape piece(radius);
int selected_col = -1, selected_row = -1;

int main() {
    Board board; board.print();
    RenderWindow window(VideoMode({800, 800}), "Checkers Engine");

    while(window.isOpen()){
        while(const optional e = window.pollEvent()){
            if(e->is<Event::Closed>()) window.close();
            if(const auto* click = e->getIf<Event::MouseButtonPressed>()){
                int col = click->position.x / int(TILE);
                int row = click->position.y / int(TILE);
                if(selected_col != -1) board.move(selected_row, selected_col, row, col);
                selected_col = col;
                selected_row = row;
                // int prev_val = (selected_col >= 0) ? board[selected_row][selected_col]: -1;
                // int curr_val = board[row][col];
                // if(curr_val > 0){
                //     selected_col = col; selected_row = row;
                // }// curr_val == 0
                // else if(prev_val > 0){
                //     if(isValidStep(prev_val, selected_row, selected_col, row, col)) movePiece(prev_val, selected_row, selected_col, row, col);
                //     selected_col = -1; selected_row = -1;
                // }else {
                //     selected_col = -1; selected_row = -1;
                // }
            }
        }
        window.clear(Color::Black);
        for(int row = 0; row < 8; row++){
            for(int col = 0; col < 8; col++){
                tile.setPosition({col * TILE, row * TILE});
                if(selected_col == col && selected_row == row) tile.setFillColor(clicked);
                else if((row + col) % 2) tile.setFillColor(dark);
                else tile.setFillColor(light);
                window.draw(tile);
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
            }
        }
        window.display();
    }
    return 0;
}