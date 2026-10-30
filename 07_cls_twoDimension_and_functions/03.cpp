/* CS2635 刘培锐 525714910036 */
#include <iostream>
using namespace std;

bool check_row(int a[][9], int row){

    int check[10] = {0};
    for(int i = 0; i  < 9 ; i++){
        if(check[a[row][i]]){
            return false;
        }else{
            check[a[row][i]]++;
        }
    }
    return true;
}

bool check_col(int a[][9], int col){
    int check[10] = {0};
    for(int i = 0; i  < 9 ; i++){
        if(check[a[i][col]]){
            return false;
        }else{
            check[a[i][col]]++;
        }
    }
    return true;
}

bool check_block (int a[][9], int start_x, int start_y){
    int check[10] = {0};

    for(int i = 0 ; i < 3 ; i++){
        for(int j = 0 ; j < 3 ; j ++){
            if(check[a[start_x+i][start_y+j]]){
                return false;
            }
            check[a[start_x+i][start_y+j]] ++;
        }
    }
    return true;
}


int main() {

    int a[9][9];

    int x;
    for(int i = 0 ; i < 9 ; i++){
        for(int j = 0 ; j < 9 ; j++ ){
            cin >>x;
            a[i][j] = x;
        }
    }
    bool check = true;

    for(int i = 0; i < 9 ; i++){
        if(!check_row(a,i)){
            check = false;
        }
        if(!check_col(a,i)){
            check = false;
        }
    }

    for(int start_x = 0 ; start_x < 9 ; start_x+=3){
        for(int start_y = 0; start_y < 9; start_y +=3){
            if(!check_block(a,start_x,start_y)){
                check = false;
            }
        }
    }

    if(check){
        std::cout<<"是数独的解"<<"\n";
    }else{
        std::cout<<"不是数独的解"<<"\n";
    }

    return 0;

}
