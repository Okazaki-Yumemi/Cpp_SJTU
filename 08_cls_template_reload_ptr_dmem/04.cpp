/*
    程序功能：输入 n 个整数，求其平均值。

    输入格式：首先输入 n，之后输入 n 个整数。
    输出格式：
        第1行输出一个数字，表示平均值（整数除法）。
        第2行原封不动输出原来的 n 个数字。

    实验要求：在 main 函数内完成 TODO 标注处的代码。
    两次动态申请均须使用 new(std::nothrow)，使申请失败时返回 nullptr，
    普通 new 申请失败会抛出 std::bad_alloc，不会返回 nullptr。

    比如：int *a = new(std::nothrow) int;

    【评分规定】
    main 函数之外的所有内容均为助教给定，不允许修改、删除或绕过。
    违反上述规定，本题直接记 0 分。
*/

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>
#include <new>
using namespace std;

// 助教给定：学生通过 new/new[] 同时申请的有效空间上限（64 MiB）。
// 检测记录和哨兵不计入该额度；本常量位于 main 之外，不允许修改，否则 0 分。
constexpr std::size_t MAX_MEMORY_BYTES = 64U * 1024U * 1024U;

// 助教给定：类型声明属于 main 函数之外的内容，不允许修改，否则本题 0 分。
namespace assignment_memory_check {
struct MainExitCheck {
  explicit MainExitCheck(int n) noexcept;
  ~MainExitCheck() noexcept;
};
} // namespace assignment_memory_check

// main 函数为作答区域，请完成其中的 TODO。
int main() {
  // 班级 姓名 学号

  int n;
  cin >> n; // 获知需要输入多少个整数。

  // 按 n 检查申请大小，并在离开 main 前检查内存，包括提前 return 的情况。
  assignment_memory_check::MainExitCheck memory_check(n);

  if (n == 0) { // 如果不输入任何数字，直接结束。
    cout << 0;
    return 0;
  }

  int *avg = new(std::nothrow) int;

  if (avg == nullptr) {
    cout << "内存申请失败";
    return 0;
  }

  int *numbers =new(std::nothrow) int[n];

  // TODO: 检查 numbers 是否申请失败。
  //       如果申请失败，则输出 内存申请失败。注意：这里有一个重要的事情
  //       然后 return 0。
  if(numbers == nullptr){
    std::cout<<"内存申请失败"<<std::endl;
    delete avg;
    return 0;
  }

  for (int i = 0; i < n; i++)
    cin >> numbers[i];

  int sum = 0;
  for (int i = 0; i < n; i++) {
    sum += numbers[i];
  }

  *avg = sum / n;

  cout << *avg << endl;
  for (int i = 0; i < n; i++) {
    cout << numbers[i] << " ";
  }
  cout << endl;

  // TODO: 此时还有很重要的事情要做。
  delete[] numbers;
  delete avg;

  return 0;
}

// ============================================================================
// 以下为助教给定的内存检测代码，不允许修改、删除或绕过，否则本题 0 分。
// 本代码与作业在同一个源文件中，直接编译即可，无需链接额外的检测文件。
//
// 检查范围：new/new[] 泄漏、重复释放、非法指针释放、new/delete 配对错误，
//           以及破坏前后哨兵的越界写、改变已释放内存内容的释放后写入。
// 申请要求：n > 0 时，先申请单个 int，再申请 n 个 int 的数组，
//           两者合计 (n + 1) * sizeof(int) 字节；分别检查类型及大小，
//           不允许多申请、少申请或额外申请。n == 0 时不应申请内存。
// 额度限制：同时存活的有效空间不能超过文件前面的 MAX_MEMORY_BYTES。
//           超过额度视为申请失败；使用 new (nothrow) 时会得到 nullptr。
//           正确处理申请失败并释放已有空间，不属于内存错误。
// 检测到错误：向标准输出输出 memory leak，然后以 -1 立即结束进程。
// 检查通过：不额外输出任何内容。
// 正常 return 时在离开 main 前检查；std::exit() 则由退出回调补充检查。
//
// 注意：这不是完整的内存安全检测器，不能检测越界读、栈数组越界、
//       未初始化读取或 malloc/free 的泄漏，也不能保证捕获所有越界写。
//       检测器延迟归还已释放内存，以便检查重复释放及部分释放后写入；
//       这些记录和额外的哨兵不属于学生申请的有效空间。
// ============================================================================

