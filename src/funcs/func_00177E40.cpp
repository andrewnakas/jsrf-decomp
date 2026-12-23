void *__cdecl operator new(unsigned int size);
inline void *__cdecl operator new(unsigned int, void *where)
{
    return where;
}
void __cdecl operator delete(void *memory) throw();

struct Guid;
struct Unknown;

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
    void func_00177D00(unsigned int count);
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
        func_00177D00(1);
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

struct Object_001E3FE4 {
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
    virtual long __stdcall func_00177E40(void *argument);

    Unknown *outer;
    long references;
    void *inner;
    void *file;
    unsigned long unknown_14;
    unsigned long unknown_18;
    unsigned long unknown_1c;
    unsigned long unknown_20;
    bool unknown_24;
    Object_00175AD0 list;
};

// Slot 13: subtracts the 64-bit [start, end] range in `argument` from the interval list at +0x28
// (or clears the list and returns E_INVALIDARG when `argument` is null).
long __stdcall Object_001E3FE4::func_00177E40(void *argument)
{
    if (inner) {
        if (argument) {
            Object_00175AD0::Value *range = (Object_00175AD0::Value *)argument;
            Object_00175AD0::Node *it = list.begin();
            while (it != list.head) {
                if (range->start.quad <= it->value.start.quad && range->end.quad >= it->value.end.quad) {
                    it = list.erase(it);
                } else if (range->start.quad > it->value.start.quad && range->end.quad < it->value.end.quad) {
                    Object_00175AD0::Value split;
                    UInt64 start;
                    start.quad = it->value.start.quad;
                    split.start.quad = it->value.end.quad;
                    split.end.quad = range->end.quad;
                    it->value.end = start;
                    it = list.insert(it, split);
                } else {
                    if (it->value.start.quad > range->start.quad && it->value.start.quad < range->end.quad)
                        it->value.start = range->end;
                    if (it->value.end.quad > range->start.quad && it->value.end.quad < range->end.quad)
                        it->value.end = range->start;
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
