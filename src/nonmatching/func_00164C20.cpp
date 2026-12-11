/* fuzzy: 91.4 */
void *__cdecl operator new(unsigned int size);
void __cdecl operator delete(void *memory) throw();

// The 0x18-byte records of a list of the class whose table is at 0x1E19E0.
struct Record {
    char unknown[0x18];
};

// The allocator of a vector, and the empty tag the library passes by value to its helpers.
struct Allocator {
};

struct Tag {
};

// A std::vector of them.
struct RecordList {
    // The vector's iterator: a class around the element pointer.
    struct iterator {
        Record *pointer;

        iterator(Record *pointer) : pointer(pointer)
        {
        }
        iterator(const iterator &other) : pointer(other.pointer)
        {
        }
    };

    // The iterator over constant entries the library's copy takes.
    struct const_iterator {
        const Record *pointer;

        const_iterator(const Record *pointer) : pointer(pointer)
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
        return 0xFFFFFFFF / sizeof(Record);
    }

    // Copies the entries from `first` up to `last` into uninitialised storage at `destination`.
    Record *ucopy(const_iterator first, const_iterator last, Record *destination);

    void func_00164C20(iterator where, unsigned int count, const Record &value);
    unsigned int func_00163D80() const;
    void func_00164B80() const;
    Record *func_00164780(const_iterator first, const_iterator last, Record *destination);
    Record *func_001648D0(Record *where, unsigned int count, const Record &value);

    Allocator allocator;
    Record *first;
    Record *last;
    Record *end;
};

// The library's helpers for this vector: the uninitialised copy and fill, the backward copy and the fill of a range.
Record *func_001641B0(RecordList::const_iterator first, RecordList::const_iterator last, Record *destination, Allocator &, Tag);
void func_00164750(Record *first, unsigned int count, const Record &value, Allocator &, Tag);
RecordList::iterator func_00164170(RecordList::iterator first, RecordList::iterator last, RecordList::iterator destination);
void func_00163E40(RecordList::iterator first, RecordList::iterator last, const Record &value);

inline Record *RecordList::ucopy(const_iterator first, const_iterator last, Record *destination)
{
    return func_001641B0(first, last, destination, allocator, Tag());
}

// Inserts `count` copies of `value` before `where` (std::vector's _Insert_n). Without room for them it moves the
// entries to a new block grown by half (or to the size needed), freeing the new block if a copy throws; it throws
// std::length_error (0x164B80) past the largest size.
void RecordList::func_00164C20(iterator where, unsigned int count, const Record &value)
{
    Record copy = value;
    unsigned int room = capacity();
    if (count != 0) {
        if (max_size() - size() < count)
            func_00164B80();
        else if (room < size() + count)
        {
            room = max_size() - room / 2 < room ? 0 : room + room / 2;
            if (room < size() + count)
                room = func_00163D80() + count;
            Record *block = (Record *)operator new(room * sizeof(Record));
            try
            {
                Record *next = ucopy(first, where.pointer, block);
                func_00164750(next, count, copy, allocator, Tag());
                next += count;
                ucopy(where.pointer, last, next);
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
            func_00164780(where.pointer, last, where.pointer + count);
            try
            {
                func_001648D0(last, count - (last - where.pointer), copy);
                last += count;
                func_00163E40(where, last - count, copy);
            } catch (...) {
                throw;
            }
        }
        else
        {
            Record *oldLast = last;
            last = func_00164780(oldLast - count, oldLast, oldLast);
            func_00164170(where, oldLast - count, oldLast);
            func_00163E40(where, where.pointer + count, copy);
        }
    }
}
