// 班级 姓名 学号
// cs2635 lpr 525714910036
/*
    说明：
        完成标有 TODO 的任务。
        其他地方需要阅读看懂，但不要修改。


    题目设计：
        gty
*/

#include <iostream>
using namespace std;


// TODO: 将 脆薯饼1 里定义的 Food 和 HashBrown 贴过来
// 注意：main 函数里有一些 TODO，去看看咯？
class Food
{
protected:
    /* data */
    int price;
public:
    int calories;
    Food(/* args */);
    virtual int getEnergy();
    int getPrice();
    virtual void eat();
    ~Food();
};

Food::Food(/* args */){}

Food::~Food(){}

int Food::getEnergy(){
    return 0;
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



int main() {
    HashBrown hashBrown;

    // 将脆薯饼视为食物。很河狸！
    Food* food = &hashBrown;


    cout << "脆薯饼能量：" << food->getEnergy() << endl;  // 应该输出：脆薯饼能量：612

    // TODO: 如果输出的是 0，或许需要改些什么？
    // 提示：编辑 Food 即可，不要改其他地方
    // 不允许修改 main 函数
    // 如果输出的是 612，那很完美！

    // TODO: 同时，记得把 eat 也作相应调整
    // TODO: 试试看，food->getPrice() 返回结果是否是脆薯饼价格？如果不是，做一些修改（允许向 HashBrown 类添加成员函数）
    food->getPrice();
    return 0;
}

