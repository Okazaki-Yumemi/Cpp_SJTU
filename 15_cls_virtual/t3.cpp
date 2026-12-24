    // 阅读代码，填写 TODO 位置的内容。


    /*
        补充讲解：

        假如有基类 饮料，派生类 可乐 
        正确情况下，创建新的 可乐 时，应该先准备饮料共有的特性（即，调用 饮料 的构造函数），然后调用 可乐 自己的构造函数；
        销毁一个 可乐 时，应执行与创建时相反的操作，即先调用 可乐 的析构函数，再调用 饮料 的析构函数。
    */

    #include <iostream>
    using namespace std;


    class Food1 {
    public:
        Food1() {
            cout << "Construct Food1" << endl;
        }
        ~Food1() {
            cout << "Destruct Food1" << endl;
        }

    };


    class HashBrown1 : public Food1 {
    public:
        HashBrown1() {
            cout << "Construct HashBrown1" << endl;
        }
        ~HashBrown1() {
            cout << "Destruct HashBrown1" << endl;
        }
    };




    class Food2 {
    public:
        Food2() {
            cout << "Construct Food2" << endl;
        }
        virtual ~Food2() {
            cout << "Destruct Food2" << endl;
        }

    };


    class HashBrown2 : public Food2 {
    public:
        HashBrown2() {
            cout << "Construct HashBrown2" << endl;
        }
        virtual ~HashBrown2() {
            cout << "Destruct HashBrown2" << endl;
        }
    };


    int main() {


        /* ======================================

        情况：使用派生类指针指向派生类对象（非 virtual 类）

        ====================================== */ 

        cout << "--- 使用派生类指针指向派生类对象（非 virtual 类） ---" << endl << endl;

        HashBrown1* h1 = new HashBrown1;  // 假设一定申请成功。
        cout << endl;  // 加个换行
        delete h1;

        cout << endl;  // 加个换行
        cout << "可以"<< " 正确构造对象" << endl;
        cout << "可以" << " 正确析构对象" << endl;


        /* ======================================

        情况：使用基类指针指向派生类对象（非 virtual 类）

        ====================================== */ 

        cout << endl;
        cout << "--- 使用基类指针指向派生类对象（非 virtual 类） ---" << endl << endl;

        Food1* f1 = new HashBrown1;
        cout << endl;  // 加个换行
        delete f1;


        cout << endl;  // 加个换行
        cout << "可以"<< " 正确构造对象" << endl;
        cout << "不可以"<< " 正确析构对象" << endl;


        
        /* ======================================

        情况：使用派生类指针指向派生类对象（virtual 类）

        ====================================== */ 

        cout << endl;
        cout << "--- 使用派生类指针指向派生类对象（virtual 类） ---" << endl << endl;

        HashBrown2* h2 = new HashBrown2;  // 假设一定申请成功。
        cout << endl;  // 加个换行
        delete h2;

        cout << endl;  // 加个换行
        cout << "可以"<< " 正确构造对象" << endl;
        cout << "可以" << " 正确析构对象" << endl;


        /* ======================================

        情况：使用基类指针指向派生类对象（virtual 类）

        ====================================== */ 

        cout << endl;
        cout << "--- 使用基类指针指向派生类对象（virtual 类） ---" << endl << endl;


        Food2* f2 = new HashBrown2;
        cout << endl;  // 加个换行
        delete f2;


        cout << endl;  // 加个换行
        cout <<"可以" << " 正确构造对象" << endl;
        cout << "可以" << " 正确析构对象" << endl;



        return 0;
    }
