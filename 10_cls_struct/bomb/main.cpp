
#include "board.hpp"
#include "render.hpp"
#include "cgt/cgt.h"

int main() {
    Board board{};
    initBoard(board);

    cgt_init();
    drawBoard(board);

    bool running = true;

    while (running) {
        bool redraw = false;

        // 键盘事件
        while (cgt_has_key()) {
            char key = 0;
            cgt_get_key(key);

            if (key == 'q' || key == 'Q') {
                running = false;
                break;
            }

            if (key == 'r' || key == 'R') {
                initBoard(board);
                redraw = true;
            }
        }

        if (!running) break;

        // 鼠标事件
        while (cgt_has_mouse()) {
            int x = 0, y = 0;
            int button = 0, event = 0;

            cgt_get_mouse(x, y, button, event);

            if (event != MOUSE_CLICK &&
                event != MOUSE_DOUBLECLICK)
                continue;

            int row = 0, col = 0;

            if (!screenToCell(x, y, board, row, col))
                continue;

            if (button == MOUSE_BUTTON_LEFT) {
                revealCell(board, row, col);
                redraw = true;
            }
            else if (button == MOUSE_BUTTON_RIGHT) {
                if (board.cells[row][col].isFlagged) {
                    unFlag(board, row, col);
                } else {
                    setFlag(board, row, col);
                }

                redraw = true;
            }
        }

        // 统一刷新画面
        if (redraw) {
            drawBoard(board);
        }

        // 避免事件循环占满 CPU
        cgt_msleep(12);
    }

    cgt_close();
    return 0;
}
