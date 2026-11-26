// cs2635 刘培锐 525714910036

// 建议先学习文档：
// https://pan.sjtu.edu.cn/web/share/8b854b6eb99952258120a2095d5bdb3f


#include <iostream>
using namespace std;

// 单链表节点。
struct Node {
    Node* next;
    int value;
};


int main() {
    int n;
    cin >> n;  // 表示有 n 个输入数据。

    if (n < 1)
        exit(-1);

    Node* head = nullptr;
    Node* curr = nullptr;

    head = new Node;
    if (!head)
        exit(-1);

    // 单独读入第 1 个数据。
    curr = head;
    cin >> curr->value;
    curr->next = nullptr;

    // 读入剩下的数据。
    for (int i = 1; i < n; i++) {
        int value;
        cin >> value;

        curr->next = new Node;  // 直接把新节点申请到链上。
        if (!curr->next)
            exit(-1);
        
        curr = curr->next;  // 让 curr 指向最新节点。

        curr->value = value;
        curr->next = nullptr;
    }

    // 输出刚才输入的值。
    curr = head;
    while (curr != nullptr) {
        cout << curr->value << " ";
        // TODO: 让 curr 指向下一个节点。
        curr = curr->next;
    }


    n = 0;  // 把 n 忘掉。自己算一遍 n。

    int nValue = 0;
    // TODO: 统计链表里总共有多少值。
    // 注：不允许定义任何新变量。
    curr = head;
    while (curr != nullptr)
    {
        nValue ++;
        curr = curr->next;
    }
    

    cout << "nValue: " << nValue << endl;

    // TODO: 释放内存。
    curr =  head;
    while (curr != nullptr)
    {
        Node* next = curr->next;
        delete curr;
        curr = next;
    }
    

    return 0;
}
