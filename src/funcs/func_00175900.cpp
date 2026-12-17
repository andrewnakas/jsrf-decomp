extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);
extern "C" void *__cdecl memcpy(void *destination, const void *source, unsigned int size);

struct Guid;

// A position in an output stream, as its slot 7 stores it.
struct Pair {
    unsigned long low;
    unsigned long high;
};

// What a read with flag 0x20 delivers to instead of a buffer: slot 5 takes the bytes, slot 6 seeks, slot 7 tells.
struct OutputStream_001756E0 {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual long __stdcall slot5(const void *data, unsigned long size, unsigned long *written, unsigned long flags);
    virtual long __stdcall slot6(long offset, int origin);
    virtual long __stdcall slot7(Pair *position);
};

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
    virtual long __stdcall func_00175900(void *buffer, unsigned long size, unsigned long *read, unsigned long flags);
    virtual void slot5();
    virtual long __stdcall func_00174F60(long offset, int origin);
};

// MemStream's second interface, at +4: the table at 0x1E3E98.
struct SecondInterface {
    virtual long __stdcall slot0(const Guid &id, void **object);
};

// MemStream, a stream over a block of memory (two interfaces, like MGameSound8).
struct MemStream : FirstInterface, SecondInterface {
    virtual long __stdcall func_00175900(void *buffer, unsigned long size, unsigned long *read, unsigned long flags);

    long __stdcall func_001754C0(void *buffer, unsigned long size, unsigned long *done, unsigned long count);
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

// Slot 4, read: copies up to `size` bytes from the position (0x1754C0, or 0x1756E0 into a stream with flag 0x20).
// Flag 8 seeks to the start first; flag 4 loops: whenever the read reaches the loop end (+0x48, else the
// capacity) the position goes back to the loop start (+0x40), up to +0x38 times (-1: forever). With flag 0x10 a
// short read is padded with the byte at +0x60. The count stored is always `size`.
long __stdcall MemStream::func_00175900(void *buffer, unsigned long size, unsigned long *read, unsigned long flags)
{
    if (mode) {
        if (buffer && size) {
            unsigned long done = 0;
            int wrapped;
            if (flags & 8)
                func_00174F60(0, 0);
            unsigned long target;
            if (flags & 4) {
                int more = 1;
                target = flags & 0x20;
                do {
                    wrapped = 0;
                    unsigned long count;
                    if (loops != 0xffffffff && loop >= loops) {
                        count = size - done;
                        more = 0;
                    } else {
                        unsigned __int64 end = loopEnd;
                        if (!end)
                            end = capacity;
                        if ((unsigned __int64)size - done + position >= end) {
                            count = (unsigned long)(end - position);
                            wrapped = 1;
                        } else
                            count = size - done;
                    }
                    if (target)
                        func_001756E0(buffer, size, &done, count);
                    else
                        func_001754C0(buffer, size, &done, count);
                    if (wrapped) {
                        ++loop;
                        position = loopStart;
                    }
                } while (more && done < size);
            } else {
                target = flags & 0x20;
                if (target)
                    func_001756E0(buffer, size, &done, size);
                else
                    func_001754C0(buffer, size, &done, size);
            }
            if ((flags & 0x10) && done < size) {
                unsigned long rest = size - done;
                if (target)
                    ((OutputStream_001756E0 *)buffer)->slot5(&fill, rest, 0, 0x10);
                else
                    memset((char *)buffer + done, fill, rest);
            }
            if (read)
                *read = size;
            return 0;
        }
        return 0x80070057;
    }
    return 0x800401F0;
}

// Rides along: the body of src/funcs/func_001754C0.cpp. Read helper of slot 4 (0x175900): copies `count` bytes (at
// most up to the end: +0x58, else the capacity) from the position to the buffer at *done, overwrites the parts that
// fall in a range of the list at +0x68 with that range's fill byte, advances the position and *done, then pads
// *done up to a multiple of +0x64 (at most to `size`) with the byte at +0x60.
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

// Rides along: the body of src/funcs/func_001756E0.cpp. Stream-output read helper of slot 4 (0x175900): writes
// `count` bytes from `data + position` into the destination stream `buffer`, overwrites fill ranges from `list`,
// advances position and `*done`, and pads `*done` up to a multiple of `alignment` (capped by `size`).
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
