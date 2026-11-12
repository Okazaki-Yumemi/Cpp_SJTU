// 班级 姓名 学号
#include <iostream>
using namespace std;


// 阅读下面三个函数，然后完成 main 函数内的填空题。


void f1() {
	static int x = 0;  // 定义静态局部变量 x
	x += 1;
	cout << x << endl;
}


void f2() {
	int y = 0;  // 定义局部变量 y
    y += 1;
	cout << y << endl;
}


int z = 0;  // 定义全局变量 z
void f3() {
	z += 1;
	cout << z << endl;
}



int main() {

	// 认真阅读程序，思考分析，在每个下划线处填写一个数字。不许在其他任何地方做更改。
    // 注意，要把下划线删掉，然后填写你的答案。

	cout << "第一次调用 f1()。" << endl;
	cout << "x += 1 前，x 的值是 "        << 0 << endl;
	cout << "x += 1 后，cout 输出的 x 是 " << 1 << endl;
	cout << endl;

	cout << "第二次调用 f1()。" << endl;
	cout << "x += 1 前，x 的值是 "        << 1 << endl;
	cout << "x += 1 后，cout 输出的 x 是 " << 2 << endl;
	cout << endl;

	cout << "第三次调用 f1()。" << endl;
	cout << "x += 1 前，x 的值是 "        << 2 << endl;
	cout << "x += 1 后，cout 输出的 x 是 " << 3 << endl;
	cout << endl;

	////////////////////////////////////////////////////
	
	cout << "第一次调用 f2()。" << endl;
	cout << "y += 1 前，y 的值是 "        << 0 << endl;
	cout << "y += 1 后，cout 输出的 y 是 " << 1 << endl;
	cout << endl;

	cout << "第二次调用 f2()。" << endl;
	cout << "y += 1 前，y 的值是 "        << 0 << endl;
	cout << "y += 1 后，cout 输出的 y 是 " << 1 << endl;
	cout << endl;

	cout << "第三次调用 f2()。" << endl;
	cout << "y += 1 前，y 的值是 "        << 0 << endl;
	cout << "y += 1 后，cout 输出的 y 是 " << 1 << endl;
	cout << endl;

	////////////////////////////////////////////////////
	
	cout << "第一次调用 f3()。" << endl;
	cout << "z += 1 前，z 的值是 "        << 0 << endl;
	cout << "z += 1 后，cout 输出的 z 是 " << 1 << endl;
	cout << endl;

	cout << "第二次调用 f3()。" << endl;
	cout << "z += 1 前，z 的值是 "        << 1 << endl;
	cout << "z += 1 后，cout 输出的 z 是 " << 2 << endl;
	cout << endl;

	cout << "第三次调用 f3()。" << endl;
	cout << "z += 1 前，z 的值是 "        << 2 << endl;
	cout << "z += 1 后，cout 输出的 z 是 " << 3 << endl;
	cout << endl;



	return 0;
}


