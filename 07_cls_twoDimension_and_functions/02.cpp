/* 2514 525714910036 刘培锐 */

// !!!!!! !!!!!!! !!!!!!
/* !!!!!! 特别注意 !!!!!! 请保证你的 VSCode 将文件保存为国标格式（GB2312 或 GB18030）。没看懂立即问助教。 */
/* 使用 Mac 的同学可不做上述操作。遇到问题请咨询介应奇。 */
// !!!!!! !!!!!!! !!!!!!

/* 函数实现部分，{ }内的东西可以任意调整，目前的return 0只是一个示例，可改变 */

/* 不允许定义任何形式的外部全局、静态全局、宏定义、只读变量 */


#define I_WANT_MORE 1  // 设成 0，这样你只用完成前6个函数。设成 1，可以挑战完整版题目。多做不加分。设成 0 足够。


/***************************************************************************
  函数名称：
  功    能：求字符串 str 的长度
  输入参数：
  返 回 值：字符串长度
  说    明：
***************************************************************************/
int sjtu_strlen(const char str[])
{
    /* 注意：函数内不允许定义任何形式的数组（包括静态数组） */
    int i = 0;
    while(str[i] != '\0'){
        i++;
    }

    // 最后 i 在的地方就是长度

    return i; //return值可根据需要修改
}

/***************************************************************************
  函数名称：
  功    能：将字符串s2追加到s1后面，含 \0
  输入参数：
  返 回 值：0
  说    明：
***************************************************************************/
int sjtu_strcat(char s1[], const char s2[])
{
    /* 注意：函数内不允许定义任何形式的数组（包括静态数组） */

    int i = 0;
    while(s1[i] != '\0'){
        i++;
    }
    int j = 0;
    while(s2[j] != '\0'){
        s1[i+j] = s2[j];
        j++;
    }
    s1[i+j] = '\0';

    return 0; //return值可根据需要修改
}

/***************************************************************************
  函数名称：
  功    能：将字符串s2的前len个字符追加到s1后面，并添加 \0
            若len比s2长度大，则追加整个s2即可（含\0）
  输入参数：
  返 回 值：0
  说    明：
***************************************************************************/
int sjtu_strncat(char s1[], const char s2[], const int len)
{
    /* 注意：函数内不允许定义任何形式的数组（包括静态数组） */
    int pos = 0;
    while(s1[pos] != '\0'){
        pos ++;
    }
    
    int i = 0;
    while(i < len && s2[i] != '\0' ){
        s1[pos + i] = s2[i];
        i ++;
    }
    s1[pos + i] = '\0';
    return 0; //return值可根据需要修改
}

/***************************************************************************
  函数名称：
  功    能：将字符串s2复制到s1中，覆盖s1中原内容。复制时包含\0
  输入参数：
  返 回 值：0
  说    明：
***************************************************************************/
int sjtu_strcpy(char s1[], const char s2[])
{
    /* 注意：函数内不允许定义任何形式的数组（包括静态数组） */
    int i = 0;
    while(s2[i] != '\0'){
        s1[i] = s2[i];
        i++;
    }
    s1[i] = '\0';

    return 0; //return值可根据需要修改
}

/***************************************************************************
  函数名称：
  功    能：将字符串s2的前len个字符复制到s1中，复制时不含\0
            若len比s2长度大，复制s2长度个字符即可（不含\0）
  输入参数：
  返 回 值：0
  说    明：
***************************************************************************/
int sjtu_strncpy(char s1[], const char s2[], const int len)
{
    /* 注意：函数内不允许定义任何形式的数组（包括静态数组） */
    int i = 0;
    while(i < len && s2[i] != '\0'){
        s1[i] = s2[i];
        i++;
    }
    return 0; //return值可根据需要修改
}

/***************************************************************************
  函数名称：
  功    能：比较字符串s1和s2的大小，英文字母要区分大小写
  输入参数：
  返 回 值：相等为0，不等则为第1个不相等字符的ASCII差值。
  说    明：
***************************************************************************/
int sjtu_strcmp(const char s1[], const char s2[])
{
    /* 注意：函数内不允许定义任何形式的数组（包括静态数组） */
    int i = 0;
    while(s1[i] !=  '\0'  && s2[i] != '\0'){
        if(s1[i] != s2[i]){
            return (int)(s1[i] - s2[i]);
        }
        i++;
    }

    if(s1[i] != s2[i]){
        return (int)(s1[i] - s2[i]);
    }

    
 
    return 0; //return值可根据需要修改
}


// ------ ------ 必做任务到此为止。 ------ ------


#if I_WANT_MORE


