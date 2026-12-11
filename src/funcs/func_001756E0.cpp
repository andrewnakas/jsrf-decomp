struct Guid;

struct Pair {
    unsigned long low;
    unsigned long high;
};

struct OutputStream_001756E0 {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual long __stdcall slot5(void *data, unsigned long size, unsigned long *written, unsigned long flags);
    virtual long __stdcall slot6(long offset, int origin);
    virtual long __stdcall slot7(Pair *position);
};

// A list whose nodes are 0x20 bytes: the next and previous links and a 0x18-byte value (head node 0x175AD0).
struct Object_00175AD0 {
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

struct FirstInterface {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
};

struct SecondInterface {
    virtual long __stdcall slot0(const Guid &id, void **object);
};

struct MemStream : FirstInterface, SecondInterface {
    long __stdcall func_001756E0(void *buffer, unsigned long size, unsigned long *done, unsigned long count);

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

// Stream-output read helper of slot 4 (0x175900): writes `count` bytes from `data + position`
// into the destination stream `buffer`, overwrites fill ranges from `list`, advances position
// and `*done`, and pads `*done` up to a multiple of `alignment` (capped by `size`).
long __stdcall MemStream::func_001756E0(void *buffer, unsigned long size, unsigned long *done, unsigned long count)
{
    if (count > 0) {
        unsigned long offset = 0;
        if (done)
            offset = *done;
        if (count >= capacity - position)
            count = (unsigned long)(capacity - position);
        OutputStream_001756E0 *stream = (OutputStream_001756E0 *)buffer;
        Pair streamPos;
        unsigned long written = 0;
        stream->slot7(&streamPos);
        stream->slot5(data + (unsigned long)position, count, &written, 0);
        unsigned __int64 first = position;
        unsigned __int64 last = position + count;
        for (Object_00175AD0::iterator node = list.begin(); node != list.end(); ++node) {
            if (first < node->end && last >= node->start) {
                unsigned __int64 from = first < node->start ? node->start : first;
                unsigned __int64 to = last > node->end ? node->end : last;
                if (from < to) {
                    stream->slot6((long)(streamPos.low + (unsigned long)(from - first)), 0);
                    stream->slot5(&node->fill, (unsigned long)(to - from), 0, 0x10);
                }
            }
        }
        stream->slot6((long)(streamPos.low + count), 0);
        position += count;
        offset += count;
        if (alignment) {
            unsigned long rest = offset % alignment;
            if (rest) {
                unsigned long pad = alignment - rest;
                if (pad + offset > size)
                    pad = size - offset;
                if (pad > 0) {
                    stream->slot5(&fill, pad, 0, 0x10);
                    offset += pad;
                }
            }
        }
        if (done)
            *done = offset;
    }
    return 0;
}
