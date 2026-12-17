// CS2635 刘培锐 525714910036
/*
    说明：
        完成标有 TODO 的任务。
        其他地方需要阅读看懂，但不要修改。


    题目设计：
        gty
*/

#include <iostream>
using namespace std;


// TODO: 定义一个类，类名为 Food
class Food
{
protected:
    /* data */
    int price;
public:
    int calories;
    Food(/* args */);
    int getEnergy();
    int getPrice();
    void eat();
    ~Food();
};

Food::Food(/* args */){}

Food::~Food(){}

int Food::getEnergy(){
    return this->calories;
}

int Food::getPrice(){
    return this->price;
}

void Food::eat(){
    cout<<"好切！";
}

// TODO: 为 Food 类添加成员函数 int getEnergy()，表示食物热量 (public)。函数返回 0
// TODO: 为 Food 类添加成员变量 int price，表示售价 (protected)
// TODO: 为 Food 类添加成员函数 int getPrice()，返回变量 price 的值 (public)
// TODO: 为 Food 类添加成员函数 void eat()，其中是一行
//          cout << "好切！";
//       (public)
class HashBrown :public Food
{
private:
    /* data */
public:
    HashBrown();
    ~HashBrown();
    int getEnergy();
    void eat();
};

HashBrown::HashBrown()
{
    this->price = 8;
}

HashBrown::~HashBrown()
{
}

int HashBrown::getEnergy(){
    return 612;
}

void HashBrown::eat(){
    std::cout<<"脆薯饼好切！";
}
// TODO: 定义一个类，类名为 HashBrown，public 方式继承 Food
// TODO: HashBrown 的成员函数 int getEnergy() 应该返回 612
// 
// 注意：HashBrown 内不允许再定义 int getPrice() 函数
//
// TODO: HashBrown 的 price 应该初始化为 8
// TODO: 添加成员函数 void eat()，其中是一行 
//          cout << "脆薯饼好切！";
//
// 参考：https://www.mcdonalds.com.cn/product/Hash-Brown 



int main() {

    Food food;
    HashBrown hashBrown;

    food.eat();  // 应该输出：好切！
    cout << endl;
    hashBrown.eat();  // 应该输出：脆薯饼好切！
    cout << endl;

    cout << "脆薯饼热量：" << hashBrown.getEnergy() << endl;  // 应该输出：脆薯饼热量：612

    return 0;
}

