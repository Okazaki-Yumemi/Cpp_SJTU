/*
    模拟 KFC 的点餐系统，假设若干餐品可点，每个餐品有一个价格，同时还有餐品的组合优惠

    【要求】
    1. 显示简单的菜单，每个餐品对应一个字母，输入相应字母则表示点相应餐品
    2. 一次输入若干餐品，按回车结束（单独输入 0 表示退出程序的执行）
    3. 字母不分大小写，餐品组合的字母间无顺序限制
    4. 点餐结束后，根据点餐的内容计算价格，其中组合优惠要计算优惠价
    5. 假设优惠组合不存在重复（例：不存在 “薯条+可乐” / “薯条+甜筒” 同时优惠）
    6. 输出结果中相同餐品要合并，后面加 *n 即可
    7. 不用考虑时间限制（比如工作日午餐，周一~五 10:00-14:00 等限制不考虑）
    8. 要求餐品的种类、单价、优惠项目等（下面的 list[] 和 special[] 里的内容）修改后，程序能自动适应并打印新信息
       
       例如：现在优惠：{"BMV", "劲脆鸡腿堡超值套餐", 24}，程序打印如下：

       【优惠信息】:
       劲脆鸡腿堡超值套餐=劲脆鸡腿堡+蔬菜色拉+百事可乐(小)=24

       
       改成：{"ANV", "香辣鸡腿堡工作日午餐", 22}，则程序其他部分不做修改，打印如下：
       
       【优惠信息】:
       香辣鸡腿堡工作日午餐=香辣鸡腿堡+薯条(小)+百事可乐(小)=22

    9. 给出可执行程序 kfc-7-b2-demo.exe (Windows) 和 kfc-7-b2 (macOS) 供参考。ta 们在 demo 文件夹里
       本题人工判题，最终实现的程序不必完全相同，符合上述 1-8 要求即可

       注：Windows 版 demo 有 gb 和 utf8 两个版本。任选一个运行。其中有一个会乱码，用不乱码的那个。
          如果你自己的程序运行过程也乱码了，联系助教解决
          （仅 Windows 环境可能存在这个问题。如果特别想了解原因，可问问 deepseek gb2312字符集和utf8字符集）。

    10. 菜单和套餐信息已经给出。自行补充结构体定义和程序实现。可以自定义不同的测试数据，不必完全参考给出的内容
    11. 本题中需要清空屏幕操作，可调用定义在 tools.h 里的 clearScreen()

    12. 本题不需要在头歌提交。写完后，某个周三举手给助教检查，由助教手动登记



    【题目来源】
    同济大学《高级语言程序设计》（2020年秋）课程作业 7-b2.

*/


// 525714910036 刘培锐 CS

#include <iostream>
#include <iomanip>
#include <cstring>
#include <cmath>

#include "tools.h"
#include "alloc-monitor.h"  // 用于检查动态内存是否有泄露和不匹配问题

// 本题中，内存申请请使用不带 nothrow 的版本，以便 alloc-monitor 检查
// int* a = new (nothrow) int;  <-- 不推荐。但实际开发中推荐。
// int* a = new int;            <-- 本题推荐。


// 不许添加其他系统头文件。
// 不许使用 string, vector, map 等系统容器。
using namespace std;


// TODO: 定义一个结构体 KFC，用于存储菜品信息。
//       该结构体有 3 个成员，分别是序号（一个char）、菜名、价格（double）。
struct KFC{
    char symbol;
    char name[32];
    double price;
};


