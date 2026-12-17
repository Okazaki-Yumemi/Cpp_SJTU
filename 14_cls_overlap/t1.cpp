// 刘培锐 525714910036 CS2635

#include <iostream>
#include <sstream>  // 用字符串流模拟 cin 输入。
using namespace std;

// !!!!!!!!!!!!!!!!!!!!
// 任务从第 130 行开始看。
// !!!!!!!!!!!!!!!!!!!!

#define TO_STR(x) #x
#define STR(x) TO_STR(x)
#define TODO() static_assert(false, "注意看，第 " STR(__LINE__) " 行有一个 TODO 你还没做。")

// ---------------------------------------------------------
// 下面是一个基于链表的内存分配登记器，用于追踪你的 new delete 过程。
// 这部分代码只是用于发现你有没有 new delete 用错的地方。
// 你不需要理解这是怎么实现的。当然如果特别感兴趣，可以阅读一下。

struct AllocMonitor
{
    struct Node
    {
        void *addr;
        int type;
        Node *next;
    } *node = nullptr;

    void add(void *addr, int type)
    {
        Node *n = (Node *)calloc(1, sizeof(Node));
        n->addr = addr;
        n->type = type;
        if (!node)
            node = n;
        else
        {
            n->next = node;
            node = n;
        }
    }

    void ensure(void *addr, int type)
    {
        Node *p = node;
        while (p)
        {
            if (p->addr == addr && p->type == type)
                return;
            else if (p->addr == addr)
            {
                cout << "分配释放方式不匹配！请联系助教检查。" << endl;
                exit(-1);
            }

            p = p->next;
        }
        cout << "找不到这块内存！" << endl;
        exit(-1);
    }

    void remove(void *addr, int type)
    {
        ensure(addr, type);
        if (node->addr == addr && node->type == type)
        {
            Node *p = node;
            node = p->next;
            free(p);
            return;
        }

        Node *prev = node;
        Node *curr = node->next;
        while (true)
        {
            if (curr->addr == addr && curr->type == type)
            {
                prev->next = curr->next;
                free(curr);
                return;
            }
            prev = prev->next;
            curr = curr->next;
        }
    }

    ~AllocMonitor()
    {
        if (node && node->next)
        {
            cout << "内存没释放干净！请联系助教检查。" << endl;
            exit(-1);
        }
    }
} static allocMonitor;

void *operator new(size_t size)
{
    void *addr = malloc(size);
    if (!addr)
        return addr;
    allocMonitor.add(addr, 0);
    return addr;
}

void *operator new[](size_t size)
{
    void *addr = malloc(size);
    if (!addr)
        return addr;
    allocMonitor.add(addr, 1);
    return addr;
}

void operator delete(void *addr)
{
    allocMonitor.remove(addr, 0);
    free(addr);
}

void operator delete[](void *addr)
{
    allocMonitor.remove(addr, 1);
    free(addr);
}

// 内存管理监控代码到此结束。
// ---------------------------------
// 下面是你的任务。
// 只允许在标有 TODO 的地方改代码。

// 本题有很多新的函数，已经实现好了。你要认真阅读并思考。不是说 TODO 写完就行了。

// 如果你想仅测试已经写完的函数，让部分函数保留 TODO()，可以将第 13 行的 false 改成 true，这样 TODO() 就不会造成编译错误了。
// 然后，在 main 函数里将不想要的测试设成 if (0)

// main 函数的测试样例也建议认真阅读（含解读注释）。


class Fraction {
protected:
    int denominator;  // 分母
    int numerator;    // 分子

    void simplify() {
        if (!valid())
            return;

        for (int i = 2; i <= denominator; i++) {
            if (denominator % i == 0 && numerator % i == 0) {
                denominator /= i;
                numerator /= i;
            }
        }

        if (denominator < 0) {  // 把符号放到分子上。
            denominator = -denominator;
            numerator = -numerator;
        }
    }

public:
    Fraction() {
        denominator = 1;
        numerator = 0;
    }


