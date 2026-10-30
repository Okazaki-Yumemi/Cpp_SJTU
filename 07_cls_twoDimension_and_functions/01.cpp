/* cs 刘培锐 525714910036*/

#include <iostream>
using namespace std;


int zeller(int y, int m, int d) {
    int c = 0;
    if(m <= 2){
        // q前一年
        m += 12;
        y --;
        c = (y / 100);
    }else{
        c = (y / 100);
    }
    y = y - c*100;
    // 处理完毕，计算
    int w = y + (y/4) + (c/4) - 2*c +(13*(m+1)/5)+ d - 1;

    if(w < 0){
        int x = w / 7;
        w += (-x+1)* 7;
    }
    w = w% 7;

    return w;
}

bool check (int y, int m , int d){
    if(y < 1900 || y >2100){
        return false;
    }
    if(d > 31 || d < 0){
        return false;
    }
    if(m < 0 || m > 12){
        return false;
    }


    if( m == 2){
        if(y%400 == 0 || (y%100 != 0 && y % 4 == 0)){
            if(d > 29){
                return false;
            }
        }else{
            if(d > 28){
                return false;
            }
        }
        return true;
    }

    if( m <= 7){
        // 级数
        if(m% 2){
            if(d > 31 ){
                return false;
            }
        }else{
            if(d > 30){
                return false;
            }
        }
    }else{
        if(m % 2 == 0){
            if(d > 31){
                return false;
            }
        }else{
            if(d > 30){
                return false;
            }
        }
    }

    return true;

}


int main() {

    int y,m,d;
    cin >>y >> m >> d;

    if(!check(y,m,d)){
        std::cout<<"非法"<<endl;
        return 0;
    }

    int w = zeller(y,m,d);

    string x;

    switch (w)
    {
    case 1:
        /* code */
        x = "一";
        break;
    case 2:
        x = "二";
        break;
    case 3:
        x = "三";
        break;
    case 4:
        x = "四";
        break;
    case 5:
        x = "五";
        break;
    case 6:
        x = "六";
        break;
    case 7:
        x = "七";
        break;
    default:
        break;
    }
    std::cout<<x<<endl;

    return 0;
}