const struct KFC list[] = {
    {'A', "香辣鸡腿堡",         18},
    {'B', "劲脆鸡腿堡",         18},
    {'C', "新奥尔良烤鸡腿堡",   18.5},
    {'D', "鸡肉火腿帕尼尼",   14.0},
    {'E', "老北京鸡肉卷",       16.5},
    {'F', "川辣嫩牛卷",     19},
    {'G', "吮指原味鸡(1块)",   11.5},
    {'H', "热辣薯片脆皮鸡",   12.5},
    {'I', "新奥尔良烤翅(2块)", 12},
    {'J', "劲爆鸡米花",         10.5},
    {'K', "香辣鸡翅(2块)",     11.0},
    {'L', "热辣香骨鸡(3块)",     11.0},
    {'M', "鲜蔬色拉",           12.5},
    {'N', "薯条(小)",           8},
    {'O', "薯条(中)",           11},
    {'P', "薯条(大)",           13},
    {'Q', "芙蓉蔬荟汤",         8},
    {'R', "原味花筒冰激凌",     6},
    {'S', "醇香土豆泥",         6.5},
    {'T', "香甜粟米棒",         8.0},
    {'U', "葡式蛋挞",           7.5},
    {'V', "百事可乐(小)",       7.0},
    {'W', "百事可乐(中)",       9.5},
    {'X', "百事可乐(大)",       11.5},
    {'Y', "九珍果汁饮料",       12.0},
    {'Z', "纯纯玉米饮",         11.0},
    {'\0', NULL,                0}  // 思考这条数据的意义。
};


// TODO: 定义一个结构体 SPECIAL，用于存储优惠套餐信息。
//       该结构体有 3 个成员，分别是套餐组合、套餐名称、套餐价格。
struct SPECIAL
{
    const char* combo;
    const char* name;
    double price;
};



const struct SPECIAL special[]={
    {"ANV", "香辣鸡腿堡工作日午餐",    22},
    {"BMV", "劲脆鸡腿堡超值套餐",    24},
    {"ABCGGIIKKOUWWW", "超值全家桶", 100},
    {"KIIRRJUWW", "缤纷小吃桶",  65},
    {"JJ","劲爆鸡米花(2份小)",      9.5},
    {NULL, NULL, 0}  // 思考这条数据的意义。
};

constexpr int MENU_COUNT =
    sizeof(list) / sizeof(list[0]) - 1;

constexpr int SPECIAL_COUNT =
    sizeof(special) / sizeof(special[0]) - 1;

constexpr int ALPHABET_SIZE = 26;


// 提示：要善于将代码拆分成函数，让程序结构更清晰。
//      一般来说，一个函数不要有超过 50 行代码（不做强制要求）。
void print_banner(){
    std::cout<< "======================================================================="<<'\n';
    std::cout<< "                       KFC 六十七餐厅 2025夏季菜单"<<'\n';
    std::cout<< "======================================================================="<<'\n';
}

void print_item(const KFC& item) {
    setwPrint(item.symbol, 3, false);
    setwPrint(item.name, 28, false);
    setwPrint(item.price, 7, true);
}


void print_menu() {
    cout << fixed << setprecision(1);

    for (int i = 0; list[i].symbol != '\0'; i += 2) {
        print_item(list[i]);

        if (list[i + 1].symbol != '\0') {
            cout << "  |  ";
            print_item(list[i + 1]);
        }

        cout << '\n';
    }
}

const KFC* find_type(char symbol){
    int i = 0;
    while(list[i].symbol != symbol && list[i].symbol != '\0'){
        i ++;
    }
    if(list[i].symbol == '\0'){
        return nullptr;//没找到
    }
    return &list[i];
}

void print_sales(){
    std::cout<<"【优惠信息】:"<<'\n';
    int i = 0;
    while(special[i].combo != nullptr){
        std::cout<<special[i].name<<"=";
        int len = strlen(special[i].combo);
        for(int j = 0 ; j < len; j++){
            const KFC* element = find_type(special[i].combo[j]);
            if(element == nullptr){
                //这个地方就不管。
                break;;
            }
            std::cout<<element->name;
            if(j != len -1){
                std::cout<<"+";
            }
        }
        std::cout<<'='<<special[i].price<<'\n';
        i++;
    }
}

void print_overall(){
    print_banner();
    print_menu();
    print_sales();
}

int datas[27] = {0};
int datas_another[27] = {0};

bool legal_input(char x){
    if(x >= 'a' && x <='z'){
        return true;
    }
    if(x >= 'A' && x <= 'Z'){
        return true;
    }
    return false;
}


