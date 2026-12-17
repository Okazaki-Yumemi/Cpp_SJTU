// CS2635 刘培锐 525714910036

// !!!!!!!!!!!!!!!!!!!!
// 任务从第 133 行开始看。
// !!!!!!!!!!!!!!!!!!!!


#include <iostream>
#include <cstring>
// 不允许添加其他头文件。
// 不允许使用 vector 等 STL 容器。
using namespace std;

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

// 如果你想仅测试已经写完的函数，让部分函数保留 TODO()，可以将第 16 行的 false 改成 true，这样 TODO() 就不会造成编译错误了。
// 然后，在 main 函数里将不想要的测试设成 if (0)

class ArrayList {
protected:
    int* _data;
    int _capacity;  // data 数组最大能存放多少数据
    int _size;      // data 数组现在存放了多少数据


    
    void expand() {  // 如有需要，允许修改此函数，包括函数名、参数、实现。
        int newCap = _capacity * 3 / 2;
        int* newData = new int[newCap];
        if (newData == nullptr) {
            cout << "Error: Memory allocation failed" << endl;
            exit(-1);
        }

        for (int i = 0; i < _size; i++) {
            newData[i] = _data[i];
        }
        delete[] _data;
        _data = newData;
        _capacity = newCap;
    }


public:
    ArrayList() : _capacity(4), _size(0) {

        /*
        
            注：
            
            ArrayList() : _capacity(4), _size(0) {
                ...
            }

            相当于：

            ArrayList() {
                _capacity = 4;
                _size = 0;
                ...
            }
        */

        _data = new int[_capacity];
        if (_data == nullptr) {
            cout << "Error: Memory allocation failed" << endl;
            exit(-1);
        }
    }


    /**
     * 构造函数，但是预留指定大小的空间。
     */
    ArrayList(int capacity) : _capacity(capacity), _size(0) {
        _data = new int[_capacity];
        if (_data == nullptr) {
            cout << "Error: Memory allocation failed" << endl;
            exit(-1);
        }
    }


    /**
     * 拷贝构造函数。
     * 新申请一个数组，将 other 数组的数据拷贝到新数组中。
     * 新数组容量无所谓，足够放下 other 数组的数据即可。但不要太浪费。
     */
    ArrayList(const ArrayList& other) {
        this->_capacity = other.capacity();
        this->_size = other.size();
        this->_data = new int[this->_capacity];

        for(int i = 0 ; i < this->_size; i++){
            this->_data[i] = other._data[i];
        }
    }


    /**
     * 拷贝构造函数。
     * 新申请一个数组，将 data 数组的数据拷贝到新数组中。
     * 新数组容量无所谓，足够放下 data 数组的数据即可。但不要太浪费。
     * 由于单独看 data，不知道其长度，所以需要 size 参数。
     */
    ArrayList(const int* data, int size) {
        this->_capacity = size;
        this->_size = size;
        this->_data = new int [size];

        for(int i = 0; i < size ; i++){
            this->_data[i] = data[i];
        }
    }


    virtual ~ArrayList() {
        // 析构函数无脑加 virtual 就是了。
        // 具体原理可以看《2025.12.03 类、继承、虚函数（第12周）》里的某题。
        // 没想懂可以问助教。
        delete [] _data;
    }



    void append(int x) {
        if (_size >= _capacity) {
            expand();
        }
        _data[_size++] = x;
    }


    int size() const {  // 注：这个 const 表示 const ArrayList a 也能调用此函数。
        return _size;
    }

    
    int capacity() const {  // 注：这个 const 表示 const ArrayList a 也能调用此函数。
        return _capacity;
    }


    int get(int index) {
        return _data[index];
    }


    void clear() {
        _size = 0;
    }


    /**
     * 重载 = 运算符。
     * 将 other 数组的数据拷贝到当前数组中。
     * 如果本数组本来就有内容，应清空（size设为0就行）
     *
     * 返回值：return *this;
     */
    ArrayList& operator=(const ArrayList& other) {
        if (this == &other)
            return *this;

        int* temp = new int[other._capacity];

        for (int i = 0; i < other._size; i++)
            temp[i] = other._data[i];

        delete[] _data;

        _data = temp;
        _size = other._size;
        _capacity = other._capacity;

        return *this;
    }


    /**
     * 使用 += 来新存入一个整数。
     *
     * 例如：ArrayList a 的数据为 1 2 3
            则 a += 4 后，a 的数据为 1 2 3 4
     *
     * 返回值：return *this;
     */
    ArrayList& operator += (int x) {
        if(this->capacity() == this->size()){
            this->expand();
        }

        this->_data[this->_size++] = x;
        return *this;
    }


    /**
     * 把 other 的数据追加到当前数组。 
     *
     * 例如 ArrayList a 的数据为 1 2 3
            ArrayList b 的数据为 4 5 6
            则 a += b 后，a 的数据为 1 2 3 4 5 6
     */
    ArrayList& operator += (const ArrayList& other) {
        if(&other == this ){
            int* tmp = new int[this->_size];
            for(int i = 0; i < this->_size; i++){
                tmp[i] = this->_data[i];
            }
            int n = this->_size;
            for(int i = 0 ; i < n; i++){
                (*this) += tmp[i];
            }
            delete[] tmp;
            return *this;
        }
        for(int i = 0; i < other.size() ; i++){
            int x = other._data[i];
            (*this) += x;
        }
        return *this;
    }


    /**
     * 判断两个 ArrayList 是否相等。我们认为，“相等”指 size 完全一样且数据完全一样。不用管 capacity 是否有差异。 
     */
    bool operator == (const ArrayList& other) const {  // 注：这个 const 表示 const ArrayList a 也能调用此函数。
        if(this->_size != other._size) return false;
        for(int i = 0; i < this->_size ; i++){
            if(this->_data[i] != other._data[i]) return false;
        }
        return true;
    }