/***************************************************************************
  函数名称：
  功    能：比较字符串s1和s2的大小。英文字母不区分大小写
            例：sjtu_strcasecmp("abc", "ABZ") 和 sjtu_strcasecmp("ABC", "abz") 都返回 -23
            sjtu_strcasecmp("abZ", "AB[") 和 sjtu_strcasecmp("abz", "AB[") 都返回 31
  输入参数：
  返 回 值：相等为0，不等则为第1个不相等字符的ASCII差值。
            若不相等字符处是不同的大小写字母，则统一转换为小写后比较。
            若不相等处是大写字母和其他字符，则返回对应小写字母和其他字符的差值。
  说    明：
***************************************************************************/
int sjtu_strcasecmp(const char s1[], const char s2[])
{
    /* 注意：函数内不允许定义任何形式的数组（包括静态数组） */
    //全部转小写
    int i = 0;
    while(s1[i] != '\0' && s2[i] != '\0'){
        if(s1[i] != s2[i]){
            char ss1,ss2;
            if(s1[i] >= 'A' && s1[i] <= 'Z' ){
                ss1 = s1[i] - 'A' + 'a';
            }else{
                ss1 = s1[i];
            }

            if(s2[i] >= 'A' &&  s2[i] <= 'Z'){
                ss2 = s2[i]- 'A' + 'a';
            }else{
                ss2 = s2[i];
            }

            if(ss1 != ss2) return (int)(ss1- ss2);
        }
        i ++;
    }

     if(s1[i] != s2[i]){
        char ss1,ss2;
        if(s1[i] >= 'A' && s1[i] <= 'Z' ){
            ss1 = s1[i] - 'A' + 'a';
        }else{
            ss1 = s1[i];
        }

        if(s2[i] >= 'A' && s2[i] <= 'Z'){
            ss2 = s2[i]- 'A' + 'a';
        }else{
            ss2 = s2[i];
        }

        return (int)(ss1 - ss2);
    }
    

    return 0; //return值可根据需要修改
}

/*********************************************p******************************
  函数名称：
  功    能：比较字符串s1和s2的前len个字符的大小，英文字母要区分大小写
  输入参数：
  返 回 值：相等为0，不等则为第1个不相等字符的ASCII差值。
  说    明：
***************************************************************************/
int sjtu_strncmp(const char s1[], const char s2[], const int len)
{
    /* 注意：函数内不允许定义任何形式的数组（包括静态数组） */
    int i = 0;
    while(i < len && s1[i] != '\0' && s2[i] != '\0'){
        if(s1[i] != s2[i]){
            return int(s1[i] - s2[i]);
        }
        i ++;
    }
    if(i == len) return 0;

    if(s1[i] != s2[i]){
        return int(s1[i] - s2[i]);
    }
    return 0; //return值可根据需要修改
}

/***************************************************************************
  函数名称：
  功    能：比较字符串s1和s2的前len个字符的大小，英文字母不分大小写
  输入参数：
  返 回 值：相等为0，不等则为第1个不相等字符的ASCII差值。
  说    明：
***************************************************************************/
int sjtu_strcasencmp(const char s1[], const char s2[], const int len)
{
    /* 注意：函数内不允许定义任何形式的数组（包括静态数组） */
    int i = 0;
    while(i< len &&  s1[i] != '\0' && s2[i] != '\0'){
        if(s1[i] != s2[i]){
            char ss1,ss2;
            if(s1[i] >= 'A' && s1[i] <= 'Z' ){
                ss1 = s1[i] - 'A' + 'a';
            }else{
                ss1 = s1[i];
            }

            if(s2[i] >= 'A' && s2[i] <= 'Z'){
                ss2 = s2[i]- 'A' + 'a';
            }else{
                ss2 = s2[i];
            }
            if(ss1 != ss2){
                return (int)(ss1 - ss2);
            }
        }
        i ++;
    }

    if(i == len) return 0;

    if(s1[i]== '\0' || s2[i] == '\0'){
        char ss1,ss2;
        if(s1[i] >= 'A' && s1[i] <= 'Z' ){
            ss1 = s1[i] - 'A' + 'a';
        }else{
            ss1 = s1[i];
        }

        if(s2[i] >= 'A' && s2[i] <= 'Z'){
            ss2 = s2[i]- 'A' + 'a';
        }else{
            ss2 = s2[i];
        }

        return (int)(ss1 - ss2);
    }   

    return 0; //return值可根据需要修改
}

/***************************************************************************
  函数名称：
  功    能：将字符串str中所有小写字母均转为大写，其他字符不变，转换后放在原串中
  输入参数：
  返 回 值：0
  说    明：
***************************************************************************/
int sjtu_strupr(char str[])
{
    /* 注意：函数内不允许定义任何形式的数组（包括静态数组） */
    int i = 0;
    while(str[i] != '\0'){
        if(str[i] >= 'a' && str[i] <= 'z'){
            str[i] += 'A' - 'a';
        }
        i++;
    }
    return 0; //return值可根据需要修改
}

/***************************************************************************
  函数名称：
  功    能：将字符串str中所有大写字母均转为小写，其他字符不变，转换后放在原串中
  输入参数：
  返 回 值：0
  说    明：
***************************************************************************/
int sjtu_strlwr(char str[])
{
    /* 注意：函数内不允许定义任何形式的数组（包括静态数组） */
    int i = 0;
    while(str[i] != '\0'){
        if(str[i] >= 'A' && str[i] <= 'Z'){
            str[i] += -'A' + 'a';
        }
        i++;
    }
    return 0; //return值可根据需要修改
    return 0; //return值可根据需要修改
}

/***************************************************************************
  函数名称：
  功    能：在字符串str中寻找字符ch第1次出现的位置，顺序是从左到右
  输入参数：
  返 回 值：找到：返回1-n（位置从1开始），未找到则返回0
  说    明：
***************************************************************************/
int sjtu_strchr(const char str[], char ch)
{
    /* 注意：函数内不允许定义任何形式的数组（包括静态数组） */
    int i = 0;
    while(str[i] != '\0'){
        if(str[i] == ch){
            return i + 1;
        }
        i ++;
    }
    if(str[i] == '\0'){
        return 0;
    }
    return 0; //return值可根据需要修改
}

