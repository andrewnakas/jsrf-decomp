/* fuzzy: 91.5 */
void *__cdecl operator new(unsigned int size);
void __cdecl operator delete(void *memory) throw();

// The objects in the voices' lists (the class whose table is at 0x1E3B00).
struct Buffer;

// The allocator of a vector, and the empty tag the library passes by value to its helpers.
struct Allocator {
};

struct Tag {
};

// A std::vector of pointers (a voice's list at +0x10, and the elements of the list at +0x20).
struct BufferList {
    BufferList()
    {
        first = 0;
        last = 0;
        end = 0;
    }
    BufferList(const BufferList &other);
    ~BufferList()
    {
        if (first)
            operator delete(first);
        first = 0;
        last = 0;
        end = 0;
    }
    BufferList &operator=(const BufferList &other);
    void func_0016A680() const;

    Allocator allocator;
    Buffer **first;
    Buffer **last;
    Buffer **end;
};
// A std::vector of those lists (a voice's list at +0x20).
struct GroupList {
    // The vector's iterator: a class around the element pointer.
    struct iterator {
        BufferList *pointer;

        iterator(BufferList *pointer) : pointer(pointer)
        {
        }
        iterator(const iterator &other) : pointer(other.pointer)
        {
        }
    };

    // The vector's iterator over constant lists: a class around the element pointer.
    struct const_iterator {
        const BufferList *pointer;

        const_iterator(const BufferList *pointer) : pointer(pointer)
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
        return 0x0fffffff;
    }
    BufferList *ucopy(const_iterator from, const_iterator to, BufferList *destination);
    void func_0016AF60(BufferList *first, BufferList *last);
    BufferList *func_0016B060(const_iterator first, const_iterator last, BufferList *destination);
    BufferList *func_0016B0D0(BufferList *where, unsigned int count, const BufferList &value);
    void func_0016B2D0(iterator where, unsigned int count, const BufferList &value);

    Allocator allocator;
    BufferList *first;
    BufferList *last;
    BufferList *end;
};

BufferList *func_0016ADC0(GroupList::const_iterator first, GroupList::const_iterator last, BufferList *destination,
                          Allocator &, Tag);
void func_0016AF80(BufferList *first, unsigned int count, const BufferList &value, Allocator &allocator, Tag);
void func_0016AC50(BufferList *first, BufferList *last, Allocator &, Tag) throw();
GroupList::iterator func_0016AD80(GroupList::iterator first, GroupList::iterator last, GroupList::iterator destination);
void func_0016AD50(BufferList *first, BufferList *last, const BufferList &value);

inline BufferList *GroupList::ucopy(const_iterator from, const_iterator to, BufferList *destination)
{
    return func_0016ADC0(from, to, destination, allocator, Tag());
}

// Inserts `count` copies of `value` before `where` (std::vector::insert): when the block is full, copies the lists
// into a new block half as large again (destroying and freeing the old one); otherwise moves the tail up by `count`
// and assigns `value` to the gap, copy-constructing the part past the old end.
void GroupList::func_0016B2D0(iterator where, unsigned int count, const BufferList &value)
{
    BufferList copy(value);
    unsigned int cap = capacity();
    if (count != 0) {
        if (max_size() - size() < count) {
            // The vector's length error: the same code as the BufferList's, folded into it by the linker.
            reinterpret_cast<const BufferList *>(this)->func_0016A680();
        } else if (cap < size() + count) {
            cap = max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
            if (cap < size() + count)
                cap = size() + count;
            BufferList *block = (BufferList *)operator new(cap * sizeof(BufferList));
            BufferList *next = block;
            try {
                next = ucopy(const_iterator(first), const_iterator(where.pointer), block);
                func_0016AF80(next, count, copy, allocator, Tag());
                next += count;
                ucopy(const_iterator(where.pointer), const_iterator(last), next);
            } catch (...) {
                func_0016AF60(block, next);
                operator delete(block);
                throw;
            }
            count += size();
            if (first != 0) {
                func_0016AC50(first, last, allocator, Tag());
                operator delete(first);
            }
            end = block + cap;
            last = block + count;
            first = block;
        } else if ((unsigned int)(last - where.pointer) < count) {
            func_0016B060(const_iterator(where.pointer), const_iterator(last), where.pointer + count);
            try {
                func_0016B0D0(last, count - (last - where.pointer), copy);
            } catch (...) {
                func_0016AF60(where.pointer + count, last + count);
                throw;
            }
            last += count;
            func_0016AD50(where.pointer, last - count, copy);
        } else {
            BufferList *oldLast = last;
            last = func_0016B060(const_iterator(oldLast - count), const_iterator(oldLast), last);
            func_0016AD80(where, iterator(oldLast - count), iterator(oldLast));
            func_0016AD50(where.pointer, where.pointer + count, copy);
        }
    }
}
