/* fuzzy: 88.6 */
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

// A std::vector of them.
struct InfoList {
    // The vector's iterator: a class around the element pointer.
    struct iterator {
        Info *pointer;

        iterator(Info *pointer) : pointer(pointer)
        {
        }
        iterator(const iterator &other) : pointer(other.pointer)
        {
        }
    };

    // The iterator over constant entries the library's copy takes.
    struct const_iterator {
        const Info *pointer;

        const_iterator(const Info *pointer) : pointer(pointer)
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
    void func_00160F00() const;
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
void func_00160110(InfoList::iterator first, InfoList::iterator last, const Info &value);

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
    if (count == 0)
        ;
    else if (max_size() - size() < count)
        func_00160F00();
    else if (room < size() + count)
    {
        room = max_size() - room / 2 < room ? 0 : room + room / 2;
        if (room < size() + count)
            room = func_00160020() + count;
        Info *block = (Info *)operator new(room * sizeof(Info));
        try
        {
            Info *next = ucopy(first, where.pointer, block);
            func_00160830(next, count, copy, allocator, Tag());
            ucopy(where.pointer, last, next + count);
        } catch (...) {
            operator delete(block);
            throw;
        }
        count += size();
        if (first)
            operator delete(first);
        end = block + room;
        last = block + count;
        first = block;
    }
    else if ((unsigned int)(last - where.pointer) < count)
    {
        func_00160980(const_iterator(where.pointer), const_iterator(last), where.pointer + count);
        try
        {
            func_001609B0(last, count - (last - where.pointer), copy);
        } catch (...) {
            throw;
        }
        last += count;
        func_00160110(where, iterator(last - count), copy);
    }
    else
    {
        Info *oldLast = last;
        last = func_00160980(const_iterator(oldLast - count), const_iterator(oldLast), oldLast);
        func_00160660(where, iterator(oldLast - count), iterator(oldLast));
        Info *pointer2 = where.pointer;
        func_00160110(where, iterator(pointer2 + count), copy);
    }
}
