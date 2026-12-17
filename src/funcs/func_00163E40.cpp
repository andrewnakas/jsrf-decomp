// The 0x18-byte entries of a list in Object_001E19E0.
struct Record {
    unsigned long words[6];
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
        Record &operator*() const
        {
            return *pointer;
        }
        iterator &operator++()
        {
            ++pointer;
            return *this;
        }
        bool operator!=(const iterator &other) const
        {
            return pointer != other.pointer;
        }
    };

    char allocator;
    Record *first;
    Record *last;
    Record *end;
};

// Stores the value in every entry from `first` up to `last` (the library's fill; 0x164C20 calls it).
void func_00163E40(RecordList::iterator first, RecordList::iterator last, const Record &value)
{
    for (; first != last; ++first)
        *first = value;
}
