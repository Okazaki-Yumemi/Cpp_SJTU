// 班级 姓名 学号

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

    int gcd(int x, int y){
            return  y == 0? x:gcd(y, x % y);
    }  

    // TODO: 把 分数2 的 simplify 函数贴过来
    void simplify(){
            while (gcd(this->numerator, this->denominator) != 1)
            {
                int div = gcd(this->numerator, this->denominator);
                this->numerator /= div;
                this->denominator /= div;
            }
    }

public:
    // TODO: 把 分数1 的构造、析构、undefined、2个plus、2个plusAssign 函数都贴过来
    Fraction(int x = 0, int y = 1){
        numerator = x;
        denominator = y;
    }
    ~Fraction(){
    }

    bool undefined() const{
            return this->denominator ==0? true:false;
        }

    bool undefined(){
        return this->denominator ==0? true:false;
    }
    
    Fraction plus(int x) const{
        Fraction y = Fraction(this->numerator + x * this->denominator, this->denominator);
        y.simplify();
        return y;
    }

    Fraction plus(Fraction x) const{
        int common_denominator = x.denominator * this->denominator;
        int new_numerator = x.numerator * this->denominator + this->numerator * x.denominator;

        Fraction y = Fraction(new_numerator,common_denominator);
        y.simplify();
        return y;
    }    

    

    // TODO: 阅读 main 函数。本题与前面题目的区别在于，部分类对象为 const 的
    // 你需要对 Fraction 已有的成员函数做一些修改，使 main 函数可以正常运行
    // 本题通过后，可将 分数4 的 Fraction 类删掉，换成本题的，应仍能顺利通过 分数4 题目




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
        out << fraction.numerator;
    }
    else {
        out << fraction.numerator << " / " << fraction.denominator;
    }
    return out;
}



int main() {
    const Fraction a (2, 5);
    Fraction b (1, 10);
    const Fraction c (2, 0);


    // 应该输出：line 1: a is undefined? no
    cout << "line 1: a is undefined? " << (a.undefined() ? "yes" : "no") << endl;

    // 应该输出：line 2: c is undefined? yes
    cout << "line 2: c is undefined? " << (c.undefined() ? "yes" : "no") << endl;

    cout << "line 3: " << a.plus(b) << endl;  // 应该输出：line 3: 1 / 2
    cout << "line 4: " << a.plus(1) << endl;  // 应该输出：line 4: 7 / 5


    // 提交通过后，尝试将下面这3行注释分别放开。预期结果是编译报错。

    // cout << "line 5: " << a.plusAssign(1) << endl;
    // cout << "line 6: " << a.plusAssign(b) << endl;
    // (b.plus(1)).plusAssign(2);  // 说明：b.plus(1) 返回的应是临时 const 变量，不应允许被修改。就像 (1 + 2) += 3 是错误语法一样。
    
    return 0;
}
