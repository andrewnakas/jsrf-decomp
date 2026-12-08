extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);
extern "C" void *__cdecl memcpy(void *destination, const void *source, unsigned int size);

struct Guid;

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

// MemStream's first interface: the table at 0x1E3EA8.
struct FirstInterface {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
};

// MemStream's second interface, at +4: the table at 0x1E3E98.
struct SecondInterface {
    virtual long __stdcall slot0(const Guid &id, void **object);
};

// MemStream, a stream over a block of memory (two interfaces, like MGameSound8).
struct MemStream : FirstInterface, SecondInterface {
    long __stdcall func_001754C0(void *buffer, unsigned long size, unsigned long *done, unsigned long count);

    void *outer;
    long references;
    char *data;
    unsigned long unknown_14;
    __int64 length;
    unsigned __int64 capacity;
    __int64 position;
    int growable;
    int mode;
    unsigned long loops;
    unsigned long loop;
    __int64 loopStart;
    unsigned __int64 loopEnd;
    unsigned long unknown_50;
    unsigned long unknown_54;
    unsigned __int64 end;
    bool fill;
    unsigned long alignment;
    Object_00175AD0 list;
};

// Read helper of slot 4 (0x175900): copies `count` bytes (at most up to the end: +0x58, else the capacity) from the
// position to the buffer at *done, overwrites the parts that fall in a range of the list at +0x68 with that range's
// fill byte, advances the position and *done, then pads *done up to a multiple of +0x64 (at most to `size`) with
// the byte at +0x60.
long __stdcall MemStream::func_001754C0(void *buffer, unsigned long size, unsigned long *done, unsigned long count)
{
    if (count > 0) {
        unsigned long offset = 0;
        if (done)
            offset = *done;
        unsigned __int64 stop = end ? end : capacity;
        if (count >= stop - position)
            count = (unsigned long)(stop - position);
        memcpy((char *)buffer + offset, data + (unsigned long)position, count);
        unsigned __int64 first = position;
        unsigned __int64 last = position + count;
        for (Object_00175AD0::iterator node = list.begin(); node != list.end(); ++node) {
            unsigned __int64 fallback = end ? end : capacity;
            unsigned __int64 limit = node->end != 0 ? node->end : fallback;
            if (first < limit && last >= node->start) {
                unsigned __int64 from = first < node->start ? node->start : first;
                unsigned __int64 to = last > limit ? limit : last;
                if (from < to)
                    memset((char *)buffer + offset + (unsigned long)(from - first), node->fill, (unsigned long)(to - from));
            }
        }
        position += count;
        offset += count;
        if (alignment) {
            unsigned long rest = offset % alignment;
            if (rest) {
                unsigned long pad = alignment - rest;
                if (pad + offset > size)
                    pad = size - offset;
                if (pad > 0) {
                    memset((char *)buffer + offset, fill, pad);
                    offset += pad;
                }
            }
        }
        if (done)
            *done = offset;
    }
    return 0;
}
