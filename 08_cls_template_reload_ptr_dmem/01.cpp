#include <iostream>
using namespace std;


// 你要在这里实现三个函数。
// 三个函数的名字都是 average，其功能都是计算传入值的平均值
// 函数1：接收2个int参数，返回ta们的平均值（int）
int average(int a,int b){
    return (a+b )/2;
}



// 函数2：接收4个int参数，返回ta们的平均值（int）
int average(int a, int b, int c, int d){
    return (a+b+c+d)/4;
}
// 函数3：接收1个int参数和1个double参数，返回ta们的平均值（double）
double average(int a, double b){
    return ((double) a + b)/2.0;
}


// main 函数不准动
// 但是建议你阅读一下，以体会动态内存申请的用法。
int main() {
    // 用动态内存申请的方法创建一个长度为5的int数组。
    int* nums = new int[5];

    nums[0] = 7;
    nums[1] = 12;
    nums[2] = 2;
    nums[3] = 9;
    nums[4] = 5;

    int avg1 = average(nums[0], nums[1]);  // 调用你写的函数。接收参数为2个int
    int avg1_ans = (nums[0] + nums[1]) / 2;
    cout << (avg1 == avg1_ans ? "OK" : "NO") << endl;

    
    int avg2 = average(nums[0], nums[1], nums[3], nums[4]);  // 调用你写的函数。接收参数为4个int
    int avg2_ans = (nums[0] + nums[1] + nums[3] + nums[4]) / 4;
    cout << (avg2 == avg2_ans ? "OK" : "NO") << endl;


    double avg3 = average(nums[2], 3.3);  // 调用你写的函数。接收参数为1个int和1个double
    double avg3_ans = (nums[2] + 3.3) / 2;
    cout << (avg3 == avg3_ans ? "OK" : "NO") << endl;

    //   vvvv  释放动态构造的数组时，不要忘了加方括号。
    delete[] nums;  // 用完的空间一定要记得释放！！

    return 0;
}