    /**
     * 此函数实现后，下方几个代码都会调用此函数：
     *   Fraction f = 1;  // 如果定义了 operator = (int x)，则调用运算符重载；若无，则调用本函数。
     *   Fraction f {1};
     *   (Fraction) 1;    // 动态类型转换。
     *
     *   void f(Fraction f); f(1);  // 向不允许接受int，但允许接受 Fraction 的函数传递 int，会调用本函数做类型转换。
     */
    Fraction(int other) {
        denominator = 1;
        numerator = other;
    }

    Fraction(int numerator, int denominator) {
        this->denominator = denominator;
        this->numerator = numerator;
        this->simplify();
    }


    Fraction(const Fraction& other) {
        this->denominator = other.denominator;
        this->numerator = other.numerator;
        this->simplify();
    }


    bool valid() const {
        return denominator != 0;
    }


    int getDenominator() const {
        return denominator;
    }

    int getNumerator() const {
        return numerator;
    }


    Fraction& operator = (const Fraction& other) {
        if(this == &other){
            return *this;
        }else{
            this->numerator = other.numerator;
            this->denominator = other.denominator;
        }
    }

    Fraction& operator = (int other) {
        this->numerator = other;
        this->denominator = 1;
    }


    /** 
     * 适用于：
     *   Fraction f {2, 1}, g {3, 1};
     *   f == g;   <---- 此处
     */
    bool operator == (const Fraction& other) const {
        if(this->denominator == other.denominator && this->numerator == other.numerator){
            return true;
        }else{
            return false;
        }
    }

    /** 
     * 适用于：
     *   Fraction f {2, 1};
     *   f == 2;   <---- 此处
     */
    bool operator == (const int other) const {
        if(this->denominator == 1 && this->numerator == other){
            return true;
        }else{
            return false;
        }
    }


    /** 
     * 适用于：
     *   Fraction f {2, 1};
     *   2 == f;   <---- 此处
     */
    friend bool operator == (const int other, const Fraction& f) {
        if(f.denominator == 1 && f.numerator == other){
            return true;
        }else{
            return false;
        }
    }


    bool operator == (double other) const {  // 注：精度要求到 1e-6 即可。
        if (((int)((double)this->numerator*1e6 / this->denominator)) == (int)(other*1e6)){
            return true;
        }else{
            return false;
        }
        
    }

    friend bool operator == (double other, const Fraction& f) {  // 注：精度要求到 1e-6 即可。
        if(((int)((double)f.numerator*1e6 / f.denominator)) == (int)(other*1e6)){
            return true;
        }else{
            return false;
        }
    }


    bool operator != (const Fraction& other) const {
        if(this->denominator != other.denominator || this->numerator != other.numerator){
            return true;
        }else{
            return false;
        }
    }

    // 注意：我们不特意实现 operator != (const int other)。
    //    但是你会注意到，main 函数里用 != 比较 Fraction 和 int 的代码也能正常运行。
    // 原因：我们定义了构造函数 Fraction(int other)。编译器注意到我们没做针对 int 的 != 运算符重载，
    //      但是发现我们做了 int 到 Fraction 转换的构造函数，于是会自动将 int 转换成一个 Fraction，
    //      然后调用 operator != (const Fraction& other) 函数。
    //    但是单独实现针对 operator != (int other) 也是有好处的：减少一次构造和析构，能提升性能（虽然暂时感知不到）

    

    friend bool operator < (const Fraction& a, const Fraction& b) {
        return a.numerator * b.denominator < b.numerator * a.denominator;
    }

    // 上面特意用 friend 定义了接收两个 Fraction 的 operator < (const Fraction& a, const Fraction& b)
    //
    // 这个带 friend 的函数不是 Fraction 的成员函数，
    // ta 实际上和外部函数没区别，只是由于 friend 存在，你可以在该函数里直接访问 Fraction 的 private 和 protected 成员。
    //
    // 如此，当我们写 Fraction a; 1 < a;  会自动对 1 触发 Fraction(int other) 构造函数，然后执行上面的两个 Fraction 比较的逻辑。


