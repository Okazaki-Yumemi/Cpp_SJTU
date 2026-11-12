#include <iostream>
using namespace std;

// 阅读代码，把下划线改成你人脑计算得到的数字。
// 填入的应该是一个数字。不要直接填 a.
// 当然，你可以在自己的电脑上直接填 a，观察现象，思考原因。


int a = 1;


void f1(int a) {
    cout << a << endl;
}


void f2() {
    a++;
    cout << a << endl;
}


void f3() {
    int a = 5;
    cout << a << endl;
}


void f4() {
    static int a = 200;
    a++;
    cout << a << endl;
}


void f5(int& a) {
    a += 1000;
    cout << a << endl;
}


int main() {
    // cout << a;
    cout << "上面那行 cout 应该输出：" << 1 << "，操作的是在第 " << 9 << " 行定义的 a." << endl;

    int a = 2;

    // cout << a;
    cout << "上面那行 cout 应该输出：" << 2 << "，操作的是在第 " << 46 << " 行定义的 a."<<endl;

    for (int a = 3; a < 4; a++) {
        // cout << a;
        cout << "上面那行 cout 应该输出：" << 3 << "，操作的是在第 " << 51 << " 行定义的 a."<<endl;
    }

    
    // cout << a;
    cout << "上面那行 cout 应该输出：" << 2 << "，操作的是在第 " << 46 << " 行定义的 a."<<endl;


    if (true) {
        // cout << a;
        cout << "上面那行 cout 应该输出：" << 2 << "，操作的是在第 " << 46 << " 行定义的 a."<<endl;

        a += 100;

        // cout << a;
        cout << "上面那行 cout 应该输出：" << 102 << "，操作的是在第 " << 46 << " 行定义的 a."<<endl;

        int a = 4;
    
        // cout << a;
        cout << "上面那行 cout 应该输出：" << 4 << "，操作的是在第 " << 70 << " 行定义的 a."<<endl;

        a += 100;

        // cout << a;
        cout << "上面那行 cout 应该输出：" << 104 << "，操作的是在第 " << 70 << " 行定义的 a."<<endl;
    }


    // cout << a;
    cout << "上面那行 cout 应该输出：" << 102 << "，操作的是在第 " << 46 << " 行定义的 a."<<endl;


    // f1(10);
    cout << "上面那行函数调用应该输出：" << 10 << "，操作的是在第 " << 12 << " 行定义的 a."<<endl; //mark


    // f2();
    cout << "上面那行函数调用应该输出：" << 2 << "，操作的是在第 " << 9 << " 行定义的 a."<<endl;


    // f3();
    cout << "上面那行函数调用应该输出：" << 5 << "，操作的是在第 " << 24 << " 行定义的 a."<<endl;


    // f4();
    cout << "上面那行函数调用应该输出：" << 201 << "，操作的是在第 " << 30 << " 行定义的 a."<<endl;


    // f4();
    cout << "上面那行函数调用应该输出：" << 202 << "，操作的是在第 " << 30 << " 行定义的 a."<<endl;


    // cout << a;
    cout << "上面那行 cout 应该输出：" << 102 << "，操作的是在第 " << 46 << " 行定义的 a."<<endl;


    switch (2) {
        case 1:
        case 2:
        case 3: {
            int a = 300;

            // cout << a;
            cout << "上面那行 cout 应该输出：" << 300 << "，操作的是在第 " << 114 << " 行定义的 a."<<endl;

            // f5(a);
            cout << "上面那行函数调用应该输出：" << 1300 << "，操作的是在第 " << 114 << " 行定义的 a."<<endl;

            // cout << a;
            cout << "上面那行 cout 应该输出：" << 1300 << "，操作的是在第 " << 114 << " 行定义的 a."<<endl;

            break;
        }

        case 4: {
            break;   
        }

        default: {
            break;
        }
    }

    // cout << a;
    cout << "上面那行 cout 应该输出：" << 102 << "，操作的是在第 " << 46 << " 行定义的 a."<<endl;

    return 0;
}
