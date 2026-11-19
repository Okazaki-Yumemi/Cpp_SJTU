
#include <cstring>  // 你可以直接用 strlen memcpy 等作业里实现过的系统函数。
#include <iostream>


using namespace std;


// 本作业中所有的内存申请请使用不带 nothrow 的版本，这样可以被题目里的内存分配检测工具捕获到。
// int* a = new int;             <-- 这样写，下方检测器可以查出你的内存释放是否出错。
// int* b = new (nothrow) int;   <-- 作业训练不要这样写。实际开发中建议这样写。


// ---------------------------------------------------------
// 下面是一个基于链表的内存分配登记器，用于追踪你的 new delete 过程。
// 这部分代码只是用于发现你有没有 new delete 用错的地方。
// 你不需要理解这是怎么实现的。当然如果特别感兴趣，可以阅读一下。
// 本作业的要求请往后看。

struct AllocMonitor {
    struct Node {
        void* addr;
        int type;
        Node* next;
    } *node = nullptr;

    
    void add(void* addr, int type) {
        Node* n = (Node*) calloc(1, sizeof(Node));
        n->addr = addr;
        n->type = type;
        if (!node)
            node = n;
        else {
            n->next = node;
            node = n;
        }
    }

    
    void ensure(void* addr, int type) {
        Node* p = node;
        while (p) {
            if (p->addr == addr && p->type == type)
                return;
            else if (p->addr == addr) {
                cout << "分配释放方式不匹配！请联系助教检查。" << endl;
                exit(-1);
            }

            p = p->next;
        }
        cout << "找不到这块内存！" << endl;
        exit(-1);
    }


    void remove(void* addr, int type) {
        ensure(addr, type);
        if (node->addr == addr && node->type == type) {
            Node* p = node;
            node = p->next;
            free(p);
            return;
        }

        Node* prev = node;
        Node* curr = node->next;
        while (true) {
            if (curr->addr == addr && curr->type == type) {
                prev->next = curr->next;
                free(curr);
                return;
            }
            prev = prev->next;
            curr = curr->next;
        }
    }


    ~AllocMonitor() {
        if (node) {
            cout << "内存没释放干净！请联系助教检查。" << endl;
            exit(-1);
        }
    }
} static allocMonitor;


void* operator new (size_t size) {
    void* addr = malloc(size);
    if (!addr)
        return addr;
    allocMonitor.add(addr, 0);
    return addr;
}


void* operator new[] (size_t size) {
    void* addr = malloc(size);
    if (!addr)
        return addr;
    allocMonitor.add(addr, 1);
    return addr;
}


void operator delete (void* addr) {
    allocMonitor.remove(addr, 0);
    free (addr);
}


void operator delete[] (void* addr) {
    allocMonitor.remove(addr, 1);
    free (addr);
}


// 内存管理监控代码到此结束。
// ---------------------------------
// 下面是你的任务。


struct Student {
    char name[32];  // 学生姓名。

    // 格式和交大学号一样。如 524010910077. 每个结构里的 id 字段要手动申请，记得添加 \0
    // 思考：学号为什么要用 char 数组存，可不可以用 long long 存？
    char* id;

    int math;   // 高数成绩。
    int linAlg; // 线代成绩。
    int phy;    // 物理成绩。
    
    int steps;  // 今日运动步数。

    int views;  // 查看次数。
};


// 思考下面两个函数的区别。

void printStudent1(Student stu) {
    stu.views++;

    cout << stu.id << " " << stu.name << endl;
    cout << "> Math     : " << stu.math << endl;
    cout << "> Line Alg : " << stu.linAlg << endl;
    cout << "> Physics  : " << stu.phy << endl;
    cout << "> Steps    : " << stu.steps << endl;
    cout << "> Views    : " << stu.views << endl;
}


void printStudent2(Student& stu) {
    stu.views++;

    cout << stu.id << " " << stu.name << endl;
    cout << "> Math     : " << stu.math << endl;
    cout << "> Line Alg : " << stu.linAlg << endl;
    cout << "> Physics  : " << stu.phy << endl;
    cout << "> Steps    : " << stu.steps << endl;
    cout << "> Views    : " << stu.views << endl;
    cout << "---------------------" << endl;
}