    bool operator > (const Fraction& other) const {
        return this->numerator * other.denominator > this->denominator * other.numerator;
    }

    bool operator <= (const Fraction& other) const {
        return this->numerator * other.denominator <= this->denominator * other.numerator;
    }

    bool operator >= (const Fraction& other) const {
        return this->numerator * other.denominator >= this->denominator * other.numerator;
    }

    // 注：其实应该再实现跟 double 比较 >  >=  <  <=  的。但这次就算了。相信你已经学会了。
    //
    // 注：对于 int 的，因为构造函数 Fraction(int other) 会自动将 int 转换成 Fraction，
    //    即使没有实现对 int 的运算符，也是可以自动转成两个 Fraction 相比较的。
    //
    //    但是单独实现针对 int other 的运算符重载函数也是有好处的：减少一次构造和析构，能提升性能（虽然暂时感知不到）


    Fraction operator + (const Fraction& other) const {
        Fraction x;
        x.denominator = this->denominator * other.denominator;
        x.numerator = this->numerator * other.denominator + this->denominator * other.numerator;
        x.simplify();
        return x;
    }

    Fraction operator + (const int other) const {
        Fraction x;
        x.denominator = this->denominator;
        x.numerator = this->numerator + other * this->denominator;
        x.simplify();
        return x;
    }

    Fraction& operator += (const Fraction& other) {
        // 注意看，+= 的返回是 Fraction&，而 + 的返回是 Fraction. 思考下为什么。
        this->numerator = this->numerator *other.denominator + this->denominator * other.numerator;
        this->denominator = this->denominator * other.denominator;
        this->simplify();
        return *this;
    }


    // 注：此处没有实现 operator + (const int other) 的重载。
    //    但你应该知道，编译器会自动将 int 转换成 Fraction，然后调用 operator + (const Fraction& other) 函数。
    //    （因为我们实现了 Fraction(int other) 构造函数）
    //    但是单独实现 operator += (int other) 也是有好处的：减少一次构造和析构，能提升性能（虽然暂时感知不到）


    const Fraction operator - (const Fraction& other) const {
        Fraction x;
        x.denominator = this->denominator * other.denominator;
        x.numerator = this->numerator * other.denominator - this->denominator * other.numerator;
        x.simplify();
        return x;
    }


    Fraction& operator -= (const Fraction& other) {
        this->numerator = this->numerator * other.denominator - this->denominator * other.numerator;
        this->denominator = this->denominator * other.denominator;
        this->simplify();
        return *this;
    }

    Fraction operator - () const {
        Fraction x;
        x.denominator = this->denominator;
        x.numerator = -1 * this->numerator;
        return x;
    }

    Fraction operator * (const Fraction& other) const {
        Fraction x;
        x.numerator = this->numerator * other.numerator;
        x.denominator =this->denominator * other.denominator;
        x.simplify();
        return x;
    }

    Fraction& operator *= (const Fraction& other) {
        this->denominator *= other.denominator;
        this->numerator *= other.numerator;
        return *this;
    }

    Fraction operator / (const Fraction& other) const {
        Fraction x;
        x.numerator = this->numerator * other.denominator;
        x.denominator = this->denominator * other.numerator;
        x.simplify();
        return x;
    }

    Fraction& operator /= (const Fraction& other) {
        this->numerator = this->numerator * other.denominator;
        this->denominator = this->denominator * other.numerator;
        return *this;
    }


    /**
     * Fraction a;
     * ++a;   <---- 此处
     *
     * 注意看：返回类型 带 引用。
     */
    Fraction& operator ++ () {
        this->numerator += this->denominator;
        return *this;
    }


    /**
     * Fraction a;
     * a++;   <---- 此处
     *
     * 参数 int 并不是真的参数，只是用来区分前置和后置的一个标记。
     * 注意看：返回类型 不带 引用。
     */
    Fraction operator ++ (int) {
        Fraction x;
        x.denominator = this->denominator;
        x.numerator = this->numerator;
        this->numerator += this->denominator;
        return x;
    }


