// cs2635 刘培锐 525714910036

#include <iostream>
#include <cstring>  // 为了使用 memcpy
// 不要添加其他头文件。

// 严禁使用全局变量（含静态全局）
// 严禁使用静态局部变量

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
// ---------------------------------
// 下面 main 函数里是你的任务。

int main() {
    
    // 题目要求：
    // 输入不知道多少个整数。你要把这些整数存放到一段动态申请到的内存里。
    // 如果读到 -1，就说明输入数据截止了。

    /*
        读入样例：

        while (true) {
            int x;
            cin >> x;
            if (x == -1) {
                // 说明读入结束了。
                break;
            }

            // 在这里，你要把 x 存下来。
        }

    */


    // 由于你不知道总共有多少个整数，我们用这种方式管理动态申请到的数组。
    /*
        起先，申请一个长度为 4 的 int 数组。之后，不断存入整数。
        
        存满 4 个整数后，当你要输入第 5 个整数，考虑到原来数组不够大了，
        你要申请一个大小为 (4) * 3 / 2 = 6 的数组，把原数组的前 4 个元素
        复制到新数组，然后 delete 掉老数组。

        存满 6 个整数后，当你要输入第 7 个整数，考虑到原来数组不够大了，
        你要申请一个大小为 (6) * 3 / 2 = 9 的数组，把原数组的前 6 个元素
        复制到新数组，然后 delete 掉老数组。

        存满 9 个整数后，当你要输入第 10 个整数，考虑到原来数组不够大了，
        你要申请一个大小为 (9) * 3 / 2 = 13 的数组，把原数组的前 9 个元素
        复制到新数组，然后 delete 掉老数组。

        ...


        简而言之，每次数组满了，就把原数组长度扩充到原来的 1.5 倍（但不能直接乘 1.5，因为那样会变成浮点数运算。应该用乘3除以2）。
    */

    // 输出要求
    /*
        遇到 -1 后（表示数据输入完毕了），不多不少地把之前输入的元素全都打印出来。
        然后，输出一个换行。
        第二行打印两个整数，分别是数组里的元素和数组的容量。
    */


    /*
        样例输入：
        1 2 3 4 5 6 7 8 9 10 11 -1
        
        样例输出：
        1 2 3 4 5 6 7 8 9 10 11
        11 13    （注：表示数组中实际存放了 11 个数据。数组容量为 13）

        程序过程说明：
        最初的数组（x 表示没有存放数据）（元素个数 0，数组容量 4）：
        x x x x

        输入 1 后：
        数组（元素个数 1，数组容量 4）：
        1 x x x

        输入 2 后：
        数组（元素个数 2，数组容量 4）：
        1 2 x x

        输入 3 后：
        数组（元素个数 3，数组容量 4）：
        1 2 3 x

        输入 4 后：
        数组（元素个数 4，数组容量 4）：
        1 2 3 4

        输入 5 后：
        数组（元素个数 5，数组容量 6）：
        1 2 3 4 5 x   <-- 这里我们对数组进行了一次扩容

        输入 6 后：
        数组（元素个数 6，数组容量 6）：
        1 2 3 4 5 6

        输入 7 后：
        数组（元素个数 7，数组容量 9）：
        1 2 3 4 5 6 7 x x  <-- 这里我们对数组进行了一次扩容

        ...

        输入 11 后：
        数组（元素个数 11，数组容量 13）：
        1 2 3 4 5 6 7 8 9 10 11 x x
        
    */

    // 提示：可以使用 memcpy 把旧数组内容拷贝到新数组。
    /*
        例：

        int* oldArray = ...;
        int* newArray = ...;

        memcpy(newArray, oldArray, sizeof(int) * n);  // 其中，n 是 oldArray 存放数据个数。
        delete[] oldArray;
    */


    // 内存管理部分要求
    // --------------
    // 必须要求：所有内存分配和释放都用 new/delete 完成。
    //         不许使用 malloc/free 等其他内存分配方式。
    //         申请到的内存，一旦不用了，要释放。
    //         程序运行结束前，所有申请到的内存都要释放。
    //
    // 建议完成：每次内存申请完成后，检查是否申请成功。
    //         如果申请失败，写一行 exit(-1) 即可。
    

    // 不许使用 vector 等 STL 容器。


    // 轮到你了！

    int* array = new int[4];

    size_t size = 0;
    size_t cap = 4;

    int x;
    while (true)
    {
        /* code */
        cin >> x;
        if(x == -1){
            break;
        }

        if(size == cap){
            //进行扩容
            size_t new_cap = cap *3/2;
            int* new_array = new int[new_cap];

            for(int i = 0 ; i < size ; i++){
                new_array[i] = array[i];
            }
            delete[] array;
            cap = new_cap;
            new_array[size] = x;
            size ++;
            array = new_array;
        }else{
            array[size] = x;
            size ++;
        }
    }
    
    for(int i = 0 ; i < size ; i++){
        std::cout<<array[i] <<" ";
    }
    std::cout<<'\n';

    std::cout<<size<<" "<<cap<<'\n';

    delete[] array;
    return 0;
}

