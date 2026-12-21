extern "C" void *__cdecl memset(void *, int, unsigned int);
void *__cdecl operator new(unsigned int size);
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
struct Object_001E3B90 {
    virtual void slot0();
    char unknown_04[0x4e0];
    ItemList items;
    int position;
    Object_0016E310 queue;
    virtual long __stdcall func_0016FBF0(void *);
};
// Appends a description and queues it when requested, or resets the item list.
long __stdcall Object_001E3B90::func_0016FBF0(void *argument)
{
    Item item;
    if (argument) {
        memset(&item, 0, sizeof(item));
        item.description = *(Description *)argument;
        items.func_0016F860(item);
        if (item.description.flags) {
            Object_0016E310::Value value;
            value.first = items.size();
            value.second = item.description.flags;
            queue.append(value);
        }
    } else {
        // Retail passes the uninitialised local to resize on this path (0x16FCA9 / 0x1727EB).
        items.func_0016EEF0(1, item);
    }
    return 0;
}

// Rider: body of func_0016E360 (matched unit src/funcs/func_0016E360.cpp), from the same source file.
// FAKEMATCH: inline decision. Plain /O2 inlines this rider into func_0016FBF0, but retail calls it out of
// line (`call 0x16e360` at 0x16FC86); auto_inline(off) keeps it a call as in retail.
#pragma auto_inline(off)
Object_0016E310::Node *Object_0016E310::func_0016E360(Node *next, Node *previous, const Value &value)
{
    Node *node = (Node *)operator new(sizeof(Node));
    if (node) {
        node->next = next;
        node->previous = previous;
        node->value = value;
    }
    return node;
}
#pragma auto_inline(on)
