void *__cdecl operator new(unsigned int size);
inline void *__cdecl operator new(unsigned int, void *where)
{
    return where;
}
void __cdecl operator delete(void *memory) throw();

struct Guid;

union UInt64 {
    struct {
        unsigned long low;
        unsigned long high;
    };
    unsigned __int64 quad;
};

struct Object_00175AD0 {
    struct Value {
        UInt64 start;
        UInt64 end;
        UInt64 extra;
    };

    struct Node {
        Node(Node *next, Node *previous, const Value &value) : next(next), previous(previous), value(value)
        {
        }

        Node *next;
        Node *previous;
        Value value;
    };

    struct iterator {
        Node *node;

        iterator(Node *node) : node(node)
        {
        }
    };

    Node *func_00177B50(Node *next, Node *previous, const Value &value);
    void func_00175CB0(unsigned int count);
    iterator func_0016E2C0(iterator first, iterator last) throw();

    Node *begin()
    {
        return head == 0 ? 0 : head->next;
    }

    Node *erase(Node *where)
    {
        Node *next = where->next;
        if (where != head) {
            where->previous->next = next;
            where->next->previous = where->previous;
            operator delete(where);
            size--;
        }
        return next;
    }

    Node *insert(Node *where, const Value &value)
    {
        Node *node = func_00177B50(where, where->previous, value);
        func_00175CB0(1);
        where->previous = node;
        node->previous->next = node;
        return where->previous;
    }

    void clear()
    {
        func_0016E2C0(iterator(head == 0 ? 0 : head->next), iterator(head));
    }

    char allocator;
    Node *head;
    unsigned int size;
};

struct FirstInterface {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual long __stdcall func_00175DC0(void *argument);
};

struct SecondInterface {
    virtual long __stdcall slot0(const Guid &id, void **object);
};

struct MemStream : FirstInterface, SecondInterface {
    virtual long __stdcall func_00175DC0(void *argument);

    void *outer;
    long references;
    void *data;
    char unknown_14[4];
    __int64 length;
    unsigned __int64 capacity;
    __int64 position;
    int growable;
    int mode;
    void *file;
    char unknown_3c[0x2c];
    Object_00175AD0 list;
};

// Slot 15: subtracts the 64-bit [start, end] range in `argument` from the interval list at +0x68
// (or clears the list and returns E_INVALIDARG when `argument` is null).
long __stdcall MemStream::func_00175DC0(void *argument)
{
    if (mode) {
        if (argument) {
            Object_00175AD0::Value *range = (Object_00175AD0::Value *)argument;
            Object_00175AD0::Node *it = list.begin();
            while (it != list.head) {
                if (range->start.quad <= it->value.start.quad && range->end.quad >= it->value.end.quad) {
                    it = list.erase(it);
                } else if (range->start.quad > it->value.start.quad && range->end.quad < it->value.end.quad) {
                    Object_00175AD0::Value split;
                    UInt64 start;
                    start = it->value.start;
                    split.start = it->value.end;
                    split.end = range->end;
                    it->value.end.low = start.low;
                    it->value.end.high = start.high;
                    it = list.insert(it, split);
                } else {
                    if (it->value.start.quad > range->start.quad && it->value.start.quad < range->end.quad)
                        it->value.start.quad = range->end.quad;
                    if (it->value.end.quad > range->start.quad && it->value.end.quad < range->end.quad)
                        it->value.end.quad = range->start.quad;
                    it = it->next;
                }
            }
            return 0;
        }
        list.clear();
        return 0x80070057;
    }
    return 0x800401f0;
}

// Makes a node linked to the given neighbours and holding a copy of the value (as in its own unit).
// The construction is guarded: a node whose value fails to copy is freed. The guard leaves no code (the copy cannot
// throw), but it is why the compiler keeps the call to this function instead of inlining it.
Object_00175AD0::Node *Object_00175AD0::func_00177B50(Node *next, Node *previous, const Value &value)
{
    Node *node = (Node *)operator new(sizeof(Node));
    try {
        new ((void *)node) Node(next, previous, value);
    } catch (...) {
        operator delete(node);
        throw;
    }
    return node;
}
