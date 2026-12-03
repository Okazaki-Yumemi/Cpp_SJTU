// 刘培锐 cs2635 525714910036

/*
    说明：
        完成标有 TODO 的任务。
        其他地方需要阅读看懂，但不要修改。

        不用考虑负数情况。

    
    注意:
        本作业不允许出现动态内存相关代码
        即：不允许使用 new 和 delete


    特别说明：
        当加减乘除运算遇到非法分数（如出现 1/2 + 3/0），exit(-1) 即可，暂不要求处理
        测试数据会保证不将奇怪数据带入运算

    题目设计：
        gty
*/

#include <iostream>
using namespace std;

class Fraction {
protected:
    int numerator;   // 分子
    int denominator; // 分母



    // TODO: 把 分数2 的 simplify 函数贴过来
    int gcd(int x, int y){
        return  y == 0? x:gcd(y, x % y);
    }    

    void simplify(){
        while (gcd(this->numerator, this->denominator) != 1)
        {
            int div = gcd(this->numerator, this->denominator);
            this->numerator /= div;
            this->denominator /= div;
        }
    }

public:
    // TODO: 把 分数1 的构造、析构、undefined 函数都贴过来
    Fraction(int x = 0, int y = 1){
        numerator = x;
        denominator = y;

        this->simplify();
    }    
    ~Fraction(){}
    bool undefined() const{
        return this->denominator ==0? true:false;
    }

    bool undefined(){
        return this->denominator ==0? true:false;
    }

    // TODO: 定义成员函数 plus。该函数接收 1 个 int（表示一个整数）。
    // 函数需要返回自己加上这个整数后的结果
    // 执行该函数，不应对原本的分数造成更改
    //
    // 例如：分数 a 为 2/5，
    //     执行 Fraction b = a.plus(2) 后，b 应是 12/5，a 应仍是 2/5 
    //
    // 提示：函数返回类型为 Fraction
    Fraction plus(int x){
        Fraction y = Fraction(this->numerator + x * this->denominator, this->denominator);
        y.simplify();
        return y;
    }


    // TODO: 定义成员函数 plus。该函数接收 1 个 Fraction
    // 函数需要返回自己加上这个分数后的结果
    // 执行该函数，不应对原本的分数造成更改
    //
    // 例如：分数 a 为 2/5，b 为 1/2
    //     执行 Fraction c = a.plus(b) 后，c 应是 9/10，a 应仍是 2/5，b 应仍是 1/2 
    //
    // 提示：函数返回类型为 Fraction
    Fraction plus(Fraction x){
        int common_denominator = x.denominator * this->denominator;
        int new_numerator = x.numerator * this->denominator + this->numerator * x.denominator;

        Fraction y = Fraction(new_numerator,common_denominator);
        y.simplify();
        return y;
    }


    // 该函数（运算符重载）用于让 cout 可以直接输出 Fraction 对象
    // 本学期课程不涉及“运算符重载”相关知识，本函数原理不用理解，知道功能就行
    friend ostream& operator << (ostream& out, const Fraction& fraction);
};


// 该函数（运算符重载）用于让 cout 可以直接输出 Fraction 对象
// 本学期课程不涉及“运算符重载”相关知识，本函数原理不用理解，知道功能就行
ostream& operator << (ostream& out, const Fraction& fraction) {
    if (fraction.undefined()) {
        out << "<undefined>";
    }
    else if (fraction.denominator == 1) {
        cout << fraction.numerator;
    }
    else {
        out << fraction.numerator << " / " << fraction.denominator;
    }
    return out;
}



int main() {
    Fraction a (2, 5);
    Fraction b (1, 2);
    Fraction c (10);
    Fraction d (3, 5);

    cout << "line 1: " << a.plus(b) << endl;
    cout << "line 2: " << a.plus(2) << endl;
    cout << "line 3: " << a << endl;
    cout << "line 4: " << b << endl;
    cout << "line 5: " << c.plus(2) << endl;
    cout << "line 6: " << d.plus(a) << endl;

    return 0;
}


/*

如果你的程序正确，应该输出：

line 1: 9 / 10
line 2: 12 / 5
line 3: 2 / 5
line 4: 1 / 2
line 5: 12
line 6: 1

*/


/*
    附加说明：

        plus 这个函数的取名参考了 kotlin 运算符命名规则，不一定符合传统 c++ 的习惯
        https://kotlinlang.org/docs/operator-overloading.html

        只是提一句，不用理解

*/