    bool operator != (const ArrayList& other) const { 
        return !((*this) == other);
    };


    int& operator [] (int index) {
        return _data[index];
    }

    int operator [] (int index) const {
        // 本函数和上面函数的区别：const ArrayList a 在使用 a[1] 时，会执行本函数。
        //                           ArrayList b 在使用 b[1] 时，会执行上面的函数。
        
        // 如果某函数只定义了后面不带 const 的版本，那么 const ArrayList a 将无法调用该函数；
        // 如果某函数只定义了后面带 const 的，那么 ArrayList a 也会调用带 const 的版本。
        // 如果两种都定义了，那么const ArrayList a 调用带 const 的，ArrayList a 调用不带 const 的

        // 观察返回值（一个是 int&，一个是 int）差异，思考这两个函数的区别和意义。

        return _data[index];
    }
};



// 下方代码提交时不要改动。但本地测试时，你可以把部分 if (1) 改成 if (0) 以跳过你不想要的测试。


static void checkWaste(const ArrayList& arr) {
    if (arr.capacity() <= 32)
        return;

    if (arr.capacity() > arr.size() * 3) {
        cout << "[注意] 数组容量为 " << arr.capacity() << "，超出3倍于实际存放数据量 " << arr.size() << endl;
        cout << "       严重资源浪费！！" << endl;
        exit(-1);
    }
}


static void printDivider() {
    cout << "--------------------" << endl;
}


// 如果你想仅测试已经写完的函数，让部分函数保留 TODO()，可以将第 16 行的 false 改成 true，这样 TODO() 就不会造成编译错误了。
// 然后，在 main 函数里将不想要的测试设成 if (0)
int main() {
    
    if (1) {
        cout << "测试构造函数、append、get" << endl;

        ArrayList a;
        for (int i = 0; i < 5; i++) {
            a.append(i);
        }

        cout << "1. a.size() 应该是 5，实际是：" << a.size() << endl;
        cout << "2. a.get(2) 应该是 2，实际是：" << a.get(2) << endl;

        ArrayList b {a};

        cout << "3. b.size() 应该是 5，实际是：" << b.size() << endl;
        cout << "4. b.get(2) 应该是 2，实际是：" << b.get(2) << endl;

        int data[] = {0, 1, 2, 3, 4}; 
        int dataLen = sizeof(data) / sizeof(data[0]);
        ArrayList c {data, dataLen};

        cout << "5. c.size() 应该是 5，实际是：" << c.size() << endl;
        cout << "6. c.get(2) 应该是 2，实际是：" << c.get(2) << endl;
    
        printDivider();
    }

    if (1) {
        cout << "测试运算符 +=" << endl;
        ArrayList a;
        for (int i = 0; i < 5; i++) {
            a.append(i);
        }

        cout << "1. a.size()  应该是 5， 实际是：" << a.size() << endl;
        cout << "2. a.get(2)  应该是 2， 实际是：" << a.get(2) << endl;

        ArrayList b;
        for (int i = 5; i < 10; i++) {
            b += i;
        }
        a += b;

        cout << "3. a.size()  应该是 10，实际是：" << a.size() << endl;
        cout << "4. a.get(7)  应该是 7 ，实际是：" << a.get(7) << endl;

        (a += 10) += 11;

        cout << "5. a.size()  应该是 12，实际是：" << a.size() << endl;
        cout << "6. a.get(11) 应该是 11，实际是：" << a.get(11) << endl;

        a += a;

        cout << "7. a.size()  应该是 24，实际是：" << a.size() << endl;
        cout << "8. a.get(20) 应该是 8 ，实际是：" << a.get(20) << endl;

        a += a;
        checkWaste(a);  // 看看你有没有浪费资源，即申请了远大于需要容量的数组。
        a += a;
        checkWaste(a);
        a += a;
        checkWaste(a);
        a += a;
        checkWaste(a);
        a += a;
        checkWaste(a);
        cout << "9. a.size()  应该是768，实际是：" << a.size() << endl;

        printDivider();
    }


    if (1) {
        cout << "测试运算符 ==" << endl;

        ArrayList a, b;
        for (int i = 0; i < 20; i++) {
            a += i;
            b += i;
        }

        cout << "1. a == b 应该是 TRUE ，实际是：" << (a == b ? "TRUE" : "FALSE") << endl;

        a[3] = 10;
        cout << "2. a == b 应该是 FALSE，实际是：" << (a == b ? "TRUE" : "FALSE") << endl;

        a[3] = 3;
        a += 10;
        cout << "3. a == b 应该是 FALSE，实际是：" << (a == b ? "TRUE" : "FALSE") << endl;

        printDivider();
    }


    if (1) {
        cout << "测试运算符 =" << endl;

        ArrayList a, b;
        for (int i = 0; i < 20; i++) {
            a += i;
            b += 2 * i;
            b += 3 * i;
        }

        a = b;
        cout << "1. a.size() 应该是 40，实际是：" << a.size() << endl;
        cout << "2. a[35]    应该是 51，实际是：" << a[35] << endl;

        a = a;
        cout << "3. a.size() 应该是 40，实际是：" << a.size() << endl;
        cout << "4. a[35]    应该是 51，实际是：" << a[35] << endl;

        (a = b) += 96;

        cout << "5. a.size() 应该是 41，实际是：" << a.size() << endl;
        cout << "6. a[40]    应该是 96，实际是：" << a[40] << endl;

        b = a = b = a = a = b = a;

        printDivider();
    }


    return 0;
}
