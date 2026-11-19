#include "board.hpp"

// 在 [low, high] 范围内生成随机整数
int randInt(int low, int high) {
    static bool initialized = false;

    if (!initialized) {
        srand((unsigned int)time(nullptr));
        initialized = true;
    }

    return low + rand() % (high - low + 1);
}

void resetCell(Cell& cell){
    cell.adjacentMines = 0;
    cell.isFlagged = false;
    cell.isMine = false;
    cell.isRevealed = false;
}

void initBoard(Board& Board){
    Board.mineCount = 20;
    Board.revealedCount = 0;
    Board.flaggedCount = 0;
    Board.flaggedBomb = 0;
    
    Board.FirstClick = true;
    Board.gameOver = false;
    Board.won = false;
    Board.explodedRow = -1;
    Board.explodedCol = -1;



    for(int i = 0 ; i < Board.rows; i++){
        for(int j = 0 ; j < Board.cols; j++){
            Cell& cell = Board.cells[i][j];

            resetCell(cell);
        }
    }
}
void placeMine(Board& Board,int saferow,int safecol){
    int placed = 0;
    while(placed < Board.mineCount){
        int r = randInt(0,Board.rows - 1);
        int c = randInt(0,Board.cols - 1);
        //donothing
        if((r >= saferow -1 && r <= saferow + 1) && (c >= safecol -1 && c <= safecol + 1)){
            continue;
        }

        if(Board.cells[r][c].isMine == true){
            continue;
        }

        Board.cells[r][c].isMine = true;
        placed++;
    }
}

int countMine(Board& Board,int row, int col){
    int cnt = 0;
    for(int dx = -1; dx <= 1; dx++){
        for(int dy = -1; dy <=1 ; dy ++){
            if((row + dx) < 0 || (row+dx)>= Board.rows){
                continue;
            }
            if((col + dy) < 0 || (col + dy) >= Board.cols){
                continue;
            }
            if (Board.cells[row+dx][col+dy].isMine)
            {
                /* code */
                cnt ++;
            }
        }
    }
    return cnt;
}
void reveal_helper(Board& Board,int row, int col){
    //先做拦截
    //展开别的，这种情况下不会爆炸
    //连续展开只能是左，右，上，下.
    //左，右，上，下的特征是abs(dx) + abs(dy) = 1;
    for(int dx = -1; dx <= 1; dx++){
        for(int dy = -1; dy <=1 ; dy++){
            if((row + dx) < 0 || (row+dx)>= Board.rows){
                continue;
            }
            if((col + dy) < 0 || (col + dy) >= Board.cols){
                continue;
            }  
            //不是正的不展开,是自己也不展开，防止无限递归.
            int new_row = row + dx;
            int new_col = col + dy;
            Cell& cell = Board.cells[new_row][new_col];
            if(cell.isMine){
                continue;
            }else if(cell.isFlagged){
                continue;
            }else if(cell.isRevealed){
                continue;
            }else{
                cell.adjacentMines = countMine(Board,new_row,new_col);
                Board.revealedCount ++;
                cell.isRevealed = true;
                if(cell.adjacentMines == 0){
                    //是0的安全格子才展开
                    reveal_helper(Board, new_row, new_col);
                }
            }
        }
    }
}
// 这个函数是暴露给外面的，用作点击的反馈
void revealCell(Board& Board, int row, int col){
    //先做拦截
    if(row < 0|| row >= Board.rows){
        return;
    }
    if(col < 0 || col >= Board.cols){
        return;
    }

    if(Board.FirstClick){
        if(Board.cells[row][col].isFlagged){
            return;
        }
        Board.FirstClick = false;
        //初始化棋盘.
        placeMine(Board,row,col);
        Board.cells[row][col].adjacentMines = countMine(Board,row,col);
        Board.cells[row][col].isRevealed = true;
        Board.revealedCount ++;
        reveal_helper(Board,row,col);
    }else{
        if(Board.cells[row][col].isRevealed){
            return;
        }
        if(Board.cells[row][col].isMine){
            //爆了
            Board.gameOver = true;
            Board.explodedRow = row;
            Board.explodedCol = col;
            return;
        }
        if(Board.cells[row][col].isFlagged){
            //如果Flag了，不准点。必须取消才行
            return;
        }
        //如果不是，显示数字.
        Board.cells[row][col].adjacentMines = countMine(Board,row,col);
        Board.cells[row][col].isRevealed = true;
        Board.revealedCount ++;
        //递归的展开别的
        //单独写一个函数
        if(Board.cells[row][col].adjacentMines == 0){
            reveal_helper(Board,row,col);
        }
    }

    if(checkWin(Board)){
        Board.won = true;
        Board.gameOver = true;
    }
}

void setFlag(Board& Board, int row, int col){
    // setFlag只有是雷的时候才加数目
    if(row < 0|| row >= Board.rows){
        return;
    }
    if(col < 0 || col >= Board.cols){
        return;
    }
    

    Cell& cell = Board.cells[row][col];
    if(cell.isFlagged){
        return;
    }
    if (Board.gameOver || cell.isRevealed) {
        return;
    }
    cell.isFlagged = true;
    Board.flaggedCount ++;
    if(cell.isMine){
        Board.flaggedBomb ++;
    }
    return;
}

void unFlag(Board& Board, int row, int col){
    // setFlag只有是雷的时候才加数目
    if(row < 0|| row >= Board.rows){
        return;
    }
    if(col < 0 || col >= Board.cols){
        return;
    }
    Cell& cell = Board.cells[row][col];
    if(cell.isFlagged == false){
        return;
    }
    if (Board.gameOver || cell.isRevealed) {
        return;
    }

    cell.isFlagged = false;
    Board.flaggedCount --;
    if(cell.isMine){
        Board.flaggedBomb --;
    }
    return;
}
bool checkLose(const Board& board) {
    return board.gameOver && !board.won;
}

bool checkWin(const Board& board) {
    return board.revealedCount ==
           board.rows * board.cols - board.mineCount;
}