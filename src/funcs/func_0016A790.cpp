void *__cdecl operator new(unsigned int size);
void __cdecl operator delete(void *memory) throw();

struct Buffer;

struct Allocator {
};

struct Tag {
};

struct BufferList {
    struct iterator {
        Buffer **pointer;

        iterator(Buffer **pointer) : pointer(pointer)
        {
        }
        iterator(const iterator &other) : pointer(other.pointer)
        {
        }
        iterator operator+(unsigned int n) const
        {
            return iterator(pointer + n);
        }
        iterator operator-(unsigned int n) const
        {
            return iterator(pointer - n);
        }
    };

    unsigned int size() const
    {
        return first == 0 ? 0 : last - first;
    }
    unsigned int capacity() const
    {
        return first == 0 ? 0 : end - first;
    }
    unsigned int max_size() const
    {
        return 0x3fffffff;
    }
    Buffer **ucopy(iterator from, iterator to, Buffer **destination);
    void func_0016A680() const;
    Buffer **func_0016A570(iterator first, iterator last, Buffer **destination);
    Buffer **func_00179D80(Buffer **where, unsigned int count, Buffer *const &value);
    void func_0016A790(iterator where, unsigned int count, Buffer *const &value);

    Allocator allocator;
    Buffer **first;
    Buffer **last;
    Buffer **end;
};

Buffer **func_0017AB40(BufferList::iterator first, BufferList::iterator last, Buffer **destination,
                           Allocator &, Tag);
void func_0017ABC0(void **first, unsigned int count, void *const &value, Allocator &, Tag);
BufferList::iterator func_0017AB10(BufferList::iterator first, BufferList::iterator last,
                                       BufferList::iterator destination);
void func_00179B60(BufferList::iterator first, BufferList::iterator last, Buffer *const &value) throw();

inline Buffer **BufferList::ucopy(iterator from, iterator to, Buffer **destination)
{
    return func_0017AB40(from, to, destination, allocator, Tag());
}

// Inserts count copies of value before where (std::vector::insert of pointers): grows the block by half
// when it is full, otherwise shifts the tail up and fills the gap.
void BufferList::func_0016A790(iterator where, unsigned int count, Buffer *const &value)
{
    Buffer *copy = value;
    unsigned int cap = capacity();
    if (count != 0) {
        if (max_size() - size() < count) {
            func_0016A680();
        } else if (cap < size() + count) {
            cap = max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
            if (cap < size() + count)
                cap = size() + count;
            Buffer **block = (Buffer **)operator new(cap * sizeof(Buffer *));
            Buffer **next = block;
            try {
                next = ucopy(iterator(first), where, block);
                func_0017ABC0((void **)next, count, reinterpret_cast<void *const &>(copy), allocator, Tag());
                next += count;
                ucopy(where, iterator(last), next);
            } catch (...) {
                operator delete(block);
                throw;
            }
            count += size();
            if (first != 0)
                operator delete(first);
            end = block + cap;
            last = block + count;
            first = block;
        } else if ((unsigned int)(last - where.pointer) < count) {
            func_0016A570(where, iterator(last), where.pointer + count);
            try {
                func_00179D80(last, count - (last - where.pointer), copy);
            } catch (...) {
                throw;
            }
            last += count;
            func_00179B60(where, iterator(last) - count, copy);
        } else {
            iterator oldLast(last);
            last = func_0016A570(oldLast - count, oldLast, last);
            func_0017AB10(where, oldLast - count, oldLast);
            func_00179B60(where, where + count, copy);
        }
    }
}

// Copies the pointers from `first` up to `last` backwards so that the copy ends at `destination`.
inline BufferList::iterator copy_backward(BufferList::iterator first, BufferList::iterator last,
                                          BufferList::iterator destination)
{
    while (first.pointer != last.pointer)
        *--destination.pointer = *--last.pointer;
    return destination;
}

// Rides along: the body of src/funcs/func_0017AB10.cpp, instantiated for BufferList. Copies the pointers from
// `first` up to `last` backwards so that the copy ends at `destination`, and returns the start of the copy: the
// library's copy_backward. The linker folded the same function for all six vectors of pointers here into this one
// (their inserts 0x161010, 0x163430, 0x1690C0, 0x16A790, 0x17A000 and 0x17ADB0 call it).
BufferList::iterator func_0017AB10(BufferList::iterator first, BufferList::iterator last,
                                   BufferList::iterator destination)
{
    return copy_backward(first, last, destination);
}
