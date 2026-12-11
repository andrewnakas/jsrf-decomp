struct Guid;
struct Unknown;

extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);

// A list whose nodes are 0x20 bytes: the next and previous links and a 0x18-byte value (head node 0x175AD0).
struct Object_00175AD0 {
    // The 0x18-byte value of a node: a range of the stream and the byte the range reads as.
    struct Value {
        unsigned __int64 start;
        unsigned __int64 end;
        unsigned char fill;
        char unknown_11[7];
    };

    struct Node {
        Node *next;
        Node *previous;
        Value value;
    };

    // The list's iterator: a class around the node pointer.
    struct iterator {
        Node *node;

        iterator(Node *node) : node(node)
        {
        }
        Value *operator->() const
        {
            return &node->value;
        }
        iterator &operator++()
        {
            node = node->next;
            return *this;
        }
        bool operator!=(const iterator &other) const
        {
            return node != other.node;
        }
    };

    iterator begin()
    {
        return iterator(head == 0 ? 0 : head->next);
    }
    iterator end()
    {
        return iterator(head);
    }

    char allocator;
    Node *head;
    unsigned int size;
};

// The 16-byte record slot 11 of the inner object fills in: its size and a mask go in, the length comes out.
struct Status {
    unsigned long size;
    unsigned long mask;
    unsigned long unknown_08;
    unsigned long length;
};

// The object at +0xc.
struct Inner {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual long __stdcall slot4(void *buffer, unsigned long size, unsigned long *read, unsigned long flags);
    virtual void slot5();
    virtual long __stdcall slot6(unsigned __int64 *position);
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual long __stdcall slot11(Status *status);
};

// The class whose table is at 0x1E3FE4.
struct Object_001E3FE4 {
    virtual long __stdcall slot0(const Guid &id, void **object);

    long __stdcall func_00177690(void *buffer, unsigned long size, unsigned long *read, unsigned long flags);

    Unknown *outer;
    long references;
    Inner *inner;
    void *file;
    unsigned long unknown_14;
    unsigned long unknown_18;
    unsigned long unknown_1c;
    unsigned long unknown_20;
    bool unknown_24;
    Object_00175AD0 list;
};

// Read helper of slot 4 (0x177870): reads through the object at +0xc, then overwrites the parts of the buffer that
// fall in a range of the list at +0x28 with that range's fill byte; with flag 0x10 a short read is padded to the full
// size with the byte at +0x24. 0x800401F0 (not initialised) while +0xc is null.
long __stdcall Object_001E3FE4::func_00177690(void *buffer, unsigned long size, unsigned long *read, unsigned long flags)
{
    long result;
    if (inner) {
        Status status;
        memset(&status, 0, sizeof(status));
        status.size = 0x10;
        status.mask = 2;
        result = inner->slot11(&status);
        if (result >= 0) {
            unsigned __int64 position;
            result = inner->slot6(&position);
            if (result >= 0) {
                unsigned long count = 0;
                result = inner->slot4(buffer, size, &count, flags);
                if (result >= 0) {
                    unsigned __int64 end = size + position;
                    for (Object_00175AD0::iterator node = list.begin(); node != list.end(); ++node) {
                        unsigned __int64 limit = node->end != 0 ? node->end : status.length;
                        if (position < limit && end >= node->start) {
                            unsigned __int64 from = position < node->start ? node->start : position;
                            unsigned __int64 to = end > limit ? limit : end;
                            if (from < to)
                                memset((char *)buffer + (unsigned long)(from - position), node->fill,
                                       (unsigned long)(to - from));
                        }
                    }
                }
                if ((flags & 0x10) && count < size) {
                    unsigned long rest = size - count;
                    memset((char *)buffer + count, unknown_24, rest);
                    count += rest;
                }
                if (read)
                    *read = count;
            }
        }
    } else
        result = 0x800401F0;
    return result;
}
