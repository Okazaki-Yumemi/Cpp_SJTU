#include <cstdlib>
#include <ctime>
#pragma once
//一个格子
//一个格子我们应该有哪些状态呢，首先是不是地雷，是不是揭露了的，
//旁边有多少雷，是否被标记这几个状态
using namespace std;



struct Cell
{
    /* data */
    bool isMine = false;
    bool isRevealed = false;
    bool isFlagged = false;
    int adjacentMines = 0;
};

//棋盘
//棋盘应该里面放上数组，维护棋盘的总大小，维护游戏的情况和数量
//以及是不是第一次点击等等
struct Board
{
    /* data */
    int rows = 9;
    int cols = 16;
    int mineCount = 20;
    Cell cells[16][30]{};


    int revealedCount = 0;
    int flaggedCount = 0;
    int flaggedBomb = 0;
    
    bool FirstClick = true;
    bool gameOver = false;
    bool won = false;

    int explodedRow = -1;
    int explodedCol = -1;

};

//我们要为broad实现方法.
//初始化棋盘
void initBoard(Board& Board);
void resetCell(Cell& cell);
//点击
void revealCell(Board& Board, int row, int col);
//布雷
void placeMine(Board& Board,int saferow,int satecol);
int  countMine(Board& Board,int row, int col);
void reveal_helper(Board& Board,int row, int col);

//flag
void setFlag(Board& Board, int row, int col);
void unFlag(Board& Board, int row, int col);

//检查状态
bool checkLose(const Board& Board);
bool checkWin(const Board& Board);

