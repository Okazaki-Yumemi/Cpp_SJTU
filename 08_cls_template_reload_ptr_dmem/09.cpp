/* 学号 班级 姓名 */
#include <iostream>
#include <iomanip>
#include <cstdio>
using namespace std;

// 下面这三行用来避免你不小心使用循环。
// 不许删除！不许用奇奇怪怪的方法绕过！
#define while ERROR
#define goto ERROR
#define for ERROR

/* -----------------------------------------------------------------------------------
        允许   ：按需增加一个或多个函数，但是所有增加的函数中不允许任何形式的循环
                 定义符号常量
                 定义const型变量
        不允许 ：定义全局变量
   ----------------------------------------------------------------------------------- */

/***************************************************************************
  函数名称：
  功    能：正向或反向打印三角塔
  输入参数：order - 0 ：正三角形塔
            order - 1 ：倒三角形塔
  返 回 值：
  说    明：
***************************************************************************/
void print_single_layer(char start_ch, char end_ch) {
    cout << start_ch;

    if (start_ch == end_ch) {
        return;
    }

    if (start_ch < end_ch) {
        print_single_layer(start_ch + 1, end_ch);
    } else {
        print_single_layer(start_ch - 1, end_ch);
    }

    cout << start_ch;
}

void print_space(int n){
    if(n == 0){
        return;
    }
    std::cout<<" ";
    print_space(n-1);
}

void tower_helper(char start_ch, char end_ch,
                  char current, int order)
{
    if (current > end_ch)
        return;

    if (order == 0) {
        // 正三角：缩进逐层减少
        print_space(end_ch - current);
        print_single_layer(current, start_ch);
    } else {
        // 倒三角：缩进逐层增加
        print_space(current - start_ch);
        print_single_layer(current, end_ch);
    }

    cout << '\n';

    // 两种情况都先打印，再递归
    tower_helper(start_ch, end_ch, current + 1, order);
}


void print_tower(char start_ch, char end_ch, int order)
{
	/* 按需实现，函数中不允许任何形式的循环，不允许定义静态局部变量 */
    tower_helper(start_ch,end_ch,start_ch,order);
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：main函数不准修改
***************************************************************************/
int main()
{
	char end_ch;
#undef while  // 为了让 main 函数使用 while。你不许这样用
	/* 键盘输入结束字符(仅大写有效) */
	while (1) {
		cout << "请输入结束字符(A~Z)" << endl;
		end_ch = getchar();			//读缓冲区第一个字符
		while (getchar() != '\n')	//清空缓冲区剩余字符
			;
		if (end_ch >= 'A' && end_ch <= 'Z')
			break;
	}

	/* 正三角字母塔(中间为A) */
	cout << setfill('=') << setw(((long long)end_ch - 'A') * 2 + 1) << '=' << endl;/* 按字母塔最大长度输出= */
	cout << "正三角字母塔" << endl;
	cout << setfill('=') << setw(((long long)end_ch - 'A') * 2 + 1) << '=' << endl;/* 按字母塔最大长度输出= */
	print_tower('A', end_ch, 0);
	cout << endl;

	/* 倒三角字母塔(两边为A) */
	cout << setfill('=') << setw(((long long)end_ch - 'A') * 2 + 1) << '=' << endl; /* 按字母塔最大长度输出= */
	cout << "倒三角字母塔" << endl;
	cout << setfill('=') << setw(((long long)end_ch - 'A') * 2 + 1) << '=' << endl; /* 按字母塔最大长度输出= */
	print_tower('A', end_ch, 1);
	cout << endl;

	return 0;
}
