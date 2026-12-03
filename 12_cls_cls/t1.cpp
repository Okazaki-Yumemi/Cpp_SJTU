// cs2635 刘培锐 525714910036

/*
    说明：
        完成标有 TODO 的任务。
        其他地方需要阅读看懂，但不要修改。

        暂不考虑约分问题。

    本题涉及知识点：
        类和对象
        构造函数和析构函数

    题目设计：
        gty
*/

#include <iostream>
using namespace std;

class Fraction {

/*
    补充说明：如果不知道该用 private 还是 protected，那就用 protected
*/
protected:
    int numerator;   // 分子
    int denominator; // 分母


public:
    // TODO: 定义构造函数
    //
    // 构造函数有 2 个参数，依次是分子和分母
    // 分子带有默认值 0，分母带有默认值 1
    //
    // 构造函数里要输出一句
    //     cout << "construct: " << numerator << " / " << denominator << endl;
    Fraction(int x = 0, int y = 1){
        numerator = x;
        denominator = y;
        std::cout<<"construct: "<<this->numerator <<" / "<< this->denominator << std::endl;
    }



    // TODO: 定义析构函数。
    //
    // 内部一句 
    //     cout << "destruct: " << numerator << " / " << denominator << endl; 
    // 即可。
    ~Fraction(){
        cout<<"destruct: "<< numerator <<" / "<<this->denominator << std::endl;
    }

};


int main() {
    Fraction a;  // 构造一个默认分数 0/1

    cout << "--- devide line 1 ---" << endl;

    if (true) {
        Fraction b (1926); // 构造分数 1926/1
        cout << "--- devide line 2 ---" << endl;
    }


    cout << "--- devide line 3 ---" << endl;

    if (true) {
        Fraction c (1897, 408);  // 构造分数 1897/408
    }

    cout << "--- devide line 4 ---" << endl;

    return 0;
}


/*

如果你的程序正确，应该输出：

construct: 0 / 1
--- devide line 1 ---
construct: 1926 / 1
--- devide line 2 ---
destruct: 1926 / 1
--- devide line 3 ---
construct: 1897 / 408
destruct: 1897 / 408
--- devide line 4 ---
destruct: 0 / 1

*/

