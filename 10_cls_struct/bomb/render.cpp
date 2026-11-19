#include "render.hpp"
#include "cgt/cgt.h"

namespace {
constexpr int ORIGIN_X = 3;
constexpr int ORIGIN_Y = 5;
constexpr int CELL_W = 4;
constexpr int CELL_H = 2;

int numberColor(int number) {
    switch (number) {
        case 1: return COLOR_BLUE;
        case 2: return COLOR_GREEN;
        case 3: return COLOR_RED;
        case 4: return COLOR_MAGENTA;
        case 5: return COLOR_LIGHT_RED;
        case 6: return COLOR_CYAN;
        case 7: return COLOR_BLACK;
        default: return COLOR_LIGHT_BLACK;
    }
}

void drawCell(const Board& board, int row, int col) {
    const Cell& cell = board.cells[row][col];
    const int x = ORIGIN_X + col * CELL_W;
    const int y = ORIGIN_Y + row * CELL_H;
    const bool showingMines = board.gameOver && !board.won;
    int bg = (row + col) % 2 ? COLOR_GREEN : COLOR_LIGHT_GREEN;
    int fg = COLOR_BLACK;
    char symbol = '#';

    if (cell.isRevealed) {
        bg = (row + col) % 2 ? COLOR_WHITE : COLOR_LIGHT_WHITE;
        if (cell.adjacentMines > 0) {
            symbol = static_cast<char>('0' + cell.adjacentMines);
            fg = numberColor(cell.adjacentMines);
        } else {
            symbol = ' ';
        }
    } else if (showingMines && row == board.explodedRow && col == board.explodedCol) {
        symbol = 'X';
        bg = COLOR_LIGHT_RED;
        fg = COLOR_WHITE;
    } else if (cell.isFlagged) {
        symbol = 'F';
        fg = COLOR_RED;
        bg = COLOR_LIGHT_YELLOW;
        if (showingMines && !cell.isMine) symbol = '!';
    } else if (showingMines && cell.isMine) {
        symbol = '*';
        bg = COLOR_LIGHT_RED;
        fg = COLOR_BLACK;
    }

    cgt_print_str("    ", x, y, fg, bg);
    cgt_print_str("    ", x, y + 1, fg, bg);
    cgt_print_char(symbol, x + 1, y, fg, bg);
}
} // namespace

bool screenToCell(int x, int y, const Board& board, int& row, int& col) {
    // Check bounds before division (negative values would otherwise truncate toward zero).
    if (x < ORIGIN_X || y < ORIGIN_Y ||
        x >= ORIGIN_X + board.cols * CELL_W ||
        y >= ORIGIN_Y + board.rows * CELL_H) return false;
    col = (x - ORIGIN_X) / CELL_W;
    row = (y - ORIGIN_Y) / CELL_H;
    return true;
}

void drawBoard(const Board& board) {
    cgt_clear_screen();
    cgt_print_str("MINESWEEPER", ORIGIN_X, 0, COLOR_LIGHT_CYAN);
    cgt_print_str("Mines:", ORIGIN_X, 1, COLOR_LIGHT_WHITE);
    cgt_print_int(board.mineCount, ORIGIN_X + 7, 1, COLOR_LIGHT_WHITE);
    cgt_print_str("Flags:", ORIGIN_X + 15, 1, COLOR_LIGHT_WHITE);
    cgt_print_int(board.flaggedCount, ORIGIN_X + 22, 1, COLOR_LIGHT_WHITE);
    cgt_print_str("Remaining:", ORIGIN_X + 31, 1, COLOR_LIGHT_WHITE);
    cgt_print_int(board.mineCount - board.flaggedCount,
                  ORIGIN_X + 42, 1, COLOR_LIGHT_WHITE);

    cgt_print_str("Left: reveal    Right: flag    R: restart    Q: quit",
                  ORIGIN_X, 2, COLOR_LIGHT_WHITE);
    for (int c = 0; c < board.cols; ++c) {
        cgt_print_int(c + 1, ORIGIN_X + c * CELL_W + 1, ORIGIN_Y - 1,
                      COLOR_LIGHT_BLACK);
    }
    for (int r = 0; r < board.rows; ++r) {
        cgt_print_int(r + 1, 0, ORIGIN_Y + r * CELL_H,
                      COLOR_LIGHT_BLACK);
        for (int c = 0; c < board.cols; ++c) drawCell(board, r, c);
    }

    const int footerY = ORIGIN_Y + board.rows * CELL_H + 1;
    if (board.won) {
        cgt_print_str("YOU WIN! Press R to play again, Q to quit.",
                      ORIGIN_X, footerY, COLOR_LIGHT_GREEN);
    } else if (checkLose(board)) {
        const char* msg = board.explodedRow < 0
            ? "INVALID BOARD SETUP. Press R to restart."
            : "BOOM! Press R to retry, Q to quit.";
        cgt_print_str(msg, ORIGIN_X, footerY, COLOR_LIGHT_RED);
    } else if (board.FirstClick) {
        cgt_print_str("First left-click opens a safe 3x3 area.",
                      ORIGIN_X, footerY, COLOR_LIGHT_YELLOW);
    }
}