    /**
     * Fraction a;
     * --a;   <---- 此处
     *
     * 注意看：返回类型 带 引用。
     */
    Fraction& operator -- () {
        this->numerator -= this->denominator;
        return *this;
    }

    /**
     * Fraction a;
     * a--;   <---- 此处
     *
     * 参数 int 并不是真的参数，只是用来区分前置和后置的一个标记。
     * 注意看：返回类型 不带 引用。
     */
    Fraction operator -- (int) {
        Fraction x = *this;
        this->numerator -= this->denominator;
        return x;
    }


    // 学了运算符重载，可以阅读一下 Fraction 是如何支持 cout << 的。
    friend ostream& operator << (ostream& os, const Fraction& f) {
        if (!f.valid()) {
            os << "<invalid>";
            return os;
        }

        if (f.denominator == 1)
            cout << f.numerator;
        else
            os << f.numerator << "/" << f.denominator;
        return os;
    }


    // 学会了 cout，现在试试 cin？
    // 注：我们规定输入格式为：分子 空格 分母
    // 即：若代码里是 Fraction a; cin >> a;
    //    则用户通过输入：1 2  来表示 1/2
    //    不考虑任何输入错误的情况。假设用户的输入格式是绝对正确的。但不保证出现分母为 0 的情况。
    friend istream& operator >> (istream& is, Fraction& f) {
        is>>f.numerator>>f.denominator;
        f.simplify();
        return is;
    }
};



// 下方代码提交时不要改动。但本地测试时，你可以把部分 if (1) 改成 if (0) 以跳过你不想要的测试。


static void printDivider() {
    cout << "--------------------" << endl;
}


static void printFraction(const Fraction f) {
    cout << f;
}


static const char* bool2str(bool b, const char* strTrue = "TRUE", const char* strFalse = "FALSE") {
    return b ? strTrue : strFalse;
}


// 如果你想仅测试已经写完的函数，让部分函数保留 TODO()，可以将第 13 行的 false 改成 true，这样 TODO() 就不会造成编译错误了。
// 然后，在 main 函数里将不想要的测试设成 if (0)