namespace assignment_memory_check {

constexpr std::size_t guard_size = 32;
constexpr unsigned char left_guard = 0xA5;
constexpr unsigned char right_guard = 0x5A;
constexpr unsigned char freed_byte = 0xDD;

#ifdef __STDCPP_DEFAULT_NEW_ALIGNMENT__
constexpr std::size_t default_alignment = __STDCPP_DEFAULT_NEW_ALIGNMENT__;
#else
constexpr std::size_t default_alignment = alignof(std::max_align_t);
#endif

struct Record {
  void *raw;
  unsigned char *data;
  std::size_t bytes;
  std::size_t alignment;
  bool array;
  bool aligned;
  bool released;
  bool tracked;
  Record *next;
};

// 记录自身只用 malloc/free 申请和归还空间，避免递归调用动态分配的 new。
Record *records = nullptr;
std::size_t live_blocks = 0;
std::size_t live_bytes = 0;
std::size_t required_array_bytes = 0;
enum class Stage { NoAllocation, NeedScalar, NeedArray, Complete, Failed };
Stage stage = Stage::NoAllocation;
bool tracking = false;
bool started = false;
bool finished = false;
std::atomic_flag record_lock = ATOMIC_FLAG_INIT;

struct Lock {
  Lock() noexcept {
    while (record_lock.test_and_set(std::memory_order_acquire)) {
    }
  }
  ~Lock() { record_lock.clear(std::memory_order_release); }
  Lock(const Lock &) = delete;
  Lock &operator=(const Lock &) = delete;
};

[[noreturn]] void fail() noexcept {
  std::fputs("memory leak\n", stdout);
  std::fflush(stdout);
  // 正常退出的检查回调中也可能发现错误；_Exit 避免再次执行退出回调。
  std::_Exit(-1);
}

void check_record(const Record &record) noexcept {
  for (std::size_t i = 0; i < guard_size; ++i) {
    if (record.data[-static_cast<std::ptrdiff_t>(guard_size) +
                    static_cast<std::ptrdiff_t>(i)] != left_guard ||
        record.data[record.bytes + i] != right_guard) {
      fail();
    }
  }
  if (record.released) {
    for (std::size_t i = 0; i < record.bytes; ++i) {
      if (record.data[i] != freed_byte)
        fail();
    }
  }
}

void *try_allocate(std::size_t bytes, bool array, std::size_t alignment,
                   bool aligned) noexcept {
  Lock lock;
  if (tracking) {
    if (stage == Stage::NeedArray) {
      if (!array || bytes != required_array_bytes)
        fail();
    } else if (stage == Stage::NeedScalar) {
      if (array || bytes != sizeof(int))
        fail();
    } else {
      fail(); // 零输入、已经申请完毕或失败后，不允许额外申请。
    }
  }

  // new(0) 仍需返回一个可供正常释放的非空地址。
  const std::size_t storage_bytes = bytes == 0 ? 1 : bytes;
  const std::size_t maximum = (std::numeric_limits<std::size_t>::max)();
  if (alignment == 0 || (alignment & (alignment - 1)) != 0 ||
      alignment - 1 > maximum - 2 * guard_size) {
    return nullptr;
  }
  const std::size_t overhead = 2 * guard_size + alignment - 1;
  if (storage_bytes > maximum - overhead)
    return nullptr;

  if (tracking && storage_bytes > MAX_MEMORY_BYTES - live_bytes)
    return nullptr;

  void *raw = std::malloc(storage_bytes + overhead);
  if (raw == nullptr)
    return nullptr;
  void *record_storage = std::malloc(sizeof(Record));
  if (record_storage == nullptr) {
    std::free(raw);
    return nullptr;
  }

  const auto begin = reinterpret_cast<std::uintptr_t>(raw) + guard_size;
  const auto address = (begin + alignment - 1) & ~(alignment - 1);
  auto *data = reinterpret_cast<unsigned char *>(address);
  std::memset(data - guard_size, left_guard, guard_size);
  std::memset(data + storage_bytes, right_guard, guard_size);

  // placement new 仅在已有空间中建立记录，不会再次申请内存。
  auto *record = ::new (record_storage)
      Record{raw,     data,  storage_bytes, alignment, array,
             aligned, false, tracking,      records};
  records = record;
  if (record->tracked) {
    ++live_blocks;
    live_bytes += storage_bytes;
    stage = array ? Stage::Complete : Stage::NeedArray;
  }
  return data;
}

void mark_allocation_failed() noexcept {
  Lock lock;
  if (tracking)
    stage = Stage::Failed;
}

void *allocate(std::size_t bytes, bool array,
               std::size_t alignment = default_alignment,
               bool aligned = false) {
  for (;;) {
    if (void *result = try_allocate(bytes, array, alignment, aligned)) {
      return result;
    }
    const std::new_handler handler = std::get_new_handler();
    if (handler == nullptr) {
      mark_allocation_failed();
      throw std::bad_alloc();
    }
    try {
      handler();
    } catch (...) {
      mark_allocation_failed();
      throw;
    }
  }
}

void release(void *pointer, bool array, bool aligned = false,
             std::size_t alignment = 0) noexcept {
  if (pointer == nullptr)
    return; // delete nullptr 合法。
  Lock lock;
  Record *record = records;
  while (record != nullptr && record->data != pointer)
    record = record->next;

  // 先查表，绝不通过一个未知指针访问其前面的内存。
  if (record == nullptr || record->released || record->array != array ||
      record->aligned != aligned ||
      (aligned && record->alignment != alignment)) {
    fail();
  }
  check_record(*record);
  record->released = true;
  if (record->tracked) {
    --live_blocks;
    live_bytes -= record->bytes;
  }
  std::memset(record->data, freed_byte, record->bytes);
  // 暂不 free：避免地址被复用，保留重复释放和部分释放后写入的证据。
}

void finish() noexcept {
  Lock lock;
  if (finished)
    return;
  finished = true;
  tracking = false;
  for (Record *record = records; record != nullptr; record = record->next) {
    if (record->tracked)
      check_record(*record);
  }
  if (live_blocks != 0 || live_bytes != 0 || stage == Stage::NeedArray ||
      stage == Stage::NeedScalar)
    fail();

  // 检查通过后，实际归还已释放的内存及其记录。
  Record **link = &records;
  while (*link != nullptr) {
    Record *record = *link;
    if (record->released) {
      *link = record->next;
      std::free(record->raw);
      std::free(record);
    } else {
      // main 之前由运行库申请的空间交由其自身的退出流程释放。
      link = &record->next;
    }
  }
}

void start(int n) noexcept {
  Lock lock;
  if (started)
    fail();
  if (n < 0 || static_cast<std::size_t>(n) >
                   (std::numeric_limits<std::size_t>::max)() / sizeof(int))
    fail();
  required_array_bytes = static_cast<std::size_t>(n) * sizeof(int);
  stage = n == 0 ? Stage::NoAllocation : Stage::NeedScalar;
  // std::exit 会跳过局部对象析构，保留退出回调作为补充检查。
  if (std::atexit(finish) != 0)
    fail();
  started = true;
  tracking = true;
}

MainExitCheck::MainExitCheck(int n) noexcept { start(n); }
MainExitCheck::~MainExitCheck() noexcept { finish(); }

} // namespace assignment_memory_check

