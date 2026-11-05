// 班级 姓名 学号

#include <iostream>
using namespace std;


// 实现并仅实现一个函数，名字叫 max1
// 该函数接收两个输入参数，参数类型不知道，但保证这两个参数的类型是一样的。
// 返回类型和传入参数的类型一样。
// 函数功能是把传入的两个参数中较大的那个返回回去。

// TODO: 实现 max1
template<typename T>
T max1(T a, T b){
    return (a>b)? a:b;
}

// 实现并仅实现一个函数，名字叫 min1
// 该函数接收两个输入参数，参数类型不知道，两个参数的类型可能不一样。
// 该函数不需要任何返回值（返回类型为 void）
// 函数功能是把传入的两个参数中较小的那个直接输出（cout）。输出后记得再输出一个换行（cout << endl）。

// TODO: 实现 min1
template<typename T, typename U>
void min1(T a, U b){
    if(a < b){
        std::cout<<a<<endl;
    }else{
        std::cout<<b<<endl;
    }
}


// main 函数覅动。
int main() {
    int i1 = 1, i2 = 2;
    long long l1 = 4, l2 = 3;
    double d1 = 5.1, d2 = 6.2;
    float f1 = 8.1, f2 = 7.2;

    cout << "max1 test" << endl;
    
    cout << max1(i1, i2) << endl;
    cout << max1(l1, l2) << endl;
    cout << max1(d1, d2) << endl;
    cout << max1(f1, f2) << endl;

    cout << "---------" << endl;
    
    cout << "min1 test" << endl;
        
    min1(i1, l2);  // 应该输出 1
    min1(d1, d2);  // 应该输出 5.1
    min1(f1, l1);  // 应该输出 4
    min1(i1, d1);  // 应该输出 1
    min1(i2, i1);  // 应该输出 1
    min1('a', 99);  // 应该输出 a


    return 0;
}

