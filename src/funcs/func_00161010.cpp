void *__cdecl operator new(unsigned int size);
void __cdecl operator delete(void *memory) throw();

struct Registered;

struct Allocator {
};

struct Tag {
};

struct RegisteredList {
    struct iterator {
        Registered **pointer;

        iterator(Registered **pointer) : pointer(pointer)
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
    Registered **ucopy(iterator from, iterator to, Registered **destination);
    void func_00160F00() const;
    Registered **func_0016A570(iterator first, iterator last, Registered **destination);
    Registered **func_00179D80(Registered **where, unsigned int count, Registered *const &value);
    void func_00161010(iterator where, unsigned int count, Registered *const &value);

    Allocator allocator;
    Registered **first;
    Registered **last;
    Registered **end;
};

Registered **func_0017AB40(RegisteredList::iterator first, RegisteredList::iterator last, Registered **destination,
                           Allocator &, Tag);
void func_0017ABC0(void **first, unsigned int count, void *const &value, Allocator &, Tag);
RegisteredList::iterator func_0017AB10(RegisteredList::iterator first, RegisteredList::iterator last,
                                       RegisteredList::iterator destination);
void func_00179B60(RegisteredList::iterator first, RegisteredList::iterator last, Registered *const &value) throw();

inline Registered **RegisteredList::ucopy(iterator from, iterator to, Registered **destination)
{
    return func_0017AB40(from, to, destination, allocator, Tag());
}

// Inserts count copies of value before where (std::vector::insert of pointers): grows the block by half
// when it is full, otherwise shifts the tail up and fills the gap.
void RegisteredList::func_00161010(iterator where, unsigned int count, Registered *const &value)
{
    Registered *copy = value;
    unsigned int cap = capacity();
    if (count != 0) {
        if (max_size() - size() < count) {
            func_00160F00();
        } else if (cap < size() + count) {
            cap = max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
            if (cap < size() + count)
                cap = size() + count;
            Registered **block = (Registered **)operator new(cap * sizeof(Registered *));
            Registered **next = block;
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
inline RegisteredList::iterator copy_backward(RegisteredList::iterator first, RegisteredList::iterator last,
                                              RegisteredList::iterator destination)
{
    while (first.pointer != last.pointer)
        *--destination.pointer = *--last.pointer;
    return destination;
}

// Rides along: the body of src/funcs/func_0017AB10.cpp. Copies the pointers from `first` up to `last` backwards so
// that the copy ends at `destination`, and returns the start of the copy: the library's copy_backward. The linker
// folded the same function for all six vectors of pointers here into this one (their inserts 0x161010, 0x163430,
// 0x1690C0, 0x16A790, 0x17A000 and 0x17ADB0 call it).
RegisteredList::iterator func_0017AB10(RegisteredList::iterator first, RegisteredList::iterator last,
                                       RegisteredList::iterator destination)
{
    return copy_backward(first, last, destination);
}
