#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;


/** \class wl_list
 *
 * \brief Doubly-linked list
 *
 * On its own, an instance of `struct wl_list` represents the sentinel head of
 * a doubly-linked list, and must be initialized using wl_list_init().
 * When empty, the list head's `next` and `prev` members point to the list head
 * itself, otherwise `next` references the first element in the list, and `prev`
 * refers to the last element in the list.
 *
 * Use the `struct wl_list` type to represent both the list head and the links
 * between elements within the list. Use wl_list_empty() to determine if the
 * list is empty in O(1).
 *
 * All elements in the list must be of the same type. The element type must have
 * a `struct wl_list` member, often named `link` by convention. Prior to
 * insertion, there is no need to initialize an element's `link` - invoking
 * wl_list_init() on an individual list element's `struct wl_list` member is
 * unnecessary if the very next operation is wl_list_insert(). However, a
 * common idiom is to initialize an element's `link` prior to removal - ensure
 * safety by invoking wl_list_init() before wl_list_remove().
 *
 * Consider a list reference `struct wl_list foo_list`, an element type as
 * `struct element`, and an element's link member as `struct wl_list link`.
 *
 * The following code initializes a list and adds three elements to it.
 *
 * \code
 * struct wl_list foo_list;
 *
 * struct element {
 *         int foo;
 *         struct wl_list link;
 * };
 * struct element e1, e2, e3;
 *
 * wl_list_init(&foo_list);
 * wl_list_insert(&foo_list, &e1.link);   // e1 is the first element
 * wl_list_insert(&foo_list, &e2.link);   // e2 is now the first element
 * wl_list_insert(&e2.link, &e3.link); // insert e3 after e2
 * \endcode
 *
 * The list now looks like <em>[e2, e3, e1]</em>.
 *
 * The `wl_list` API provides some iterator macros. For example, to iterate
 * a list in ascending order:
 *
 * \code
 * struct element *e;
 * wl_list_for_each(e, foo_list, link) {
 *         do_something_with_element(e);
 * }
 * \endcode
 *
 * See the documentation of each iterator for details.
 * \sa http://git.kernel.org/cgit/linux/kernel/git/torvalds/linux.git/tree/include/linux/list.h
 */
struct wl_list {
    /** Previous list element */
    struct wl_list *prev;
    /** Next list element */
    struct wl_list *next;
};


void wl_list_init(struct wl_list *list)
{
    list->prev = list;
    list->next = list;
}


void wl_list_insert(struct wl_list *list, struct wl_list *elm)
{
    elm->prev = list;
    elm->next = list->next;
    list->next = elm;
    elm->next->prev = elm;
}


void wl_list_remove(struct wl_list *elm)
{
    elm->prev->next = elm->next;
    elm->next->prev = elm->prev;
    elm->next = NULL;
    elm->prev = NULL;
}


int wl_list_length(const struct wl_list *list)
{
    struct wl_list *e;
    int count;

    count = 0;
    e = list->next;
    while (e != list) {
        e = e->next;
        count++;
    }

    return count;
}


int wl_list_empty(const struct wl_list *list)
{
    return list->next == list;
}


void wl_list_insert_list(struct wl_list *list, struct wl_list *other)
{
    if (wl_list_empty(other))
        return;

    other->next->prev = list;
    other->prev->next = list->next;
    list->next->prev = other->prev;
    list->next = other->next;
}


#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
#define WL_TYPEOF(expr) typeof(expr)
#else
#define WL_TYPEOF(expr) __typeof__(expr)
#endif


#define wl_container_of(ptr, sample, member)				\
	(WL_TYPEOF(sample))((char *)(ptr) -				\
			     offsetof(WL_TYPEOF(*sample), member))

/**
 * Iterates over a list.
 *
 * This macro expresses a for-each iterator for wl_list. Given a list and
 * wl_list link member name (often named `link` by convention), this macro
 * assigns each element in the list to \p pos, which can then be referenced in
 * a trailing code block. For example, given a wl_list of `struct message`
 * elements:
 *
 * \code
 * struct message {
 *         char *contents;
 *         wl_list link;
 * };
 *
 * struct wl_list *message_list;
 * // Assume message_list now "contains" many messages
 *
 * struct message *m;
 * wl_list_for_each(m, message_list, link) {
 *         do_something_with_message(m);
 * }
 * \endcode
 *
 * \param pos Cursor that each list element will be assigned to
 * \param head Head of the list to iterate over
 * \param member Name of the link member within the element struct
 *
 * \relates wl_list
 */
#define wl_list_for_each(pos, head, member)				\
	for (pos = wl_container_of((head)->next, pos, member);	\
	     &pos->member != (head);					\
	     pos = wl_container_of(pos->member.next, pos, member))



// 本行以上是 wl_list 的原始代码。
// ----------------------------------------------
// 本行以下是我们使用 wl_list 实现交大教室管理的栗子。


struct Room {
    char name[32];
    int capacity;
    wl_list node;  // Building.rooms
};


struct Building {
    char name[32];
    wl_list rooms;  // element type: Room
    wl_list node;  // School.buildings
};


struct School {
    char name[32];
    wl_list buildings;  // element type: Building
};


void addRoom(Building* b, const char* name, int capacity) {
    Room* r = new Room;
    if (!r)
        exit(1);

    r->capacity = capacity;
    strcpy(r->name, name);
    wl_list_insert(&b->rooms, &r->node);
}


void addBuildings(School& school) {
    // 东上院
    Building* b = new Building;
    if (!b)
        exit(1);
    wl_list_init(&b->rooms);
    strcpy(b->name, "东上院");

    addRoom(b, "一层101", 100);
    addRoom(b, "一层102", 120);
    addRoom(b, "一层103", 30);
    addRoom(b, "一层104", 10);
    addRoom(b, "一层105", 10);
    addRoom(b, "一层106", 500);

    wl_list_insert(&school.buildings, &b->node);

    
    // 东中院
    b = new Building;
    if (!b)
        exit(1);
    wl_list_init(&b->rooms);
    strcpy(b->name, "东中院");
    
    addRoom(b, "一层101", 120);
    addRoom(b, "一层102", 195);
    addRoom(b, "一层103", 80);
    addRoom(b, "二层201", 33);
    addRoom(b, "一层202", 16);
    addRoom(b, "一层203", 5);

    wl_list_insert(&school.buildings, &b->node);


    // 徐汇新上院
    b = new Building;
    if (!b)
        exit(1);
    wl_list_init(&b->rooms);
    strcpy(b->name, "徐汇新上院");
    
    addRoom(b, "一层101", 50);
    addRoom(b, "一层102", 300);
    addRoom(b, "二层201", 81);
    addRoom(b, "二层202", 98);
    addRoom(b, "三层301", 23);
    addRoom(b, "三层303", 7);
    
    wl_list_insert(&school.buildings, &b->node);
}


int main() {
    School sjtu;
    wl_list_init(&sjtu.buildings);
    strcpy(sjtu.name, "上海交通大学");
    addBuildings(sjtu);

    cout << "学校：" << sjtu.name << endl;    
    
    Building* b;
    wl_list_for_each(b, &sjtu.buildings, node) {
        cout << "-> 教学楼：" << b->name << endl;
        
        Room* r;
        wl_list_for_each(r, &b->rooms, node) {
            cout << "  * 教室：" << r->name << " 容量：" << r->capacity << endl;
        }
    }

    // 暂不考虑内存释放问题。
    return 0;
}
