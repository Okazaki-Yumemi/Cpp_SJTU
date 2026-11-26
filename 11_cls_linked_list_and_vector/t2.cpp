// 班级 姓名 学号

// 完成 TODO 处代码。你的任务从第 115 行开始。

#include <iostream>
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
// -------------------------------------------
// 下面是你的任务。



// 单链表节点。
struct Node {
    Node* next;
    int value;
};


/**
 * 在一行内打印链表存放的数据。打印后会输出一个换行。 
 */
void print(Node* list) {
    Node* p = list;
    while (p) {
        cout << p->value << " ";
        // TODO: 让 p 指向 ta 的下一个节点。
        p = p->next;
    }
    cout << endl;
}


/**
 * 向 list 的末尾插入一个新节点，节点存放值为 value。
 */
void append(Node* list, int value) {
    // TODO: 实现这个函数。
    // 如果动态内存申请返回结果为 nullptr，exit(-1) 即可。
    Node* p = list;
    while(p ->next != nullptr){
        p = p->next;
    }
    Node* insert = new Node;
    insert->next = nullptr;
    insert->value = value;
    p->next =  insert;
}


/**
 * 读取 list 里的第 index 个节点。
 * 
 * 其中，list 自己的 index 为 0
 *
 * 如果 index 超出 list 的范围（比如 list 存放了 10 个数字，但访问的 index 为 20），exit(-1) 即可
 */
int get(Node* list, int index) {
    if (index < 0)
        exit(-1);
    // TODO: 实现本函数。
    Node* p = list;
    for(int i = 0 ; i < index; i++){
        if(p == nullptr){
            exit(-1);
        }
        p = p->next;
    }
    if(p == nullptr) exit(-1);
    return p->value;
}


/**
 * 删除 list 里的第 index 个节点。
 * 
 * 其中，list 自己的 index 为 0
 * 为简便，规定本函数传入的 index 一定不小于 1
 *
 * 如果 index 超出 list 的范围（比如 list 存放了 10 个数字，但访问的 index 为 20），exit(-1) 即可
 *
 * 记得释放内存
 */
void remove(Node* list, int index) {
    if (index < 1)
        exit(-1);
    // TODO: 实现删除逻辑。
    Node* p = list;
    for(int i = 0; i < index - 1; i++){
        if(p == nullptr){
            exit(-1);
        }
        p = p->next;
    }
    if (p -> next == nullptr)
    {
        exit(-1);
    }
    Node* delNode = p->next;
    p ->next = delNode -> next;
    delete delNode;
}


int main() {

    // main 函数不许动。
    
    Node list;
    Node* pList = &list;
    list.next = nullptr;
    list.value = 10;


    // 执行到这里，链表内容为：
    // 10
    cout << "line 1: ";
    print(pList);
    

    // 向链表添加一些数。
    append(pList, 0);
    append(pList, 1);
    append(pList, 2);
    append(pList, 3);
    append(pList, 4);
    append(pList, 5);


    // 执行到这里，链表内容为：
    // 10 0 1 2 3 4 5
    cout << "line 2: ";
    print(pList);


    cout << "line 3: " << get(pList, 0) << endl;  // 应该输出：10
    cout << "line 4: " << get(pList, 3) << endl;  // 应该输出：2
    

    remove(pList, 1);
    // 执行到这里，链表内容为：
    // 10 1 2 3 4 5
    cout << "line 5: ";
    print(pList);

    remove(pList, 1);
    // 执行到这里，链表内容为：
    // 10 2 3 4 5
    cout << "line 6: ";
    print(pList);

    remove(pList, 1);
    // 执行到这里，链表内容为：
    // 10 3 4 5
    cout << "line 7: ";
    print(pList);


    remove(pList, 3);
    // 执行到这里，链表内容为：
    // 10 3 4
    cout << "line 8: ";
    print(pList);


    remove(pList, 1);
    remove(pList, 1);
    // 执行到这里，链表内容为：
    // 10
    cout << "line 9: ";
    print(pList);

    return 0;
}
