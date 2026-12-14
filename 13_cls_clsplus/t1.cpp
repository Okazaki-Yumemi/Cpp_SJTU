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
    // TODO: 把 分数1 的构造、析构、undefined、2个plus 函数都贴过来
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
    
    Fraction plus(int x){
        Fraction y = Fraction(this->numerator + x * this->denominator, this->denominator);
        y.simplify();
        return y;
    }

    Fraction plus(Fraction x){
        int common_denominator = x.denominator * this->denominator;
        int new_numerator = x.numerator * this->denominator + this->numerator * x.denominator;

        Fraction y = Fraction(new_numerator,common_denominator);
        y.simplify();
        return y;
    }

    // TODO: 定义成员函数 plusAssign。该函数接收 1 个 int（表示一个整数）。
    // 函数返回值为指向自己的引用
    // 该函数逻辑类似 +=，即会对原分数带来更改
    //
    // 例如：分数 a 为 2/5，
    //     执行 a.plusAssign(2) 后，a 应是 12/5 
    //     执行 Fraction b = a.plusAssign(2) 后，a 和 b 都应是 12/5 
    //
    // 提示：
    /*
        Fraction& plusAssign(...) {
            ...

            return *this;
        }
    */
    Fraction& plusAssign(int x){
        this->numerator += x * this->denominator;
        this->simplify();
        return *this;
    }



    // TODO: 定义成员函数 plusAssign。该函数接收 1 个 Fraction
    // 函数返回值为指向自己的引用
    // 该函数逻辑类似 +=，即会对原分数带来更改
    //
    // 例如：分数 a 为 2/5，b 为 1/2
    //     执行 Fraction c = a.plus(b) 后，a 和 c 都应是 9/10，b 应仍是 1/2 
    //
    // 提示：
    /*
        Fraction& plusAssign(...) {
            ...

            return *this;
        }
    */
    Fraction& plusAssign(Fraction x){
        int new_denom = this->denominator * x.denominator;
        int new_num = this->numerator * x.denominator + this->denominator * x.numerator;
        this->denominator = new_denom;
        this->numerator = new_num;
        this->simplify(); 
        return *this;
    }




    // 该函数（运算符重载）用于让 cout 可以直接输出 Fraction 对象
    // 本学期课程不涉及“运算符重载”相关知识，本函数原理不用理解，知道功能就行
    friend ostream& operator << (ostream& out, Fraction& fraction);
};


// 该函数（运算符重载）用于让 cout 可以直接输出 Fraction 对象
// 本学期课程不涉及“运算符重载”相关知识，本函数原理不用理解，知道功能就行
ostream& operator << (ostream& out, Fraction& fraction) {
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
    Fraction a (2, 5);
    Fraction b (1, 2);
    Fraction c (10);

    Fraction* d = new Fraction (3, 5);  // 故意的。给你看看指针怎么用。
    if (!d)
        exit(1);
    
    Fraction e (14, 10);

    cout << "line 1: " << a << endl;                // 应该输出：line 1: 2 / 5
    cout << "line 2: " << a.plusAssign(2) << endl;  // 应该输出：line 2: 12 / 5
    cout << "line 3: " << a << endl;                // 应该输出：line 3: 12 / 5
    cout << "line 4: " << a.plusAssign(b) << endl;  // 应该输出：line 4: 29 / 10
    cout << "line 5: " << a << endl;                // 应该输出：line 5: 29 / 10
    cout << "line 6: " << b << endl;                // 应该输出：line 6: 1 / 2
    cout << "line 7: " << c.plusAssign(2) << endl;  // 应该输出：line 7: 12
    cout << "line 8: " << c << endl;                // 应该输出：line 8: 12

    d->plusAssign(e);

    cout << "line 9: " << *d << endl;               // 应该输出：line 9: 2

    delete d;
    return 0;
}


/*
    附加说明：

        plusAssign 这个函数的取名参考了 kotlin 运算符命名规则，不一定符合传统 c++ 的习惯
        https://kotlinlang.org/docs/operator-overloading.html

        只是提一句，不用理解

*/