int main() {
    /*
        输入数据格式：
            先输入一个整数 n，表示学生总数。
            
            之后输入 n 行，每行是一位学生的数据。
            （学生数据皆为虚构，请勿对号入座）

            每行格式例：
                
                524010910077 周林灿 100 99 100 10237

            依次是：学号 姓名 数学 线代 物理 步数。
            学生信息的 views 初始化为 0.

        根据提示完成程序即可。
        提示：完成所有标记了 TODO 的任务。
    */

    int n;
    cin >> n;
    if (n < 2) {  // 至少输入 2 个学生。
        cout << "ERROR: Bad n." << endl;
        exit(-1);
    }


    Student* students = new Student[n];  // TODO: 修改这行。动态申请 n 个学生结构。

    // TODO: 检查 students 是否申请失败。如果失败，exit(-1) 即可.
    if(students == nullptr){
        exit(-1);
    }

    for (int i = 0; i < n; i++) {
        // TODO: 为第 i 个学生申请学号数组。
        Student& student = students[i];
        student.id = new char [13];
        // TODO: 检查学号数组是否申请成功。如果失败，exit(-1) 即可。
        //       说明：其实失败后应该做的是：把之前所有申请成功的学号数组都 delete[] 掉，
        //            然后 delete[] students. 
        //            但我们为简化问题，出现申请失败直接 exit(-1) 摆烂就够了。
        if(student.id == nullptr){
            exit(-1);
        }
        // TODO: 用 cin 读入第 i 个学生的各项信息。
        //       信息顺序依次是：学号 姓名 高数 线代 物理 步数
        cin >> student.id;
        student.id[12] = '\0';

        cin >> student.name;
        cin >> student.math;
        cin >> student.linAlg;
        cin >> student.phy;
        cin >> student.steps;

        // TODO: 将第 i 个学生的 views 设为 0.
        student.views = 0;
    }




    // 看看所有学生的信息。
    for (int i = 0; i < n; i++) {
        // printStudent1(students[i]);
        // printStudent2(students[i]);
        printStudent2(students[i]);

        // TODO: 上面两种看学生信息的方法，选一个。
        //       要求：每看一次，学生的 views 要 +1
    }

    // 再看一次第 1 位同学。
    // printStudent1(students[0]);
    // printStudent2(students[0]);
    // TODO: 上面两种方法，选一个。
    printStudent2(students[0]);


    // 看看第 1 位同学有多少次查看。
    cout << students[0].name << " has " << students[0].views << " view(s)." << endl;


    int avgMath = 0;  // 所有学生数学成绩均值。

    // TODO: 计算所有学生的数学成绩均值。不要定义新函数。
    long long sum = 0;
    for(int i = 0 ; i < n ; i++){
        sum += students[i].math;
    }
    avgMath = sum / n;

    cout << "Average math : " << avgMath << endl;


    // 找到所有运动步数不小于 10000 的同学，并输出 ta 们的姓名。每行一个姓名。
    cout << "Steps >= 10000: " << endl;
    bool judge = false;
    // TODO: 完成找步数并输出的要求。
    for(int i = 0 ; i < n ; i ++){
        if(students[i].steps >= 10000){
            judge = true;
            std::cout<<students[i].name<<std::endl;
        }
    }
    // TODO: 如果没有任何人满足条件，就 cout << "<NULL>" << endl;
    if(!judge){
        cout<<"<NULL>"<<endl;
    }



    // TODO: 循环释放 students 内每个成员的学号数组（因为那个数组是你动态申请来的）。
    for(int i = 0 ; i < n ; i++){
        delete[] students[i].id;
    }
    // TODO: 释放 students 数组。
    delete[] students;

    return 0;
}


// 测试数据数值随机构造，无特殊意义，勿对号入座。
/*
输入数据1：

2
523030910139 胡钦哲 94 100 98 0
524370910192 赖古力 95 99 98 10


输入数据2：

2
525031910514 赵鹏鑫 94 100 98 10020
525031910486 赵炳辉 95 99 98 10021


输入数据3：

16
525031910485 李东阳 93 87 100 20047
525031910489 覃彦博 100 95 92 36294
525031910497 陈方泽 87 100 100 28371
525031910448 顾子谦 85 99 100 28940
525031910505 夏子墨 96 100 97 35311
525031910513 梁俊柏 97 100 100 7924
525031910451 李秉烨 89 90 100 20127
525031910467 蒋名慧 91 96 100 1278
525031910487 劳国靖 86 92 100 26535
525031910492 姜语馨 82 98 87 17493
525031910459 张海宇 89 87 100 19582
525031910519 王熙和 93 85 90 10483
525031910443 金中赫 94 100 98 0
525031910488 许函菘 99 88 99 30212
525031910471 杨铠华 97 89 91 8663
525031910453 潘文智 100 92 100 9742






*/
