// The 0x244-byte entries of a list in MGameInput8.
struct Info {
    char unknown[0x244];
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
        Info &operator*() const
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
    Info *first;
    Info *last;
    Info *end;
};

// Assigns `value` to every entry from `first` up to `last` (called by 0x1612B0).
void func_00160110(InfoList::iterator first, InfoList::iterator last, const Info &value)
{
    for (; first != last; ++first)
        *first = value;
}
