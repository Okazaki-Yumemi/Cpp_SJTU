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


// TODO: 把你在 分数5 中完成的 Fraction 类完整贴过来（注意，这个类需要保证能通过 分数4 题目）。
class Fraction {
protected:
    int numerator;   // 分子
    int denominator; // 分母

    int gcd(int x, int y){
            return  y == 0? x:gcd(y, x % y);
    }  
    friend class FractionPlayer;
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
// TODO: 将 FractionPlayer 设成友元
class FractionPlayer{
protected:
    int gem = 2;
    friend void printGem(int lineNum, const FractionPlayer& p);
public:
    int getGem(){
        return this->gem;
    }    
    Fraction add(Fraction x1, Fraction x2){
        this ->gem --;
        return x1.plus(x2);
    }

    void swap(Fraction& x1, Fraction& x2){
        int temp_denom = x1.denominator;
        int temp_num = x1.numerator;

        x1.denominator = x2.denominator;
        x1.numerator = x2.numerator;

        x2.denominator = temp_denom;
        x2.numerator = temp_num;
        this->gem --;

    }
};

// TODO: 定义新的类，名字叫 FractionPlayer
// TODO: 加入一个 int 数据成员，命名为 gem，初始为 2（protected）
// TODO: 加入一个函数 getGem，返回类型为 int，功能是返回 gem 的值（因为 gem 是 protected 的，外部无法读取）（public）
// TODO: 加入一个函数 add，返回类型为 Fraction，输入参数为2个 Fraction。功能是把2个分数加在一起并返回（public）
// TODO: 加入一个函数 swap，返回类型 void，输入参数为2个 Fraction（可能要引用）？功能是交换这两个分数（public）
// TODO: 每次调用 add 或 swap，都要让 gem--
// TODO: 将 printGem 那个函数设为友元


void printGem(int lineNum, const FractionPlayer& p) {
    cout << "line " << lineNum << ": " << "count: " << p.gem << endl;
}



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
    FractionPlayer player;
    Fraction a(2, 5);
    Fraction b(1, 10);

    printGem(1, player);  // line 1: count: 2
    cout << "line 2: " << player.add(a, b) << endl;  // line 2: 1 / 2
    
    player.swap(a, b);
    cout << "line 3: " << (player.getGem() > 0 ? "energetic" : "exhausted") << endl; // line 3: exhausted
    cout << "line 4: " << a << endl;  // line 4: 1 / 10
    cout << "line 5: " << b << endl;  // line 5: 2 / 5


    if (true)
        cout << "line 6: u really good at c++ :D" << endl;

    
    return 0;
}

