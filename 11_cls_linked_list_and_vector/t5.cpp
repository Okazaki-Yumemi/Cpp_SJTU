// 班级 姓名 学号

#include <iostream>
#include <cstring>
// 不要添加其他头文件。

using namespace std;


// ---------------------------------------------------------
// 下面是一个基于链表的内存分配登记器，用于追踪你的 new delete 过程。
// 这部分代码只是用于发现你有没有 new delete 用错的地方。
// 你不需要理解这是怎么实现的。当然如果特别感兴趣，可以阅读一下。
// 本作业的要求请看 main 函数。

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
        if (node && node->next) {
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
// 下面 main 函数里是你的任务。


struct ArrayList {
    int* data;
    int size;
    int capacity;
};


int main() {
    
    // 题目要求：
    // 输入不知道多少个整数。你要把这些整数存放到一段动态申请到的内存里。
    // 如果读到 -1，就说明输入数据截止了。

    // 变长数组原理见之前的题目《动态内存管理：变长数组》，也可以直接参考答案：
    // https://paste.ubuntu.com/p/NXWn42TvFw/


    ArrayList arr;
    int x, i;
    int newCapacity;
    int* newData;
    // 不允许声明其他变量。


    // TODO: 你可以修改这些初始化代码，但不许新声明任何变量。
    arr.data = new int[4];
    arr.size = 0;
    arr.capacity = 4;  


    while (true) {
        int x;
        cin >> x;
        if (x == -1)
            break;

        // TODO: 如果 arr 放不下了，就扩容。覅（不要）声明其他变量。
        if(arr.size == arr.capacity){
            //扩容
            int new_capacity = 3 * arr.capacity / 2;
            int* new_data = new int[new_capacity];
            for(int i = 0 ;i < arr.size ;i++){
                new_data[i] = arr.data[i];
            }
            delete[] arr.data;
            arr.data = new_data;
            arr.capacity = new_capacity;
        }
        arr.data[arr.size] = x;
        arr.size ++;

        // TODO: 将 x 存入 arr。
    }


    for (i = 0; i < arr.size; i++) {
        cout << arr.data[i] << " ";
    }
    cout << endl;
    cout << arr.size << " " << arr.capacity << endl;

    // 本题不要求释放 arr.data 指向的内存（本题的alloc monitor已做相应更改）。
    // 具体原因在“类和对象”章节会讲解。

    // 但是，扩容时的老内存还是要释放的。

    return 0;
}

