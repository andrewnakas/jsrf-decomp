/* fuzzy: 97.9 */
extern "C" void *__cdecl memset(void *, int, unsigned int);
struct Unknown {
    virtual void slot0();
    virtual void slot1();
    virtual unsigned long __stdcall slot2();
};
struct Description {
    char unknown_00[0x234];
    int flags;
    int value_238;
};
struct Item {
    Description description;
    Unknown *held;
    char unknown_240[0x14];
};
struct ItemList {
    char allocator;
    Item *first, *last, *end;
    unsigned int size() const { return first == 0 ? 0 : last - first; }
    void func_0016F860(const Item &);
    void func_0016EEF0(unsigned int, Item);
};
struct PairList {
    char allocator;
    void *head;
    unsigned int size;
    void func_0016EAC0(unsigned int);
};
struct Object_0016E310 {
    struct Value { int first, second; };
    struct Node { Node *next, *previous; Value value; };
    char allocator;
    Node *head;
    unsigned int size;
    Node *func_0016E360(Node *, Node *, const Value &);
    void append(const Value &value) { insert(head, value); }
    void insert(Node *where, const Value &value) {
        Node *node = func_0016E360(where, where->previous, value);
        ((PairList *)this)->func_0016EAC0(1);
        where->previous = node;
        node->previous->next = node;
    }
};
struct Object_001E3C08 {
    virtual void slot0();
    char unknown_04[0x3b8];
    ItemList items;
    int position;
    Object_0016E310 queue;
    virtual long __stdcall func_001726F0(void *);
};
// Appends a description and queues it when requested, or resets the item list.
long __stdcall Object_001E3C08::func_001726F0(void *argument)
{
    Item item;
    if (argument) {
        memset(&item, 0, sizeof(item));
        item.description = *(Description *)argument;
        items.func_0016F860(item);
        if (item.description.flags) {
            Object_0016E310::Value value;
            value.first = items.size() - 1;
            value.second = item.description.flags;
            queue.append(value);
        }
    } else {
        for (Item *entry = items.first + 1; entry != items.last; ++entry) {
            if (entry->held) {
                entry->held->slot2();
                entry->held = 0;
            }
        }
        // Retail passes the uninitialised local to resize on this path (0x16FCA9 / 0x1727EB).
        items.func_0016EEF0(1, item);
    }
    return 0;
}
