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


// TODO: 将 脆薯饼2 里定义的 Food 和 HashBrown 贴过来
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


// TODO: 定义2个类，名字、getEnergy 返回值、price、eat 输出 分别是：
// 2个类都继承 Food
/*
    名字        getEnergy返回值   price    eat 输出
    MiniFry      120             9       小薯条好切！
    FuzeTea      150             7       柠檬茶好切！
*/
/*
    参考资料：
    https://www.mcdonalds.com/ca/en-ca/product/mini-fry.html
    https://www.mcdonalds.com/ca/en-ca/product/fuze-iced-tea-medium.html
*/
class MiniFry : public Food
{
private:
    /* data */
public:
    MiniFry(/* args */);
    ~MiniFry();
    int getEnergy(){
        return 120;
    }
    void eat(){
        std::cout<<"小薯条好切！";
    }
};

MiniFry::MiniFry(/* args */)
{
    this->price = 9;
}

MiniFry::~MiniFry()
{
}

class FuzeTea:public Food{

public:
    FuzeTea(){this->price = 7;}
    ~FuzeTea(){};
    int getEnergy(){return 150;}
    void eat(){std::cout<<"柠檬茶好切！";}

};

int main() {
    HashBrown hashBrown;
    MiniFry miniFry;
    FuzeTea tea;

    Food* plate[] = {
        &hashBrown, &miniFry, &tea, nullptr
    };

    
    for (int i = 0; plate[i] != nullptr; i++) {
        Food* food = plate[i];
        cout << "eat: ";
        food->eat();
        cout << "   energy: " << food->getEnergy();
        cout << "   price: " << food->getPrice() << endl;
    }

/*

期望输出：

eat: 脆薯饼好切！   energy: 612   price: 8
eat: 小薯条好切！   energy: 120   price: 9
eat: 柠檬茶好切！   energy: 150   price: 7

*/
    

    return 0;
}