bool deal_with_order() {
    while (true) {
        cout << "请点单: ";

        int pending[26] = {};
        bool valid = true;
        bool hasInput = false;
        bool singleZero = false;

        char x;
        while (cin.get(x) && x != '\n') {
            if (x == '\r') continue;
            // 单独输入 0 代表退出
            if (!hasInput && x == '0') {
                singleZero = true;
                hasInput = true;
                continue;
            }
            hasInput = true;
            // 0 后面不能再有其他字符
            if (singleZero) {
                valid = false;
                continue;
            }
            // 统一转成大写
            if (x >= 'a' && x <= 'z') {
                x = x - 'a' + 'A';
            }
            // 检查字符是否合法且在菜单中
            if (!legal_input(x) || find_type(x) == nullptr) {
                valid = false;
                continue;
            }
            pending[x - 'A']++;
        }
        if (!cin) return false;  // EOF 或输入流错误
        if (!valid || !hasInput) {
            cout << "非法输入，请重新点单！\n";
            continue;
        }
        if (singleZero) {
            return false;  // 通知 main 退出
        }
        // 整份订单检查通过，正式提交
        for (int i = 0; i < 26; i++) {
            datas[i] += pending[i];
            datas_another[i] += pending[i];
        }
        return true;
    }
}


//统计套餐的方法。我用贪心反正。
int specialsss[SPECIAL_COUNT] = {};
void deal_with_special(){
    //用贪心的方式.
    for(int i = 0 ; i  <SPECIAL_COUNT ; i++){
        //遍历套餐.
        const SPECIAL curr_special = special[i];
        //统计套餐数量
        int sum_num[27] = {0};
        for(int j = 0 ; j < strlen(curr_special.combo); j++){
            sum_num[curr_special.combo[j]-'A'] ++;
        }

        //统计到了数量.
        int min_num = -1;
        for(int j = 0; j < 27; j++){
            if(sum_num[j] == 0) continue;

            int available = datas[j]/sum_num[j];

            if(min_num == -1 || available < min_num){
                min_num = available;
            }
        }
        if(min_num != INFINITY){
            //减掉实际用上的地方
            for(int j = 0 ; j < 27 ; j++){
                if(sum_num[j] != 0){
                    datas[j] -= min_num * sum_num[j];
                }
                
            }
            
            specialsss[i] += min_num;
        }

    }
}
//这个函数最后会得到一个数组，数组下标表示标号，值表示可以组成此套餐的数目.

// 统计最后价格
void price_out_put(){
    //先输出点了啥.
    //这个地方我前面特意保留了一个data_another，不会被改变.
    std::cout << "您的点餐=";

    bool first = true;

    for (int i = 0; i < MENU_COUNT; i++) {
        int idx = list[i].symbol - 'A';

        if (datas_another[idx] != 0) {
            if (!first) {
                std::cout << "+";
            }

            std::cout << list[i].name;

            if (datas_another[idx] != 1) {
                std::cout << '*' << datas_another[idx];
            }

            first = false;
        }
    }

    std::cout << '\n';
}

void reset(){
    for(int i = 0; i <= 26; i ++){
        datas[i] = 0;
        datas_another[i] = 0;
    }
    for(int j = 0 ; j < 5; j++){
        specialsss[j] = 0;
    }
    return;
}


/*
    步骤拆分参考。这只是个提示，你可以按照自己的思路来：

    1. 打印 banner
    =============================================================
                      KFC 2025夏季菜单
    =============================================================

    2.  打印菜单
    3.  打印优惠信息、输入规则说明、“请点单：”
    4.  把 1-3 整合到一起（比如合并成一个函数？）
    5.  写个函数？用来读取输入的点餐信息？
    6.  统计点了哪些东西
    7.  计算有没有优惠。有的话，计算优惠价格
    8.  把不计入优惠的餐品价格也加上
    9.  输出点单信息
    10. 等待回车（写一行 getchar()），然后 clearScreen()，进入下一次点单

*/


int main() {
    // TODO: 参考 demo 运行效果，编写代码。
    while(true){
        reset();

        print_overall();

        if(!deal_with_order()){
            break;
        }

        deal_with_special();

        price_out_put();

        cin.get();
        clearScreen();
    }
    return 0;
}
