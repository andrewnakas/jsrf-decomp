struct SoundBuffer;
long __stdcall func_0019F214(SoundBuffer *, unsigned long);
struct SoundBuffer { long rewind(unsigned long n) { return func_0019F214(this, n); } };
struct Item {
    char unknown_00[0x240];
    unsigned long start, end, first, second;
    unsigned long tail;
};
struct ItemList { char allocator; Item *first, *last, *end; };
struct Pair { int index; unsigned long flags; };
struct PairList {
    struct Node { Node *next, *previous; Pair value; };
    char allocator;
    Node *head;
    unsigned int size;
    Node *begin() { return head == 0 ? 0 : head->next; }
};
struct Object_001E3B90 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual long __stdcall slot11(void *);
    char unknown_04[0xc];
    SoundBuffer *buffer;
    char unknown_14[0x240];
    unsigned long pending;
    long value;
    char unknown_25c[0x10];
    unsigned long first, second, position, start, end, unused_280, flags, current;
    char unknown_28c[0x258];
    ItemList items;
    unsigned long selected;
    PairList queue;
    long __stdcall func_0016B840(long *);
    virtual long __stdcall func_0016E130(void *);
};
// Advances the queued item selection, restores its range, and honours loop markers.
long __stdcall Object_001E3B90::func_0016E130(void *argument)
{
    if (buffer) {
    unsigned long mode = (unsigned long)argument;
    if (mode & 0x100) selected = -1;
    if (mode & 0x80000020) { pending = mode; return 0; }
    Pair empty = {0, 0};
    unsigned long loop = -1;
    Pair *entry;
    if (selected == (unsigned long)-1) entry = &empty;
    else {
        unsigned long index = 0;
        entry = 0;
        for (PairList::Node *at = queue.begin(); at != queue.head; at = at->next, ++index) {
            if (at->value.flags & 0x40) loop = index;
            if (index == selected) { entry = &at->value; break; }
        }
        if (!entry) {
            long result = slot11(0);
            pending = 0;
            return result;
        }
    }
    long result;
    if ((flags & 1) && (mode & 0x10)) {
        pending = mode;
        result = func_0016B840(&value);
    } else {
        pending = 0;
        Item *item = items.first + entry->index;
        position = 0;
        start = item->start;
        end = item->end;
        first = item->first;
        second = item->second;
        current = start;
        result = buffer->rewind(current);
    }
    if (entry->flags & 0x80) selected = loop;
    else ++selected;
    return result;
    }
    return 0x800401f0;
}
