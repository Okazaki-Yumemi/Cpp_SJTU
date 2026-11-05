/* 班级 姓名 学号 */
#include <iostream>
#include <cstring>
using namespace std;

// 不需要定义其他函数

// 不允许定义全局变量和静态局部变量

bool str_is_rev(const char *str)
{
	// 你可以按需完成这个函数

    /*
        这个函数只允许定义指针。不允许定义任何其他类型变量

        char* a   <-- 可
        char a    <-- 不可
        int  i    <-- 不可

        for (int i; ...)    <-- 不可
        for (char* c; ...)  <-- 可
    */

    // 注意：考虑到之前的作业已经实现了 sjtu_strlen，
    //      本题你可以直接使用系统函数 strlen 完成长度测量。

    const char* p = str;

    while(*p != '\0'){
        p++;
    }

    // p-> \0
    p --;
    const char* q = str;
    while(q + 1 < p){
        if(*q != *p){
            return false;
        }
        p--;
        q++;
    }
    return true;
}

// 下方代码不要动！！


int main()
{
	char str[81];
	// cout << "请输入一个长度小于80的字符串（回文串）" << endl;
	fgets(str, 81, stdin);
	
    // 开始处理多读入的换行符号。你可以读一下这个逻辑，了解指针怎么用。
    char *p;
	for (p = str; (*p) != '\r' && (*p) != '\n'; p++)
		;
	*p = '\0';

    // 判断是否为回文。
	if (str_is_rev(str))
		cout << "yes" << endl;
	else
		cout << "no" << endl;

	return 0;
}
