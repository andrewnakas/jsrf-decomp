void *__cdecl operator new(unsigned int size);
void __cdecl operator delete(void *memory) throw();

// The 0x244-byte entries of a list in MGameInput8 (the size of DirectInput's DIDEVICEINSTANCEA).
struct Info {
    char unknown[0x244];
};

// The allocator of a vector, and the empty tag the library passes by value to its helpers.
struct Allocator {
};

struct Tag {
};

// The vector of registered objects, whose length error (0x160F00) is the copy the linker kept for this vector too.
struct RegisteredList {
    void func_00160F00() const;
};

// A std::vector of the 0x244-byte entries.
struct InfoList {
    struct iterator {
        Info *pointer;

        iterator(Info *pointer) : pointer(pointer)
        {
        }
        iterator(const iterator &other) : pointer(other.pointer)
        {
        }
        Info &operator*() const
        {
            return *pointer;
        }
        iterator &operator--()
        {
            --pointer;
            return *this;
        }
        bool operator!=(const iterator &other) const
        {
            return pointer != other.pointer;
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

    struct const_iterator {
        const Info *pointer;

        const_iterator(const Info *pointer) : pointer(pointer)
        {
        }
        const_iterator(const iterator &other) : pointer(other.pointer)
        {
        }
        const_iterator(const const_iterator &other) : pointer(other.pointer)
        {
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
        return 0xFFFFFFFF / sizeof(Info);
    }

    // Copies the entries from `first` up to `last` into uninitialised storage at `destination`.
    Info *ucopy(const_iterator first, const_iterator last, Info *destination);

    void func_001612B0(iterator where, unsigned int count, const Info &value);
    unsigned int func_00160020() const;
    Info *func_00160980(const_iterator first, const_iterator last, Info *destination);
    Info *func_001609B0(Info *where, unsigned int count, const Info &value);

    Allocator allocator;
    Info *first;
    Info *last;
    Info *end;
};

// The library's helpers for this vector: the uninitialised copy and fill, the backward copy and the fill of a range.
Info *func_001606A0(InfoList::const_iterator first, InfoList::const_iterator last, Info *destination, Allocator &, Tag);
void func_00160830(Info *first, unsigned int count, const Info &value, Allocator &, Tag);
InfoList::iterator func_00160660(InfoList::iterator first, InfoList::iterator last, InfoList::iterator destination);
void func_00160110(InfoList::iterator first, InfoList::iterator last, const Info &value) throw();

inline Info *InfoList::ucopy(const_iterator first, const_iterator last, Info *destination)
{
    return func_001606A0(first, last, destination, allocator, Tag());
}

// Inserts `count` copies of `value` before `where` (std::vector's _Insert_n). Without room for them it moves the
// entries to a new block grown by half (or to the size needed), freeing the new block if a copy throws; it throws
// std::length_error (0x160F00) past the largest size.
void InfoList::func_001612B0(iterator where, unsigned int count, const Info &value)
{
    Info copy = value;
    unsigned int room = capacity();
    if (count != 0) {
        if (max_size() - size() < count) {
            ((const RegisteredList *)this)->func_00160F00();
        } else if (room < size() + count) {
            room = max_size() - room / 2 < room ? 0 : room + room / 2;
            if (room < size() + count) {
                room = func_00160020() + count;
            }
            Info *block = (Info *)operator new(room * sizeof(Info));
            try {
                Info *next = ucopy(iterator(first), where, block);
                func_00160830(next, count, copy, allocator, Tag());
                next += count;
                ucopy(where, iterator(last), next);
            } catch (...) {
                operator delete(block);
                throw;
            }
            count += size();
            if (first) {
                operator delete(first);
            }
            end = block + room;
            last = block + count;
            first = block;
        } else if ((unsigned int)(last - where.pointer) < count) {
            func_00160980(where, iterator(last), where.pointer + count);
            try {
                func_001609B0(last, count - (last - where.pointer), copy);
            } catch (...) {
                throw;
            }
            last += count;
            func_00160110(where, iterator(last) - count, copy);
        } else {
            Info *oldLast = last;
            last = func_00160980(oldLast - count, oldLast, last);
            func_00160660(where, iterator(oldLast - count), iterator(oldLast));
            func_00160110(where, where + count, copy);
        }
    }
}

InfoList::iterator func_00160140(InfoList::iterator first, InfoList::iterator last,
                                 InfoList::iterator destination, Tag);

// Rides along: the body of src/funcs/func_00160660.cpp, the backward copy the insert calls. With it and the loop below
// in view the compiler knows the returned iterator's address is not kept, and gives it the slot of `where`.
InfoList::iterator func_00160660(InfoList::iterator first, InfoList::iterator last, InfoList::iterator destination)
{
    return func_00160140(first, last, destination, Tag());
}

// Rides along: the body of src/funcs/func_00160140.cpp, the copy loop.
InfoList::iterator func_00160140(InfoList::iterator first, InfoList::iterator last,
                                 InfoList::iterator destination, Tag)
{
    while (first != last)
        *--destination = *--last;
    return destination;
}