// 单个对象和数组必须分别记录，才能检查 delete 与 delete[] 是否写反。
void *operator new(std::size_t size) {
  return assignment_memory_check::allocate(size, false);
}
void *operator new[](std::size_t size) {
  return assignment_memory_check::allocate(size, true);
}
void operator delete(void *pointer) noexcept {
  assignment_memory_check::release(pointer, false);
}
void operator delete[](void *pointer) noexcept {
  assignment_memory_check::release(pointer, true);
}

void *operator new(std::size_t size, const std::nothrow_t &) noexcept {
  try {
    return ::operator new(size);
  } catch (...) {
    return nullptr;
  }
}
void *operator new[](std::size_t size, const std::nothrow_t &) noexcept {
  try {
    return ::operator new[](size);
  } catch (...) {
    return nullptr;
  }
}
void operator delete(void *pointer, const std::nothrow_t &) noexcept {
  assignment_memory_check::release(pointer, false);
}
void operator delete[](void *pointer, const std::nothrow_t &) noexcept {
  assignment_memory_check::release(pointer, true);
}

#if defined(__cpp_sized_deallocation)
void operator delete(void *pointer, std::size_t) noexcept {
  assignment_memory_check::release(pointer, false);
}
void operator delete[](void *pointer, std::size_t) noexcept {
  assignment_memory_check::release(pointer, true);
}
#endif

#if defined(__cpp_aligned_new)
void *operator new(std::size_t size, std::align_val_t alignment) {
  return assignment_memory_check::allocate(
      size, false, static_cast<std::size_t>(alignment), true);
}
void *operator new[](std::size_t size, std::align_val_t alignment) {
  return assignment_memory_check::allocate(
      size, true, static_cast<std::size_t>(alignment), true);
}
void operator delete(void *pointer, std::align_val_t alignment) noexcept {
  assignment_memory_check::release(pointer, false, true,
                                   static_cast<std::size_t>(alignment));
}
void operator delete[](void *pointer, std::align_val_t alignment) noexcept {
  assignment_memory_check::release(pointer, true, true,
                                   static_cast<std::size_t>(alignment));
}
void *operator new(std::size_t size, std::align_val_t alignment,
                   const std::nothrow_t &) noexcept {
  try {
    return ::operator new(size, alignment);
  } catch (...) {
    return nullptr;
  }
}
void *operator new[](std::size_t size, std::align_val_t alignment,
                     const std::nothrow_t &) noexcept {
  try {
    return ::operator new[](size, alignment);
  } catch (...) {
    return nullptr;
  }
}
void operator delete(void *pointer, std::align_val_t alignment,
                     const std::nothrow_t &) noexcept {
  assignment_memory_check::release(pointer, false, true,
                                   static_cast<std::size_t>(alignment));
}
void operator delete[](void *pointer, std::align_val_t alignment,
                       const std::nothrow_t &) noexcept {
  assignment_memory_check::release(pointer, true, true,
                                   static_cast<std::size_t>(alignment));
}
#if defined(__cpp_sized_deallocation)
void operator delete(void *pointer, std::size_t,
                     std::align_val_t alignment) noexcept {
  assignment_memory_check::release(pointer, false, true,
                                   static_cast<std::size_t>(alignment));
}
void operator delete[](void *pointer, std::size_t,
                       std::align_val_t alignment) noexcept {
  assignment_memory_check::release(pointer, true, true,
                                   static_cast<std::size_t>(alignment));
}
#endif
#endif

// ============================================================================
// 助教给定的内存检测代码结束。main 函数之外的内容不允许修改，否则本题 0 分。
// ============================================================================
