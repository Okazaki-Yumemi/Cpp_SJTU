// 班级 姓名 学号

#include <iostream>
// 不许增加其他头文件。
using namespace std;


/*
编写一个函数。

函数名：sjtu_sort

输入参数：1个int数组、1个数字n表示数组元素个数

返回类型：void

函数功能：将输入的含有n个元素的数组排序成升序。

*/
void swap(int& a, int& b){
    int t = b;
    b = a;
    a = t;
}


// 不许调用任何系统函数。
void sjtu_sort(int* arr,int size){
    //
    for(int i = 0 ; i < size ; i++){
        for(int j = 0 ; j < size -  i - 1 ; j++){
            if(arr[j] > arr[j+1]){
                swap(arr[j],arr[j+1]);
            }
        }
    }
}



// main 函数不要动。但建议认真品读。

int main() {
    int n;
    cin >> n;

    int* arr = new (nothrow) int[n];

    if (arr == nullptr) {
        cout << "Failed to allocate array." << endl;
        return 1;
    }


    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }


    sjtu_sort(arr, n);

    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;


    delete[] arr;


    return 0;
}