/***************************************************************************
  函数名称：
  功    能：在字符串str中寻找字符串substr第1次出现的位置，顺序是从左到右
  输入参数：
  返 回 值：找到：返回1-n（位置从1开始），未找到则返回0
  说    明：
***************************************************************************/
int sjtu_strstr(const char str[], const char substr[])
{
    /* 注意：函数内不允许定义任何形式的数组（包括静态数组） */
    int i = 0;
    while(str[i] != '\0'){
        int j = 0;
        bool yes = true;
        while(substr[j] != '\0'){
            if(str[i+j] != substr[j]){
                yes = false;
            }
            j++;
        }
        if(yes){
            return i + 1;
        }
        i ++;
    }
    return 0; //return值可根据需要修改
}

/***************************************************************************
  函数名称：
  功    能：在字符串str中寻找字符ch第1次出现的位置，顺序是从右到左
  输入参数：
  返 回 值：找到：返回1-n（位置从1开始），未找到则返回0
  说    明：
***************************************************************************/
int sjtu_strrchr(const char str[], const char ch)
{
    /* 注意：函数内不允许定义任何形式的数组（包括静态数组） */
    int i = 0;
    while(str[i] != '\0'){
        i ++;
    }

    // i在 '\0'处
    --i;
    while(i >= 0){
        if(str[i] == ch){
            return i + 1;
        }
        i --;
    }

    return 0; //return值可根据需要修改
}

/***************************************************************************
  函数名称：
  功    能：在字符串str中寻找字符串substr第1次出现的位置，顺序是从右到左
  输入参数：
  返 回 值：找到：返回1-n（位置从1开始），未找到则返回0
  说    明：
***************************************************************************/
int sjtu_strrstr(const char str[], const char substr[])
{
    /* 注意：函数内不允许定义任何形式的数组（包括静态数组） */
    int i = 0;
    while(str[i] != '\0'){
        i ++;
    }
    i --;


    while(i >= 0){
        int j = 0;
        bool yes = true;
        while(substr[j] != '\0'){
            if(str[i+j] != substr[j]){
                yes = false;
            }
            j++;
        }
        if(yes){
            return i + 1;
        }
        i --;
    }

    return 0; //return值可根据需要修改
}

/***************************************************************************
  函数名称：
  功    能：宇符串反转，放入原串中
  输入参数：
  返 回 值：0
  说    明：
***************************************************************************/
int sjtu_strrev(char str[])
{
    /* 注意：函数内不允许定义任何形式的数组（包括静态数组） */
    int right = 0;
    while(str[right] != '\0'){
        right ++;
    }
    right --;
    int left = 0;
    while(left + 1 < right){
        char tmp = str[left];
        str[left] = str[right];
        str[right] = tmp;
        left ++;
        right --;
        
    }

    return 0; //return值可根据需要修改
}


#endif


/* -----------------------------------------

     本行下方内容 不 允 许 改 动

   ----------------------------------------- */

#include <iostream>
#include <cstdio>
using namespace std;

void wait_for_enter() {
    // don't wait.
    cout << endl << endl;
    return;
}


