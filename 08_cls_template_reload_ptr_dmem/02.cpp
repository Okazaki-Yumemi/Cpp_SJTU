#include <iostream>
using namespace std;


// 在这里用函数模板方法实现一个函数。
// 函数名：size_of
// 函数返回类型：int

template<typename T>
int size_of(T val){
    return sizeof(val);
}

// 仅可定义一个函数！用模板的方式支持不同数据类型。




// main函数不许动。
int main() {
    int a = 1;
    long b = 2;
    long long c = 3;
    float d = 4;
    double e = 5;
    bool f = true;

    cout << (size_of(a) == sizeof(a) ? "OK" : "NO") << endl;  // 如果你的函数返回结果和编译器函数 sizeof 返回值一样，就报告 "OK"。
    cout << (size_of(b) == sizeof(b) ? "OK" : "NO") << endl;
    cout << (size_of(c) == sizeof(c) ? "OK" : "NO") << endl;
    cout << (size_of(d) == sizeof(d) ? "OK" : "NO") << endl;
    cout << (size_of(e) == sizeof(e) ? "OK" : "NO") << endl;
    cout << (size_of(f) == sizeof(f) ? "OK" : "NO") << endl;


    return 0;
}

