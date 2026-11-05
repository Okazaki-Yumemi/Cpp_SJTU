// cs2635 刘培锐 525714910036

/*
    程序功能：输入 n 个整数，求其平均值。
    
    输入格式：首先输入 n，之后输入 n 个整数。
    输出格式：
        第1行输出一个数字，表示平均值。
        第2行原封不动输出原来的 n 个数字。

    实验要求：在所有 “TODO” 标注位置完成代码。
*/


// 只允许更改 TODO 处的代码，不允许在其他任何地方做更改。


#include <iostream>
using namespace std;

int main() {
    int n;

    cin >> n;  // 获知需要输入多少个整数。

    if (n == 0) {  // 如果不输入任何数字，直接结束。
        cout << 0;
        return 0;
    }

    
    int* numbers = new int[n]/* TODO: 申请一段内存，用于不多不少存放 n 个整数。不许有任何浪费。 */;

    if (numbers == nullptr) {  // 如果内存申请失败，就直接退出程序。
        cout << "Failed to allocate memory";
        return 1;  // main 函数返回非0值，一般表示程序出错了。
    }

    // 读入数据
    for (int i = 0; i < n; i++)
        cin >> numbers[i];


    int sum = 0;  // 求和。
    for (int i = 0; i < n; i++) {
        sum += numbers[i];
    }


    int* avg = new (std::nothrow) int/* TODO: 申请单个int型变量。虽然这里可以直接int avg，但我们就想用动态申请来的。 */;

    // TODO: 检查 avg 是否申请失败。
    //       如果申请失败，则：随便cout一条报错信息，然后释放你申请的 numbers 数组，然后 return 任意一个非 0 数字。
    //       写完后举手叫助教看一眼。
    if(avg == nullptr){
        std::cout<<"allocation faile"<<endl;
        delete[] numbers;
        return 1;
    }

    *avg = sum / n;  // 求平均值。

    // 第一行：输出平均值。
    cout << *avg << endl;

    // 第二行：输出原始数组。
    for (int i = 0; i < n; i++) {
        cout << numbers[i] << " ";
    }
    cout << endl;


    // TODO: 释放你申请的 numbers 数组。
    delete[] numbers;
    // TODO: 释放你申请 avg 变量。
    delete avg;
    // 注意：上面两句释放有没有写错，头歌检测不到。
    //      你的代码提交通过后，请举手叫助教来看一眼（或代码截图发给助教），然后再做下一题。

    return 0;
}

