void *__cdecl operator new(unsigned int size);
void __cdecl operator delete(void *memory) throw();

// The 0x254-byte entries of the list at +0x3bc of the class whose table is at 0x1E3B90.
struct Item {
    char unknown[0x254];
};

// The allocator of a vector, and the empty tag the library passes by value to its helpers.
struct Allocator {
};

struct Tag {
};

// A std::vector of them.
struct ItemList {
    struct iterator {
        Item *pointer;

        iterator(Item *pointer) : pointer(pointer)
        {
        }
        iterator(const iterator &other) : pointer(other.pointer)
        {
        }
        Item &operator*() const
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
        const Item *pointer;

        const_iterator(const Item *pointer) : pointer(pointer)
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
        return 0xFFFFFFFF / sizeof(Item);
    }

    // Copies the entries from `first` up to `last` into uninitialised storage at `destination`.
    Item *ucopy(const_iterator first, const_iterator last, Item *destination);

    void func_0016EB90(iterator where, unsigned int count, const Item &value);
    unsigned int func_0016BA70() const;
    void func_0016EA40() const;
    Item *func_0016E580(const_iterator first, const_iterator last, Item *destination);
    Item *func_0016E5B0(Item *where, unsigned int count, const Item &value);

    Allocator allocator;
    Item *first;
    Item *last;
    Item *end;
};

// The library's helpers for this vector: the uninitialised copy and fill, the backward copy and the fill of a range.
Item *func_0016CFB0(ItemList::const_iterator first, ItemList::const_iterator last, Item *destination, Allocator &, Tag);
void func_0016E390(Item *first, unsigned int count, const Item &value, Allocator &, Tag);
ItemList::iterator func_0016CF70(ItemList::iterator first, ItemList::iterator last, ItemList::iterator destination);
void func_0016C620(ItemList::iterator first, ItemList::iterator last, const Item &value) throw();

inline Item *ItemList::ucopy(const_iterator first, const_iterator last, Item *destination)
{
    return func_0016CFB0(first, last, destination, allocator, Tag());
}

// Inserts `count` copies of `value` before `where` (std::vector's _Insert_n). Without room for them it moves the
// entries to a new block grown by half (or to the size needed), freeing the new block if a copy throws; it throws
// std::length_error (0x16EA40) past the largest size.
void ItemList::func_0016EB90(iterator where, unsigned int count, const Item &value)
{
    Item copy = value;
    unsigned int room = capacity();
    if (count != 0) {
        if (max_size() - size() < count) {
            func_0016EA40();
        } else if (room < size() + count) {
            room = max_size() - room / 2 < room ? 0 : room + room / 2;
            if (room < size() + count) {
                room = func_0016BA70() + count;
            }
            Item *block = (Item *)operator new(room * sizeof(Item));
            try {
                Item *next = ucopy(iterator(first), where, block);
                func_0016E390(next, count, copy, allocator, Tag());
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
            func_0016E580(where, iterator(last), where.pointer + count);
            try {
                func_0016E5B0(last, count - (last - where.pointer), copy);
            } catch (...) {
                throw;
            }
            last += count;
            func_0016C620(where, iterator(last) - count, copy);
        } else {
            Item *oldLast = last;
            last = func_0016E580(oldLast - count, oldLast, last);
            func_0016CF70(where, iterator(oldLast - count), iterator(oldLast));
            func_0016C620(where, where + count, copy);
        }
    }
}

ItemList::iterator func_0016C650(ItemList::iterator first, ItemList::iterator last,
                                 ItemList::iterator destination, Tag);

// Rides along: the body of src/funcs/func_0016CF70.cpp, the backward copy the insert calls. With it and the loop below
// in view the compiler knows the returned iterator's address is not kept, and gives it the slot of `where`.
ItemList::iterator func_0016CF70(ItemList::iterator first, ItemList::iterator last, ItemList::iterator destination)
{
    return func_0016C650(first, last, destination, Tag());
}

// Rides along: the body of src/funcs/func_0016C650.cpp, the copy loop.
ItemList::iterator func_0016C650(ItemList::iterator first, ItemList::iterator last,
                                 ItemList::iterator destination, Tag)
{
    while (first != last)
        *--destination = *--last;
    return destination;
}
