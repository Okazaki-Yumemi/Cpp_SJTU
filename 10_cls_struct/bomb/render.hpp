#pragma once
#include "board.hpp"

// Renderer is read-only: all game state belongs to Board.
void drawBoard(const Board& board);

// Return false for screen coordinates outside the board.
bool screenToCell(int x, int y, const Board& board, int& row, int& col);