int main() {


    if (1) {
        cout << "测试构造函数" << endl;

        Fraction a {1, 2};
        Fraction b {2, 4};
        cout << "1. 分子分母应该分别是 1, 2。实际是：" << a.getNumerator() << ", " << a.getDenominator() << endl;
        cout << "2. 分子分母应该分别是 1, 2。实际是：" << b.getNumerator() << ", " << b.getDenominator() << endl;

        Fraction c {b};
        cout << "3. 分子分母应该分别是 1, 2。实际是：" << c.getNumerator() << ", " << c.getDenominator() << endl;


        Fraction d {10};
        cout << "4. 分子分母应该分别是 10, 1。实际是：" << d.getNumerator() << ", " << d.getDenominator() << endl;


        int e = 10;
        cout << "5. 分子分母应该分别是 10, 1。实际是：" << ((Fraction) e).getNumerator() << ", " << ((Fraction) e).getDenominator() << endl;

        cout << "6. 分数应该是 10。实际是：";
        printFraction(10);
        cout << endl;

        printDivider();
    }



    if (1) {
        cout << "测试 =" << endl;

        Fraction a {2, 3};
        Fraction b {4, 5};
        int c = 6;
        Fraction d {7, 8};
        b = a;
        d = c;

        cout << "1. 分子分母应该是 2, 3。实际是：" << b.getNumerator() << ", " << b.getDenominator() << endl;
        cout << "2. 分子分母应该是 6, 1。实际是：" << d.getNumerator() << ", " << d.getDenominator() << endl;

        Fraction e {2, 8};

        a = b = e;
        cout << "3. 分子分母应该是 1, 4。实际是：" << a.getNumerator() << ", " << a.getDenominator() << endl;
        cout << "4. 分子分母应该是 1, 4。实际是：" << b.getNumerator() << ", " << b.getDenominator() << endl;

        printDivider();
    }


    if (1) {
        cout << "测试 ==、!=" << endl;

        Fraction a {1, 5};
        Fraction b {2, 10};
        Fraction c {3, 10};
        Fraction d {3};

        cout << "1. 1/5 == 2/10       应该是 TRUE ，实际是：" << bool2str(a == b) << endl;
        cout << "2. 1/5 == 3/10       应该是 FALSE，实际是：" << bool2str(a == c) << endl;

        
        cout << "3. 3 == 3            应该是 TRUE ，实际是：" << bool2str(d == 3) << endl;
        cout << "4. 3 == 5            应该是 FALSE，实际是：" << bool2str(d == 5) << endl;
        cout << "5. 3 == 3            应该是 TRUE ，实际是：" << bool2str(3 == d) << endl;
        cout << "6. 5 == 3            应该是 FALSE，实际是：" << bool2str(5 == d) << endl;

        cout << "7. 3/10 == 0.3       应该是 TRUE ，实际是：" << bool2str(c == 0.3) << endl;
        cout << "8. 3/10 == 0.1 + 0.2 应该是 TRUE ，实际是：" << bool2str(c == 0.1 + 0.2) << endl;

        cout << "9. 0.3 == 3/10       应该是 TRUE ，实际是：" << bool2str(0.3 == c) << endl;
        cout << "10 0.1 + 0.2 == 3/10 应该是 TRUE ，实际是：" << bool2str(0.1 + 0.2 == c) << endl;

        cout << "11 1/5 != 2/10       应该是 FALSE，实际是：" << bool2str(a != b) << endl;
        cout << "12 1/5 != 3/10       应该是 TRUE ，实际是：" << bool2str(a != c) << endl;
        cout << "13 3/1 != 3          应该是 FALSE，实际是：" << bool2str(d != 3) << endl;
        cout << "14 3/1 != 4          应该是 TRUE ，实际是：" << bool2str(d != 4) << endl;
        // cout << "15 3 != 3/1          应该是 FALSE，实际是：" << bool2str(3 != d) << endl;
        // cout << "16 4 != 3/1          应该是 TRUE ，实际是：" << bool2str(4 != d) << endl;
        // 注意：上面这两行会报错。因为没有定义左 int 右 Fraction 的比较规则。


        printDivider();
    }


    if (1) {
        cout << "测试  <  <=  >  >=" << endl;

        Fraction a {1, 2};
        Fraction b {2, 4};
        Fraction c {3, 4};
        Fraction d {1, 4};
        Fraction e {3};
        int f = 3;
        int g = 4;
        int h = 2;

        cout << "1.  1/2 < 2/4       应该是 FALSE，实际是：" << bool2str(a < b) << endl;
        cout << "2.  1/2 < 3/4       应该是 TRUE ，实际是：" << bool2str(a < c) << endl;
        cout << "3.  1/2 < 1/4       应该是 FALSE，实际是：" << bool2str(a < d) << endl;

        cout << "4.  1/2 <= 2/4      应该是 TRUE ，实际是：" << bool2str(a <= b) << endl;
        cout << "5.  1/2 <= 3/4      应该是 TRUE ，实际是：" << bool2str(a <= c) << endl;
        cout << "6.  1/2 <= 1/4      应该是 FALSE，实际是：" << bool2str(a <= d) << endl;

        cout << "7.  1/2 > 2/4       应该是 FALSE，实际是：" << bool2str(a > b) << endl;
        cout << "8.  1/2 > 3/4       应该是 FALSE，实际是：" << bool2str(a > c) << endl;
        cout << "9.  1/2 > 1/4       应该是 TRUE ，实际是：" << bool2str(a > d) << endl;

        cout << "10. 1/2 >= 2/4      应该是 TRUE ，实际是：" << bool2str(a >= b) << endl;
        cout << "11. 1/2 >= 3/4      应该是 FALSE，实际是：" << bool2str(a >= c) << endl;
        cout << "12. 1/2 >= 1/4      应该是 TRUE ，实际是：" << bool2str(a >= d) << endl;

        cout << "13. 3 < 3/1         应该是 FALSE，实际是：" << bool2str(f < e) << endl;
        cout << "14. 2 < 3/1         应该是 TRUE ，实际是：" << bool2str(h < e) << endl;
        // 上面这两行没报错。因为 3 和 2 自动通过构造函数 Fraction(int n) 转换为 Fraction 类型。

        cout << "15. 1/4 > 2         应该是 FALSE，实际是：" << bool2str(d > h) << endl;


        // 此处测试覆盖不够完整。但 gty 懒得写了。问题不大，相信你的代码是正确的  ( * ^ * )

        printDivider();
    }


    if (1) {
        cout << "测试 +  += " << endl;

        Fraction a {1, 2};
        Fraction b {2, 5};
        Fraction c = a + b;

        cout << "1. 算式应该是 1/2 + 2/5 = 9/10" << endl;
        cout << "       实际是 " << a << " + " << b << " = " << c << endl;

        Fraction d {1, 20};
        Fraction e {3, 40};
        Fraction f = d + e;

        cout << "2. 算式应该是 1/20 + 3/40 = 1/8" << endl;
        cout << "       实际是 " << d << " + " << e << " = " << f << endl;

        d += 1;
        cout << "3. 分数应该是 21/20，实际是：" << d << endl;

        a += b;
        cout << "4. 分数应该是 9/10，实际是：" << a << endl;

        // 此处测试用例覆盖不完整。

        printDivider();
    }


    if (1) {
        cout << "测试  -   -=" << endl;
        cout << "  懒得测了。相信你的代码是正确的   ( * ^ * )" << endl;
        printDivider();
    }


    if (1) {
        cout << "测试  *  *=" << endl;
        cout << "  懒得测了。相信你的代码是正确的   ( * ^ * )" << endl;
        printDivider();
    }


    if (1) {
        cout << "测试   /   /=" << endl;
        cout << "  懒得测了。相信你的代码是正确的   ( * ^ * )" << endl;
        printDivider();
    }


    if (1) {
        cout << "测试前置++（++a）" << endl;

        Fraction a {1, 3};
        Fraction b = ++a;
        Fraction c = ++a;

        cout << "1. 分数应该是 7/3，实际是：" << a << endl;
        cout << "2. 分数应该是 4/3，实际是：" << b << endl;
        cout << "3. 分数应该是 7/3，实际是：" << c << endl;
        
        printDivider();
    }


    if (1) {
        cout << "测试后置++（a++）" << endl;

        Fraction a {1, 3};
        Fraction b = a++;
        Fraction c = a++;

        cout << "1. 分数应该是 7/3，实际是：" << a << endl;
        cout << "2. 分数应该是 1/3，实际是：" << b << endl;
        cout << "3. 分数应该是 4/3，实际是：" << c << endl;

        printDivider();
    }

    if (1) {
        cout << "测试前置--（--a）" << endl;

        Fraction a {13, 2};
        Fraction b = --a;
        Fraction c = --a;

        cout << "1. 分数应该是  9/2，实际是：" << a << endl;
        cout << "2. 分数应该是 11/2，实际是：" << b << endl;
        cout << "3. 分数应该是  9/2，实际是：" << c << endl;

        printDivider();
    }


    if (1) {
        cout << "测试后置--（a--）" << endl;

        Fraction a {11, 2};
        Fraction b = a--;
        Fraction c = a--;

        cout << "1. 分数应该是  7/2，实际是：" << a << endl;
        cout << "2. 分数应该是 11/2，实际是：" << b << endl;
        cout << "3. 分数应该是  9/2，实际是：" << c << endl;

        printDivider();
    }



    if (1) {
        cout << "测试 cin >> Fraction" << endl;
        cout << "  注：此处用一个字符串流模拟 cin 输入" << endl;

        stringstream ss;
        ss << "2 4 1 0";

        Fraction a;
        Fraction b {3, 4};

        ss >> a;
        cout << "1. 分数应该是 1/2，    实际是：" << a << endl;

        ss >> a;
        cout << "2. 分数应该是 invalid，实际是：" << a << endl;

        printDivider();
    }

    cout << "测试完成。期末加油～～ **(^o^)/ **" << endl;

    return 0;
}
