/* 班级 姓名 学号 */
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

/**
 * 生成一个 [a, b] 之间的随机数。
 * 例如，randomInt(1, 3) 表示从 1, 2, 3 之间随机抽一个数。
 */

bool check_numbers_inner_loop(char plate[][26],int x , int y);

int randomInt(int a, int b) {
    return (rand() % (b - a + 1)) + a;
}

bool check_bombs(char plate[][26]){
    int sum = 0;
    for(int i = 0 ; i < 10;  i++){
        for(int j = 0 ; j <26 ; j++){
            if(plate[i][j] == '*'){
                sum ++;
            }
        }
    }
    return sum == 50;
}


bool check_numbers_outer_loop(char plate[][26]){
    for(int x = 0 ; x < 10; x++){
        for(int y = 0; y < 26; y++){
            if(plate[x][y] >= '0' && plate[x][y] <= '9'){
                if(!check_numbers_inner_loop(plate,x,y)){
                    return false;
                }
            }
        }
    }
    return true;
}

// 传入前默认x,y位置上的是数字
bool check_numbers_inner_loop(char plate[][26],int x , int y){
    // x>1 ，我们才检测左侧
    int sum = 0;
    for(int dx = -1; dx <= 1; dx ++){
        for(int dy = -1; dy <= 1; dy++){
            int real_y = dy + y;
            int real_x = dx + x;

            if(real_x < 0 || real_x >= 10){
                //x非合法位置
                continue;
            }
            if(real_y < 0 || real_y >= 26){
                continue;
            }

            if(plate[real_x][real_y] == '*'){
                sum ++;
            }
        }
    }
    return sum == (plate[x][y]-'0');
}


int main () {

    char plate[10][26] = {'0'};
    
    char x ;
    int i = 0;

    for(int i = 0; i < 10 ; i++){
        for(int j = 0 ; j < 26 ; j++){
            cin >> x;
            plate[i][j] = x;
        }
    }

    if(check_bombs(plate)&&check_numbers_outer_loop(plate)){
        std::cout<<'Y'<<endl;
        return 0;
    }else{
        std::cout<<'N'<<endl;
        return 0;
    }
}
