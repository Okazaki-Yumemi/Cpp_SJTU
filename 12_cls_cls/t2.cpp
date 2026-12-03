    // cs2635 刘培锐 525714910036

    /*
        说明：
            完成标有 TODO 的任务。
            其他地方需要阅读看懂，但不要修改。

            本题要求分数对象内部始终保持自己是最简的（对于分母为 0 的分数，不用管化简问题）。
            不用考虑负数问题。

        本题涉及知识点：
            类和对象
            构造函数和析构函数
            类成员函数

        题目设计：
            gty
    */

    #include <iostream>
    using namespace std;

    class Fraction {
    protected:
        int numerator;   // 分子
        int denominator; // 分母



        // TODO: 定义类成员函数 simplify，功能是约分
        //
        // 函数返回类型为 void
        // 该函数不需要传入参数
        //
        // 思考：为什么这个函数要放在 protected 里？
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
        // TODO: 定义构造函数
        //
        // 把 分数1 的构造函数贴过来就行。
        // 但是，要删掉那行 cout
        Fraction(int x = 0, int y = 1){
            numerator = x;
            denominator = y;

            this->simplify();
        }

        // TODO: 定义析构函数。
        //
        // 析构函数里面应该是空的（不需要做任何事情，也不要 cout
        ~Fraction(){}

        // TODO: 定义类成员函数 undefined，功能是判断分数是否合法
        // 
        // 当且仅当分母为 0 时，这个分数不合法
        // 函数返回类型为 bool。如果分数不合法，返回 true；否则返回 false
        // 该函数不需要传入参数
        bool undefined() const{
            return this->denominator ==0? true:false;
        }

        bool undefined(){
            return this->denominator ==0? true:false;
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
        Fraction a (12, 7);
        cout << "a is 12 / 7, yours " << a << endl;

        Fraction b (9, 0);
        cout << "b is undefined, yours " << b << endl;

        Fraction c (4, 2);
        cout << "c is 2, yours " << c << endl;

        Fraction* d = new Fraction (5, 2);  // 只是想告诉你可以动态申请一个类对象。
        if (!d)
            exit(-1);
        cout << "d is 5 / 2, yours " << *d << endl;
        delete d;

        Fraction e (10206, 3212);
        cout << "e is 5103 / 1606, yours " << e << endl;

        return 0;
    }


    /*

    如果你的程序正确，应该输出：

    a is 12 / 7, yours 12 / 7
    b is undefined, yours <undefined>
    c is 2, yours 2
    d is 5 / 2, yours 5 / 2
    e is 5103 / 1606, yours 5103 / 1606

    */

