// cs2635 刘培锐 525714910036
// 完成 TODO 处代码。你的任务从第 115 行开始。

#include <iostream>
using namespace std;

// ---------------------------------------------------------
// 下面是一个基于链表的内存分配登记器，用于追踪你的 new delete 过程。
// 这部分代码只是用于发现你有没有 new delete 用错的地方。
// 你不需要理解这是怎么实现的。当然如果特别感兴趣，可以阅读一下。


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
    Node* prev;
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
        if(p == list) break; 
    }
    cout << endl;
}



#define while ERROR
#define goto  ERROR
#define for   ERROR

/**
 * 向 list 的末尾插入一个新节点，节点存放值为 value。
 */
void append(Node* list, int value) {
    // TODO: 实现这个函数。
    // 如果动态内存申请返回结果为 nullptr，exit(-1) 即可。
    Node* new_node = new Node;
    new_node -> value = value;
    // 本函数内不允许出现任何循环，不允许递归调用自己。
    //双向循环链表，插入到list前面即可
    Node* last = list->prev;
    last ->next = new_node;
    list ->prev = new_node;
    
    new_node ->next = list;
    new_node ->prev = last;
}

#undef for
#undef goto
#undef while


/**
 * 读取 list 里的第 index 个节点。
 *
 * 其中，list 自己的 index 为 0
 *
 * 若 index 超出 list 范围，则回绕；
 * 若 index 为负数，则从末尾开始倒着找。
 * 
 * 举个栗子：假设链表存储数据为 100 101 102 103，
 * 则当 index 为 1 5 9 13 ... -3 -7 -11 ... (4n+1, n ∈ N) 时，都访问 101 这个数。
 *
 */
int get(Node* list, int index) {
    // TODO: 实现本函数。
    Node* p = list;
    if(index >= 0){
        //正着找
        for(int i = 0 ; i < index; i++){
            p = p->next;
        }
        return p->value;
    }else{
        for(int i = 0; i > index; i--){
            p = p->prev;
        }
        return p ->value;
    }
}


/**
 * 删除 list 里的第 index 个节点。
 * 
 * 其中，list 自己的 index 为 0
 *
 * 若 index 超出 list 范围，则回绕；
 * 若 index 为负数，则从末尾开始倒着找。
 * 
 * 举个栗子：假设链表存储数据为 100 101 102 103，
 * 则当 index 为 1 5 9 13 ... -3 -7 -11 ... (4n+1, n ∈ N) 时，都访问 101 这个数。
 *
 * 记得释放内存
 */
void remove(Node* list, int index) {
    // TODO: 实现删除逻辑。
    Node* p = list;
    if(index >= 0){
        //正着找
        for(int i = 0 ; i < index-1; i++){
            p = p->next;
        }
        //找到前面那个
        Node* after = p->next->next;
        Node* del_node = p->next;
        
        after ->prev = p;
        p ->next = after;
        delete del_node;
       
    }else{
        for(int i = 0; i > index + 1; i--){
            p = p->prev;
        }

        Node* before = p->prev->prev;
        Node* del_node = p->prev;

        before ->next = p;
        p -> prev = before;
        delete del_node ;
    }
}


// debug 函数不要动。实现不要求掌握。
// 功能：打印链表内每个结点的信息。
void debug(Node* list) {
    cout << "------ beg of debug ------" << endl;

    auto print = [] (Node* node) {
        cout << node << endl;
        cout << "value: " << node->value << endl;
        cout << "next : " << node->next  << endl;
        cout << endl;
    };

    print(list);
    Node* p = list->next;
    while (p != list) {
        print(p);
        p = p->next;
    }

    cout << "------ end of debug ------" << endl;
}



int main() {

    // main 函数不许动。
    
    Node list;
    Node* pList = &list;
    pList->prev = pList;
    pList->next = pList;
    pList->value = 10;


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


    cout << "line 3: " << get(pList, 21) << endl;  // 应该输出：10
    cout << "line 4: " << get(pList, -35) << endl;  // 应该输出：10
    

    remove(pList, 1);
    // 执行到这里，链表内容为：
    // 10 1 2 3 4 5
    cout << "line 5: ";
    print(pList);

    remove(pList, 7);
    // 执行到这里，链表内容为：
    // 10 2 3 4 5
    cout << "line 6: ";
    print(pList);

    remove(pList, -4);
    // 执行到这里，链表内容为：
    // 10 3 4 5
    cout << "line 7: ";
    print(pList);


    remove(pList, 3);
    // 执行到这里，链表内容为：
    // 10 3 4
    cout << "line 8: ";
    print(pList);

    
    if (0) { // 本题提交通过后，将这里改成 if (1)，将输出结果交给助教检查。
        debug(pList);
        exit(1);
    }


    remove(pList, -1);
    remove(pList, 1);
    // 执行到这里，链表内容为：
    // 10
    cout << "line 9: ";
    print(pList);

    return 0;
}