/***************************************************************************
    函数名称：
    功    能：
    输入参数：
    返 回 值：
    说    明：细节可能有错，若发现，请及时反映
***************************************************************************/
int main()
{
    if (1) {
        char s1[]="abcdefghijklmnopqrstuvwxyz";
        char s2[]="abcdefghijklmnopqrstuvwxyz\0UVWXYZ";
        char s3[]="";

        cout << "sjtu_strlen()测试部分：" << endl;
        cout << "1.s1     的长度应该是26，实际是：" << sjtu_strlen(s1)      << endl;
        cout << "2.s2     的长度应该是26，实际是：" << sjtu_strlen(s2)      << endl;
        cout << "3.&s2[27]的长度应该是6， 实际是：" << sjtu_strlen(&s2[27]) << endl;
        cout << "4.s3     的长度应该是0， 实际是：" << sjtu_strlen(s3)      << endl;

    wait_for_enter();
        }

    if (1) {
        char s1[80]="abcdefghij";
        char s2[]="abcde";
        char s3[]="hello\0UVWXYZ";

        cout << "sjtu_strcat()测试部分：" << endl;
        cout << "1.s1的输出应该是abcdefghij，                实际是：" << s1 << endl;
        cout << "  s1的长度应该是10，                        实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strcat(s1, s2);
        cout << "2.s1的输出应该是abcdefghijabcde，           实际是：" << s1            << endl;
        cout << "  s1的长度应该是15，                        实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strcat(s1, s3);
        cout << "3.s1的输出应该是abcdefghijabcdehello，      实际是：" << s1            << endl;
        cout << "  s1的长度应该是20，                        实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strcat(s1, &s3[6]);
        cout << "4.s1的输出应该是abcdefghijabcdehelloUVWXYZ，实际是：" << s1            << endl;
        cout << "  s1的长度应该是26，                        实际是：" << sjtu_strlen(s1) << endl;

    wait_for_enter();
    }

    if (1) {
        char s1[80] = "abcdefghij";
        char s2[] = "abcde";
        char s3[] = "hello\0UVWXYZ";

        cout << "sjtu_strncat()测试部分：" << endl;
        cout << "1.s1的输出应该是abcdefghij，                实际是：" << s1 << endl;
        cout << "  s1的长度应该是10，                        实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strncat(s1, s2, 3);
        cout << "2.s1的输出应该是abcdefghijabc，             实际是：" << s1 << endl;
        cout << "  s1的长度应该是13，                        实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strncat(s1, s3, 100);
        cout << "3.s1的输出应该是abcdefghijabchello，        实际是：" << s1 << endl;
        cout << "  s1的长度应该是18，                        实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strncat(s1, &s3[6], 6);
        cout << "4.s1的输出应该是abcdefghijabchelloUVWXYZ，  实际是：" << s1 << endl;
        cout << "  s1的长度应该是24，                        实际是：" << sjtu_strlen(s1) << endl;

        wait_for_enter();
    }

    if (1) {
        char s1[80]="abcdefghijklm";
        char s2[]="abcde";
        char s3[]="hello\0UVWXYZ";
        char s4[80];

        cout << "sjtu_strcpy()测试部分：" << endl;
        cout << "1.s1的输出应该是abcdefghijklm，   实际是：" << s1            << endl;
        cout << "  s1的长度应该是13，              实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strcpy(s1, s2);
        cout << "2.s1的输出应该是abcde，           实际是：" << s1            << endl;
        cout << "  s1的长度应该是5，               实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strcpy(s1, &s3[6]);
        cout << "3.s1的输出应该是UVWXYZ，          实际是：" << s1            << endl;
        cout << "  s1的长度应该是6，               实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strcpy(s1, s3);
        cout << "4.s1的输出应该是hello，           实际是：" << s1            << endl;
        cout << "  s1的长度应该是5，               实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strcpy(s4, s2);
        sjtu_strcat(s4, s3);
        sjtu_strcat(s4, &s3[6]);
        cout << "5.s4的输出应该是abcdehelloUVWXYZ，实际是：" << s4            << endl;
        cout << "  s4的长度应该是16，              实际是：" << sjtu_strlen(s4) << endl;

    wait_for_enter();
    }

    if (1) {
        char s1[80]="abcdefghijklm";
        char s2[]="abcde";
        char s3[]="hello\0UVWXYZ";
        char s4[80];

        cout << "sjtu_strncpy()测试部分：" << endl;
        cout << " 1.s1的输出应该是abcdefghijklm，   实际是：" << s1            << endl;
        cout << "   s1的长度应该是13，              实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strncpy(s1, s3, 10);
        cout << " 2.s1的输出应该是hellofghijklm，   实际是：" << s1            << endl;
        cout << "   s1的长度应该是13，              实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strcpy(s1, "abcdefghijklm");
        sjtu_strncpy(s1, s3, 5);
        cout << " 3.s1的输出应该是hellofghijklm，   实际是：" << s1            << endl;
        cout << "   s1的长度应该是13，              实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strcpy(s1, "abcdefghijklm");
        sjtu_strncpy(s1, s3, 3);
        cout << " 4.s1的输出应该是heldefghijklm，   实际是：" << s1            << endl;
        cout << "   s1的长度应该是13，              实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strcpy(s1, "abcdefghijklm");
        sjtu_strncpy(&s1[4], s3, 10);
        cout << " 5.s1的输出应该是abcdhellojklm，   实际是：" << s1            << endl;
        cout << "   s1的长度应该是13，              实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strcpy(s1, "abcdefghijklm");
        sjtu_strncpy(&s1[4], s3, 5);
        cout << " 6.s1的输出应该是abcdhellojklm，   实际是：" << s1            << endl;
        cout << "   s1的长度应该是13，              实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strcpy(s1, "abcdefghijklm");
        sjtu_strncpy(&s1[4], s3, 3);
        cout << " 7.s1的输出应该是abcdhelhijklm，   实际是：" << s1            << endl;
        cout << "   s1的长度应该是13，              实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strcpy(s1, "abcdefghijklm");
        sjtu_strncpy(&s1[4], &s3[6], 10);
        cout << " 8.s1的输出应该是abcdUVWXYZklm，   实际是：" << s1            << endl;
        cout << "   s1的长度应该是13，              实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strcpy(s1, "abcdefghijklm");
        sjtu_strncpy(&s1[4], &s3[6], 6);
        cout << " 9.s1的输出应该是abcdUVWXYZklm，   实际是：" << s1            << endl;
        cout << "   s1的长度应该是13，              实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strcpy(s1, "abcdefghijklm");
        sjtu_strncpy(&s1[4], &s3[6], 3);
        cout << "10.s1的输出应该是abcdUVWhijklm，   实际是：" << s1            << endl;
        cout << "   s1的长度应该是13，              实际是：" << sjtu_strlen(s1) << endl;

        sjtu_strncpy(s4, s2, sjtu_strlen(s2));
        s4[sjtu_strlen(s2)] = 0;
        cout << "11.s4的输出应该是abcde，           实际是：" << s4            << endl;
        cout << "   s4的长度应该是5，               实际是：" << sjtu_strlen(s4) << endl;

        sjtu_strcat(s4, s3);
        cout << "12.s4的输出应该是abcdehello，      实际是：" << s4            << endl;
        cout << "   s4的长度应该是10，              实际是：" << sjtu_strlen(s4) << endl;

        int old_len = sjtu_strlen(s4);
        sjtu_strncpy(&s4[10], &s3[6], sjtu_strlen(&s3[6]));
        s4[old_len + sjtu_strlen(&s3[6]) ] = 0;
        cout << "13.s4的输出应该是abcdehelloUVWXYZ，实际是：" << s4            << endl;
        cout << "   s4的长度应该是16，              实际是：" << sjtu_strlen(s4) << endl;

    wait_for_enter();
    }

    if (1) {
        char s1[]="horse";
        char s2[]="house";
        char s3[]="hell";
        char s4[]="hello";
        char s5[]="hello";
        char s6[]="hell";
        char s7[]="hello";
        char s8[]="hello";
        char s9[]="hello";
        char s10[]="hello\0UVWXYZ";
        char s11[]="HELLO";
        char s12[]="hello";
        char s13[]="HeLlO";
        char s14[]="hElLo";

        cout << "sjtu_strcmp()测试部分：" << endl;
        cout << "1.s1 和s2 的输出应该是-3，  实际是：" << sjtu_strcmp(s1,  s2)  << endl;
        cout << "2.s3 和s4 的输出应该是-111，实际是：" << sjtu_strcmp(s3,  s4)  << endl;
        cout << "3.s5 和s6 的输出应该是111， 实际是：" << sjtu_strcmp(s5,  s6)  << endl;
        cout << "4.s7 和s8 的输出应该是0，   实际是：" << sjtu_strcmp(s7,  s8)  << endl;
        cout << "5.s9 和s10的输出应该是0，   实际是：" << sjtu_strcmp(s9,  s10) << endl;
        cout << "6.s11和s12的输出应该是-32， 实际是：" << sjtu_strcmp(s11, s12) << endl;
        cout << "7.s13和s14的输出应该是-32， 实际是：" << sjtu_strcmp(s13, s14) << endl;

    wait_for_enter();
    }



#if I_WANT_MORE


    if (1) {
        char s1[]="horse";
        char s2[]="house";
        char s3[]="hell";
        char s4[]="hello";
        char s5[]="hello";
        char s6[]="hell";
        char s7[]="hello";
        char s8[]="hello";
        char s9[]="hello";
        char s10[]="hello\0UVWXYZ";
        char s11[]="HELLO";
        char s12[]="hello";
        char s13[]="HeLlO";
        char s14[]="hElLo";
        char s15[] = "HeLlO";
        char s16[] = "hElMo";
        char s17[] = "HeLXO";
        char s18[] = "hEllo";
        char s19[] = "HeL]O";//]=93
        char s20[] = "hEllo";//l=108
        char s21[] = "HeL]O";//]=93
        char s22[] = "hElLo";//L=76
        char s23[] = "HeL O";//空格=32
        char s24[] = "hEllo";//l=108
        char s25[] = "HeL O";//空格=32
        char s26[] = "hElLo";//L=76

        cout << "sjtu_strcasecmp()测试部分：" << endl;
        cout << "1.s1 和s2 的输出应该是-3，  实际是：" << sjtu_strcasecmp(s1,  s2)  << endl;
        cout << "2.s3 和s4 的输出应该是-111，实际是：" << sjtu_strcasecmp(s3,  s4)  << endl;
        cout << "3.s5 和s6 的输出应该是111， 实际是：" << sjtu_strcasecmp(s5,  s6)  << endl;
        cout << "4.s7 和s8 的输出应该是0，   实际是：" << sjtu_strcasecmp(s7,  s8)  << endl;
        cout << "5.s9 和s10的输出应该是0，   实际是：" << sjtu_strcasecmp(s9,  s10) << endl;
        cout << "6.s11和s12的输出应该是0，   实际是：" << sjtu_strcasecmp(s11, s12) << endl;
        cout << "7.s13和s14的输出应该是0，   实际是：" << sjtu_strcasecmp(s13, s14) << endl;
        cout << "8.s15和s16的输出应该是-1 ， 实际是：" << sjtu_strcasecmp(s15, s16) << endl;
        cout << "  s16和s15的输出应该是1 ，  实际是：" << sjtu_strcasecmp(s16, s15) << endl;
        cout << "9.s17和s18的输出应该是12，  实际是：" << sjtu_strcasecmp(s17, s18) << endl;
        cout << "  s18和s17的输出应该是-12， 实际是：" << sjtu_strcasecmp(s18, s17) << endl;
        cout << "10.s19和s20的输出应该是-15，实际是：" << sjtu_strcasecmp(s19, s20) << endl;
        cout << "   s20和s19的输出应该是15， 实际是：" << sjtu_strcasecmp(s20, s19) << endl;
        cout << "11.s21和s22的输出应该是-15，实际是：" << sjtu_strcasecmp(s21, s22) << endl;
        cout << "   s22和s21的输出应该是15， 实际是：" << sjtu_strcasecmp(s22, s21) << endl;
        cout << "12.s23和s24的输出应该是-76，实际是：" << sjtu_strcasecmp(s23, s24) << endl;
        cout << "   s24和s23的输出应该是76， 实际是：" << sjtu_strcasecmp(s24, s23) << endl;
        cout << "13.s25和s26的输出应该是-76，实际是：" << sjtu_strcasecmp(s25, s26) << endl;
        cout << "   s26和s25的输出应该是76， 实际是：" << sjtu_strcasecmp(s26, s25) << endl;

    wait_for_enter();
    }

    if (1) {
        char s1[]="horse";
        char s2[]="house";
        char s3[]="hell";
        char s4[]="hello";
        char s5[]="hello";
        char s6[]="hell";
        char s7[]="hello";
        char s8[]="hello";
        char s9[]="hello";
        char s10[]="hello\0UVWXYZ";
        char s11[]="HELLO";
        char s12[]="hello";
        char s13[]="HeLlO";
        char s14[]="hElLo";

        cout << "sjtu_strncmp()测试部分：" << endl;
        cout << "1.s1 和s2 比较前10个字符的输出应该是-3，  实际是：" << sjtu_strncmp(s1,  s2,  10) << endl;
        cout << "  s1 和s2 比较前5 个字符的输出应该是-3，  实际是：" << sjtu_strncmp(s1,  s2,  5)  << endl;
        cout << "  s1 和s2 比较前3 个字符的输出应该是-3，  实际是：" << sjtu_strncmp(s1,  s2,  3)  << endl;
        cout << "  s1 和s2 比较前2 个字符的输出应该是0，   实际是：" << sjtu_strncmp(s1,  s2,  2)  << endl;
        cout << "2.s3 和s4 比较前10个字符的输出应该是-111，实际是：" << sjtu_strncmp(s3,  s4,  10) << endl;
        cout << "  s3 和s4 比较前5 个字符的输出应该是-111，实际是：" << sjtu_strncmp(s3,  s4,  5)  << endl;
        cout << "  s3 和s4 比较前4 个字符的输出应该是0，   实际是：" << sjtu_strncmp(s3,  s4,  4)  << endl;
        cout << "3.s5 和s6 比较前10个字符的输出应该是111 ，实际是：" << sjtu_strncmp(s5,  s6,  10) << endl;
        cout << "  s5 和s6 比较前5 个字符的输出应该是111， 实际是：" << sjtu_strncmp(s5,  s6,  5)  << endl;
        cout << "  s5 和s6 比较前4 个字符的输出应该是0，   实际是：" << sjtu_strncmp(s5,  s6,  4)  << endl;
        cout << "4.s7 和s8 比较前10个字符的输出应该是0 ，  实际是：" << sjtu_strncmp(s7,  s8,  10) << endl;
        cout << "  s7 和s8 比较前5 个字符的输出应该是0，   实际是：" << sjtu_strncmp(s7,  s8,  5)  << endl;
        cout << "  s7 和s8 比较前4 个字符的输出应该是0，   实际是：" << sjtu_strncmp(s7,  s8,  4)  << endl;
        cout << "5.s9 和s10比较前10个字符的输出应该是0 ，  实际是：" << sjtu_strncmp(s9,  s10, 10) << endl;
        cout << "  s9 和s10比较前5 个字符的输出应该是0，   实际是：" << sjtu_strncmp(s9,  s10, 5)  << endl;
        cout << "  s9 和s10比较前4 个字符的输出应该是0，   实际是：" << sjtu_strncmp(s9,  s10, 4)  << endl;
        cout << "6.s11和s12比较前10个字符的输出应该是-32， 实际是：" << sjtu_strncmp(s11, s12, 10) << endl;
        cout << "  s11和s12比较前5 个字符的输出应该是-32， 实际是：" << sjtu_strncmp(s11, s12, 5)  << endl;
        cout << "  s11和s12比较前2 个字符的输出应该是-32， 实际是：" << sjtu_strncmp(s11, s12, 2)  << endl;
        cout << "7.s13和s14比较前10个字符的输出应该是-32， 实际是：" << sjtu_strncmp(s13, s14, 10) << endl;
        cout << "  s13和s14比较前5 个字符的输出应该是-32， 实际是：" << sjtu_strncmp(s13, s14, 5)  << endl;
        cout << "  s13和s14比较前2 个字符的输出应该是-32， 实际是：" << sjtu_strncmp(s13, s14, 2)  << endl;

    wait_for_enter();
    }

    if (1) {
        char s1[]="horse";
        char s2[]="house";
        char s3[]="hell";
        char s4[]="hello";
        char s5[]="hello";
        char s6[]="hell";
        char s7[]="hello";
        char s8[]="hello";
        char s9[]="hello";
        char s10[]="hello\0UVWXYZ";
        char s11[]="HELLO";
        char s12[]="hello";
        char s13[]="HeLlO";
        char s14[]="hElLo";
        char s15[] = "HeLlO";
        char s16[] = "hElMo";
        char s17[] = "HeLXO";
        char s18[] = "hEllo";
        char s19[] = "HeL]O";//]=93
        char s20[] = "hEllo";//l=108
        char s21[] = "HeL]O";//]=93
        char s22[] = "hElLo";//L=76
        char s23[] = "HeL O";//空格=32
        char s24[] = "hEllo";//l=108
        char s25[] = "HeL O";//空格=32
        char s26[] = "hElLo";//L=76

        cout << "sjtu_strcasencmp()测试部分：" << endl;
        cout << "1.s1 和s2 比较前10个字符的输出应该是-3，  实际是：" << sjtu_strcasencmp(s1,  s2,  10) << endl;
        cout << "  s1 和s2 比较前5 个字符的输出应该是-3，  实际是：" << sjtu_strcasencmp(s1,  s2,  5)  << endl;
        cout << "  s1 和s2 比较前3 个字符的输出应该是-3，  实际是：" << sjtu_strcasencmp(s1,  s2,  3)  << endl;
        cout << "  s1 和s2 比较前2 个字符的输出应该是0，   实际是：" << sjtu_strcasencmp(s1,  s2,  2)  << endl;
        cout << "2.s3 和s4 比较前10个字符的输出应该是-111，实际是：" << sjtu_strcasencmp(s3,  s4,  10) << endl;
        cout << "  s3 和s4 比较前5 个字符的输出应该是-111，实际是：" << sjtu_strcasencmp(s3,  s4,  5)  << endl;
        cout << "  s3 和s4 比较前4 个字符的输出应该是0，   实际是：" << sjtu_strcasencmp(s3,  s4,  4)  << endl;
        cout << "3.s5 和s6 比较前10个字符的输出应该是111 ，实际是：" << sjtu_strcasencmp(s5,  s6,  10) << endl;
        cout << "  s5 和s6 比较前5 个字符的输出应该是111， 实际是：" << sjtu_strcasencmp(s5,  s6,  5)  << endl;
        cout << "  s5 和s6 比较前4 个字符的输出应该是0，   实际是：" << sjtu_strcasencmp(s5,  s6,  4)  << endl;
        cout << "4.s7 和s8 比较前10个字符的输出应该是0 ，  实际是：" << sjtu_strcasencmp(s7,  s8,  10) << endl;
        cout << "  s7 和s8 比较前5 个字符的输出应该是0，   实际是：" << sjtu_strcasencmp(s7,  s8,  5)  << endl;
        cout << "  s7 和s8 比较前4 个字符的输出应该是0，   实际是：" << sjtu_strcasencmp(s7,  s8,  4)  << endl;
        cout << "5.s9 和s10比较前10个字符的输出应该是0 ，  实际是：" << sjtu_strcasencmp(s9,  s10, 10) << endl;
        cout << "  s9 和s10比较前5 个字符的输出应该是0，   实际是：" << sjtu_strcasencmp(s9,  s10, 5)  << endl;
        cout << "  s9 和s10比较前4 个字符的输出应该是0，   实际是：" << sjtu_strcasencmp(s9,  s10, 4)  << endl;
        cout << "6.s11和s12比较前10个字符的输出应该是0，   实际是：" << sjtu_strcasencmp(s11, s12, 10) << endl;
        cout << "  s11和s12比较前5 个字符的输出应该是0，   实际是：" << sjtu_strcasencmp(s11, s12, 5)  << endl;
        cout << "  s11和s12比较前2 个字符的输出应该是0，   实际是：" << sjtu_strcasencmp(s11, s12, 2)  << endl;
        cout << "7.s13和s14比较前10个字符的输出应该是0，   实际是：" << sjtu_strcasencmp(s13, s14, 10) << endl;
        cout << "  s13和s14比较前5 个字符的输出应该是0，   实际是：" << sjtu_strcasencmp(s13, s14, 5)  << endl;
        cout << "  s13和s14比较前2 个字符的输出应该是0，   实际是：" << sjtu_strcasencmp(s13, s14, 2)  << endl;
        cout << "8.s15和s16比较前2个字符的输出应该是0 ，   实际是：" << sjtu_strcasencmp(s15, s16, 2) << endl;
        cout << "  s16和s15比较前2个字符的输出应该是0 ，   实际是：" << sjtu_strcasencmp(s16, s15, 2) << endl;
        cout << "9.s17和s18比较前4个字符的输出应该是12，   实际是：" << sjtu_strcasencmp(s17, s18, 4) << endl;
        cout << "  s18和s17比较前4个字符的输出应该是-12，  实际是：" << sjtu_strcasencmp(s18, s17, 4) << endl;
        cout << "10.s19和s20比较前4个字符的输出应该是-15， 实际是：" << sjtu_strcasencmp(s19, s20, 4) << endl;
        cout << "   s20和s19比较前4个字符的输出应该是15，  实际是：" << sjtu_strcasencmp(s20, s19, 4) << endl;
        cout << "11.s21和s22比较前4个字符的输出应该是-15， 实际是：" << sjtu_strcasencmp(s21, s22, 4) << endl;
        cout << "   s22和s21比较前4个字符的输出应该是15，  实际是：" << sjtu_strcasencmp(s22, s21, 4) << endl;
        cout << "12.s23和s24比较前4个字符的输出应该是-76， 实际是：" << sjtu_strcasencmp(s23, s24, 4) << endl;
        cout << "   s24和s23比较前4个字符的输出应该是76，  实际是：" << sjtu_strcasencmp(s24, s23, 4) << endl;
        cout << "13.s25和s26比较前4个字符的输出应该是-76， 实际是：" << sjtu_strcasencmp(s25, s26, 4) << endl;
        cout << "   s26和s25比较前4个字符的输出应该是76，  实际是：" << sjtu_strcasencmp(s26, s25, 4) << endl;

    wait_for_enter();
    }

    if (1) {
        char s1[]="123horseHELLO*#@";
        char s2[]="1A2b3C*d#E@f";

        cout << "sjtu_strupr()测试部分：" << endl;
        sjtu_strupr(s1);
        cout << "1.s1 的输出应该是123HORSEHELLO*#@，实际是：" << s1 << endl;
        sjtu_strupr(s2);
        cout << "2.s2 的输出应该是1A2B3C*D#E@F，    实际是：" << s2 << endl;

    wait_for_enter();
    }

    if (1) {
        char s1[]="123horseHELLO*#@";
        char s2[]="1A2b3C*d#E@f";

        cout << "sjtu_strlwr()测试部分：" << endl;
        sjtu_strlwr(s1);
        cout << "1.s1 的输出应该是123horsehello*#@，实际是：" << s1 << endl;
        sjtu_strlwr(s2);
        cout << "2.s2 的输出应该是1a2b3c*d#e@f，    实际是：" << s2 << endl;

    wait_for_enter();
    }

    if (1) {
        char s1[]="This is a pencil.";

        cout << "sjtu_strchr()测试部分：" << endl;
        cout << "1.s1 的输出应该是1，实际是：" << sjtu_strchr(s1, 'T') << endl;
        cout << "2.s1 的输出应该是3，实际是：" << sjtu_strchr(s1, 'i') << endl;
        cout << "3.s1 的输出应该是5，实际是：" << sjtu_strchr(s1, ' ') << endl;
        cout << "4.s1 的输出应该是0，实际是：" << sjtu_strchr(s1, 'x') << endl;

    wait_for_enter();
    }

    if (1) {
        char s1[]="This is a pencil.";
        char s2[]="aabbbceddbbbceeeff";
        char s3[]="abcde";

        cout << "sjtu_strstr()测试部分：" << endl;
        cout << "1.s1 的输出应该是1， 实际是：" << sjtu_strstr(s1, "T")      << endl;
        cout << "  s1 的输出应该是3， 实际是：" << sjtu_strstr(s1, "is")     << endl;
        cout << "  s1 的输出应该是11，实际是：" << sjtu_strstr(s1, "pencil") << endl;
        cout << "  s1 的输出应该是0， 实际是：" << sjtu_strstr(s1, "Pencil") << endl;
        cout << "2.s2 的输出应该是3， 实际是：" << sjtu_strstr(s2, "bb")     << endl;
        cout << "  s2 的输出应该是3， 实际是：" << sjtu_strstr(s2, "bbb")    << endl;
        cout << "  s2 的输出应该是4， 实际是：" << sjtu_strstr(s2, "bbc")    << endl;
        cout << "  s2 的输出应该是0， 实际是：" << sjtu_strstr(s2, "bbbb")   << endl;
        cout << "  s2 的输出应该是6， 实际是：" << sjtu_strstr(s2, "ce")     << endl;
        cout << "  s2 的输出应该是13，实际是：" << sjtu_strstr(s2, "cee")    << endl;
        cout << "3.s3 的输出应该是1， 实际是：" << sjtu_strstr(s3, "abcde")  << endl;
        cout << "  s3 的输出应该是0， 实际是：" << sjtu_strstr(s3, "abcdef") << endl;


    wait_for_enter();
    }

    if (1) {
        char s1[]="This is a pencil.";

        cout << "sjtu_strrchr()测试部分：" << endl;
        cout << "1.s1 的输出应该是1， 实际是：" << sjtu_strrchr(s1, 'T') << endl;
        cout << "2.s1 的输出应该是15，实际是：" << sjtu_strrchr(s1, 'i') << endl;
        cout << "3.s1 的输出应该是10，实际是：" << sjtu_strrchr(s1, ' ') << endl;
        cout << "4.s1 的输出应该是0， 实际是：" << sjtu_strrchr(s1, 'x') << endl;

    wait_for_enter();
    }

    if (1) {
        char s1[]="This is a pencil.";
        char s2[]="aabbbceddbbbceeeff";
        char s3[]="abcde";

        cout << "sjtu_strrstr()测试部分：" << endl;
        cout << "1.s1 的输出应该是1， 实际是：" << sjtu_strrstr(s1, "T")      << endl;
        cout << "  s1 的输出应该是6， 实际是：" << sjtu_strrstr(s1, "is")     << endl;
        cout << "  s1 的输出应该是11，实际是：" << sjtu_strrstr(s1, "pencil") << endl;
        cout << "  s1 的输出应该是0， 实际是：" << sjtu_strrstr(s1, "Pencil") << endl;
        cout << "2.s2 的输出应该是11，实际是：" << sjtu_strrstr(s2, "bb")     << endl;
        cout << "  s2 的输出应该是10，实际是：" << sjtu_strrstr(s2, "bbb")    << endl;
        cout << "  s2 的输出应该是11，实际是：" << sjtu_strrstr(s2, "bbc")    << endl;
        cout << "  s2 的输出应该是0， 实际是：" << sjtu_strrstr(s2, "bbbb")   << endl;
        cout << "  s2 的输出应该是13，实际是：" << sjtu_strrstr(s2, "ce")     << endl;
        cout << "  s2 的输出应该是13，实际是：" << sjtu_strrstr(s2, "cee")    << endl;
        cout << "3.s3 的输出应该是1， 实际是：" << sjtu_strrstr(s3, "abcde")  << endl;
        cout << "  s3 的输出应该是0， 实际是：" << sjtu_strrstr(s3, "abcdef") << endl;

    wait_for_enter();
        }

    if (1) {
        char s1[]="This is a pencil.";
        char s2[]="aabbbceddbbbceeeff";
        char s3[]="";

        cout << "sjtu_strrev()测试部分：" << endl;
        cout << "1.s1 的输出应该是This is a pencil.，  实际是：" << s1 << endl;
        sjtu_strrev(s1);
        cout << "  s1 的输出应该是.licnep a si sihT，  实际是：" << s1 << endl;
        cout << "2.s2 的输出应该是aabbbceddbbbceeeff， 实际是：" << s2 << endl;
        sjtu_strrev(s2);
        cout << "  s2 的输出应该是ffeeecbbbddecbbbaa， 实际是：" << s2 << endl;

        cout << "3.s3 的输出应该是空， 实际是：" << s3 << endl;  //不需要输出汉字"空"，直接无内容即可
        sjtu_strrev(s3);
        cout << "  s3 的输出应该是空， 实际是：" << s3 << endl;  //不需要输出汉字"空"，直接无内容即可

    wait_for_enter();
        }

#endif


    return 0;
}
