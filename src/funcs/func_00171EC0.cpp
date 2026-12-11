struct Stream {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual long __stdcall slot5(long, unsigned long);
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual long __stdcall slot21(unsigned long, unsigned long *, unsigned long);
};
struct Item { char unknown_00[0x23c]; Stream *stream; char tail[0x14]; };
struct ItemList { char allocator; Item *first, *last, *end; };
struct Pair { int index; unsigned long flags; };
struct PairList {
    struct Node { Node *next, *previous; Pair value; };
    char allocator;
    Node *head;
    unsigned int size;
    Node *begin() { return head == 0 ? 0 : head->next; }
};
struct Object_001E3C08 {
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
    void *buffer;
    char unknown_14[0xec];
    unsigned long pending;
    long value;
    char unknown_108[0x24];
    Stream *stream;
    char unknown_130[0x250];
    unsigned long flags;
    char unknown_384[0x38];
    ItemList items;
    unsigned long selected;
    PairList queue;
    long __stdcall func_0016FE20(long *);
    virtual long __stdcall func_00171EC0(void *);
};
// Advances the queued stream selection and honours loop markers and pending reads.
long __stdcall Object_001E3C08::func_00171EC0(void *argument)
{
    if (buffer)
    {
        if ((unsigned long)argument & 0x100) selected = -1;
        if ((unsigned long)argument & 0x80000020) { pending = (unsigned long)argument; return 0; }
        Pair empty = {0, 0};
        Pair *entry;
        unsigned long loop;
        if (selected == (unsigned long)-1) { entry = &empty; loop = -1; }
        else
        {
            unsigned long index = 0;
            loop = -1;
            entry = 0;
            for (PairList::Node *at = queue.begin(); at != queue.head; at = at->next, ++index)
            {
                if (at->value.flags & 0x40) loop = index;
                if (index == selected) { entry = &at->value; break; }
            }
            if (!entry)
            {
                if (flags & 4) return 1;
                long result = slot11(0);
                pending = 0;
                return result;
            }
        }
        long result;
        if ((flags & 1) && ((unsigned long)argument & 0x10))
        {
            pending = (unsigned long)argument;
            result = func_0016FE20(&value);
        }
        else
        {
            pending = 0;
            Item *item = items.first + entry->index;
            stream->slot21(0, (unsigned long *)&argument, 0);
            stream->slot5((long)argument, 0);
            if (stream) { stream->slot2(); stream = 0; }
            stream = item->stream;
            stream->slot1();
            result = 0;
        }
        if (entry->flags & 0x80) selected = loop;
        else ++selected;
        return result;
    }
    return 0x800401f0;
}
