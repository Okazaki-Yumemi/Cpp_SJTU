// cs2635 刘培锐 525714910036

#include <iostream>  // 不许添加其他头文件。
using namespace std;


// swap 函数的功能是交换传入的两个数。比如：
/*

    int a = 1, b = 2;
    swap(a, b);
    cout << "a: " << a << ", b: " << b;

    // 应该输出：a: 2, b: 1

*/

// 下面有 5 个 swap 函数的实现。但不一定是正确的。阅读ta们，然后在 main 函数内，按照要求填写调用ta们后，变量的值。
// main 函数内不许调用任何一个 swap。所有答案必须是你自己人脑计算出来，然后按要求填写的。
// 当然，你可以自己在自己的电脑上调用这几个 swap，观察结果，然后思考。



void swap1(int x, int y) {
	int t = x;
	x = y;
	y = t;
}


void swap2(int* x, int* y) {
	int* t = x;
	x = y;
	y = t;
}



void swap3(int* x, int* y) {
	int t = *x;
	*x = *y;
	*y = t;
}


void swap4(int* x, int* y) {
	int* t;
	*t = *x;
	*x = *y;
	*y = *t;
}


void swap5(int& x, int& y) {
	int t = x;
	x = y;
	y = t;
}



int main() {
	int a, b;
	int a_ans, b_ans;

    // 说明：不要在 main 函数内调用任何一个 swap。计算结果应该是你看懂这些 swap 后，自己人脑推理得到的。
    //      当然，你可以在自己的 vscode 里适当调用以体会这些 swap 的区别。
    //      把你人脑计算得到的答案填写到 ______ 处。注意，要删掉所有下划线，仅保留你的结果。你的结果应该是纯数字形式。
    // 如：
    /*
        a_ans = 1896;
        b_ans = 1907;
    */ 


	// 调用 swap1(a, b) 后，a 应该是 ______，b 应该是 ______。
	// 把你的答案填写给 a_ans 和 b_ans。
	a = 1;
	b = 2;
    // swap1(a, b);
	a_ans = 1;
	b_ans = 2;
	cout << "After swap1: a is " << a_ans << ", b is " << b_ans << endl;


	
	// 调用 swap2(&a, &b) 后，a 应该是 ______，b 应该是 ______。
	a = 3;
	b = 4;
    // swap2(&a, &b);
	a_ans = 3;
	b_ans = 4;
	cout << "After swap2: a is " << a_ans << ", b is " << b_ans << endl;


	// 调用 swap3(&a, &b) 后，a 应该是 ______，b 应该是 ______。
	a = 5;
	b = 6;
    // swap3(&a, &b);
	a_ans = 6;
	b_ans = 5;
	cout << "After swap3: a is " << a_ans << ", b is " << b_ans << endl;


	// 调用 swap4(&a, &b) 后，a 应该是 ______，b 应该是 ______。
	a = 7;
	b = 8;
    // swap4(&a, &b);
	a_ans = 8;
	b_ans = 7;
	cout << "After swap4: a is " << "ERROR" << ", b is " << "ERROR" << endl;  // 思考 swap4 错在哪里。


	// 调用 swap5(a, b) 后，a 应该是 ______，b 应该是 ______。
	a = 9;
	b = 10;
    // swap5(a, b);
	a_ans = 10;
	b_ans = 9;
	cout << "After swap5: a is " << a_ans << ", b is " << b_ans << endl;



	return 0;
}

