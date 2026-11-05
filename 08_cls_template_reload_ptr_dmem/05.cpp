// 班级 姓名 学号
#include <cstring>
#include <iostream>
using namespace std;

// 不允许定义其他函数
// 不允许定义全局变量


// 函数功能：求字符串 str 的长度
// 返回值：字符串长度
int sjtu_strlen(const char* str) {
    // 不允许用类似 *(p + i) 的方式读取内容，
    // 不允许用类似 p[i] 的方式读取内容，
    // 只允许用 *p 的方式读取内容。

    // 不允许调用任何系统函数，如 strlen
    const char* p = str;

    while(*p != '\0'){
        p++;
    }

    return p - str;

}


int main() {
    const char* str1 = "hello";
    const char* str2 = "sjtu\01896";
    const char* str3 = "Sun shixuan is nice!!";


    cout << (strlen(str1) == sjtu_strlen(str1) ? "OK" : "NO") << endl;
    cout << (strlen(str2) == sjtu_strlen(str2) ? "OK" : "NO") << endl;
    cout << (strlen(str3) == sjtu_strlen(str3) ? "OK" : "NO") << endl;


    return 0;
}
