/* sym: ??0exception@@QAE@ABV0@@Z = 0x0017D643 */
/* sym: ??1exception@@UAE@XZ = 0x0017D692 */
/* sym: ?func_0017D6A8@logic_error@std@@UBEPBDXZ = 0x001608A0 */
/* sym: ??_7type_info@@6B@ = 0x001E42A0 */
/* sym: ??0logic_error@std@@QAE@ABUString@@@Z = 0x00160E20 */
/* sym: ??0logic_error@std@@QAE@ABV01@@Z = 0x00160F80 */
void *__cdecl operator new(unsigned int size);
void __cdecl operator delete(void *memory) throw();

// The objects in the list at +0x10 of the MEvent class (table 0x1E4130).
struct Listener {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual long __stdcall slot4(void **handle);

    void *event()
    {
        void *handle;
        slot4(&handle);
        return handle;
    }
};

struct Allocator {
};

struct Tag {
};

struct ListenerList {
    struct iterator {
        Listener **pointer;

        iterator(Listener **pointer) : pointer(pointer)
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

    ListenerList()
    {
        first = 0;
        last = 0;
        end = 0;
    }
    ~ListenerList()
    {
        tidy();
    }
    void tidy()
    {
        if (first)
            operator delete(first);
        first = 0;
        last = 0;
        end = 0;
    }
    iterator begin()
    {
        return iterator(first);
    }
    iterator end_()
    {
        return iterator(last);
    }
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
    Listener **ucopy(iterator from, iterator to, Listener **destination);
    void func_00179F00() const;
    Listener **func_0016A570(iterator first, iterator last, Listener **destination);
    Listener **func_00179D80(Listener **where, unsigned int count, Listener *const &value);
    void func_0017B0D0(unsigned int count, Listener *value);
    iterator func_00160AA0(iterator from, iterator to);
    void func_0017A000(iterator where, unsigned int count, Listener *const &value);

    Allocator allocator;
    Listener **first;
    Listener **last;
    Listener **end;
};

Listener **func_0017AB40(ListenerList::iterator first, ListenerList::iterator last, Listener **destination,
                           Allocator &, Tag);
void func_0017ABC0(void **first, unsigned int count, void *const &value, Allocator &, Tag);
ListenerList::iterator func_0017AB10(ListenerList::iterator first, ListenerList::iterator last,
                                       ListenerList::iterator destination);
void func_00179B60(ListenerList::iterator first, ListenerList::iterator last, Listener *const &value) throw();

inline Listener **ListenerList::ucopy(iterator from, iterator to, Listener **destination)
{
    return func_0017AB40(from, to, destination, allocator, Tag());
}

extern void (__stdcall *data_001C4064)(void *);
extern void (__stdcall *data_001C4060)(void *);
unsigned long __stdcall func_00145C8C(unsigned long, void **, int, unsigned long);
unsigned long __stdcall func_00145BA8(unsigned long, Listener **, int, unsigned long, int);

struct AlertableWorker {
    char unknown_00[0x14];
    int all;
    char unknown_18[8];
    char section[0x1c];
    void *signal;
    ListenerList clients;
    long __stdcall func_0017BAB0(unsigned long *);
};
// Takes a snapshot of registered event handles under the lock, then waits for a client. The bodies that follow ride
// along: VC7 keeps `first` in ebx across the calls and hands it to operator delete only when it sees that no function
// in the chain below the resize 0x17B0D0 keeps the address of `handles`.
long __stdcall AlertableWorker::func_0017BAB0(unsigned long *index)
{
    long result;
    if (clients.size()) {
        Listener **entry = clients.begin().pointer;
        ListenerList handles;
        data_001C4064(section);
        unsigned int count = clients.size();
        handles.func_0017B0D0(count, 0);
        Listener **first = handles.begin().pointer;
        Listener **last = handles.end_().pointer;
        for (Listener **at = first; at != last; ++at, ++entry) {
            *at = (Listener *)(*entry)->event();
        }
        data_001C4060(section);
        unsigned long wait = func_00145BA8((first == 0 ? 0 : last - first), first, all, -1, 1);
        if (wait <= (first == 0 ? 0 : last - first)) {
            if (index) *index = wait;
            result = 0;
        } else {
            result = wait == 0xc0 ? 1 : 0x80004005;
        }
    } else result = 0x800401f0;
    return result;
}

extern "C" unsigned int __cdecl strlen(const char *text);

// A std::string: the characters live in the 16-byte buffer while they fit (fewer than 16 reserved).
struct String {
    String(const char *text)
    {
        tidy();
        func_00160B90(text, strlen(text));
    }
    ~String()
    {
        if (reserved >= 16)
            operator delete(text.pointer);
        tidy();
    }
    char *pointer()
    {
        return reserved >= 16 ? text.pointer : text.buffer;
    }
    void tidy()
    {
        reserved = 15;
        pointer()[size = 0] = 0;
    }
    String &func_00160B90(const char *text, unsigned int size);

    char allocator;
    union {
        char buffer[16];
        char *pointer;
    } text;
    unsigned int size;
    unsigned int reserved;
};

// The executable names these classes in its exception type descriptors (".?AVexception@@" at 0x22EA1C,
// ".?AVlogic_error@std@@" at 0x22EA34, ".?AVlength_error@std@@" at 0x22EA54). exception is the C runtime's
// (0x17D632 ...); std::logic_error's table is at 0x1E18F4, std::length_error's at 0x1E194C.
class exception {
public:
    exception(const exception &other);
    virtual ~exception();
    virtual const char *func_0017D6A8() const;

private:
    const char *message;
    int ownsMessage;
};

namespace std {

class logic_error : public exception {
public:
    logic_error(const String &message);
    logic_error(const logic_error &other);
    virtual ~logic_error()
    {
    }
    virtual const char *func_0017D6A8() const;

private:
    String message;
};

class length_error : public logic_error {
public:
    length_error(const String &message) : logic_error(message)
    {
    }
};

}

// Rides along: the body of src/funcs/func_0017B0D0.cpp. Resizes the vector to `count` pointers: appends copies of `value` (through the insert 0x17A000) or erases the
// pointers past `count` (0x160AA0, the same function as the other vectors' erase).
void ListenerList::func_0017B0D0(unsigned int count, Listener *value)
{
    if (size() < count)
        func_0017A000(end_(), count - size(), value);
    else if (count < size())
        func_00160AA0(begin() + count, end_());
}

// Rides along: the body of src/funcs/func_0017A000.cpp. Inserts count copies of value before where (std::vector::insert of pointers): grows the block by half
// when it is full, otherwise shifts the tail up and fills the gap.
void ListenerList::func_0017A000(iterator where, unsigned int count, Listener *const &value)
{
    Listener *copy = value;
    unsigned int cap = capacity();
    if (count != 0) {
        if (max_size() - size() < count) {
            func_00179F00();
        } else if (cap < size() + count) {
            cap = max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
            if (cap < size() + count)
                cap = size() + count;
            Listener **block = (Listener **)operator new(cap * sizeof(Listener *));
            Listener **next = block;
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
inline ListenerList::iterator copy_backward(ListenerList::iterator first, ListenerList::iterator last,
                                            ListenerList::iterator destination)
{
    while (first.pointer != last.pointer)
        *--destination.pointer = *--last.pointer;
    return destination;
}

// Rides along: the body of src/funcs/func_0017AB10.cpp, instantiated for ListenerList. Copies the pointers from
// `first` up to `last` backwards so that the copy ends at `destination`, and returns the start of the copy: the
// library's copy_backward. The linker folded the same function for all six vectors of pointers here into this one
// (their inserts 0x161010, 0x163430, 0x1690C0, 0x16A790, 0x17A000 and 0x17ADB0 call it).
ListenerList::iterator func_0017AB10(ListenerList::iterator first, ListenerList::iterator last,
                                     ListenerList::iterator destination)
{
    return copy_backward(first, last, destination);
}

// Copies the pointers from `first` up to `last` to `destination` and returns the end of the copy.
inline Listener **copy(ListenerList::iterator first, ListenerList::iterator last, Listener **destination)
{
    for (; first.pointer != last.pointer; ++destination, ++first.pointer)
        *destination = *first.pointer;
    return destination;
}

// Rides along: the body of src/funcs/func_00160AA0.cpp, instantiated for ListenerList (the erase).
ListenerList::iterator ListenerList::func_00160AA0(iterator from, iterator to)
{
    if (from.pointer != to.pointer)
        last = copy(to, iterator(last), from.pointer);
    return from;
}

// Rides along: the body of src/funcs/func_0016A570.cpp, instantiated for ListenerList (the uninitialised copy).
Listener **ListenerList::func_0016A570(iterator first, iterator last, Listener **destination)
{
    return func_0017AB40(first, last, destination, allocator, Tag());
}

// Rides along: the body of src/funcs/func_00179D80.cpp, instantiated for ListenerList (the uninitialised fill).
Listener **ListenerList::func_00179D80(Listener **where, unsigned int count, Listener *const &value)
{
    func_0017ABC0((void **)where, count, reinterpret_cast<void *const &>(value), allocator, Tag());
    return where + count;
}

// Rides along: the body of src/funcs/func_00179B60.cpp, instantiated for ListenerList (the fill).
void func_00179B60(ListenerList::iterator first, ListenerList::iterator last, Listener *const &value) throw()
{
    for (; first.pointer != last.pointer; ++first.pointer)
        *first.pointer = value;
}

// Rides along: the body of src/funcs/func_0017AB40.cpp, instantiated for ListenerList.
Listener **func_0017AB40(ListenerList::iterator first, ListenerList::iterator last, Listener **destination,
                         Allocator &, Tag)
{
    try {
        for (; first.pointer != last.pointer; ++destination, ++first.pointer) {
            if (destination)
                *destination = *first.pointer;
        }
    } catch (...) {
        throw;
    }
    return destination;
}

// Rides along: the body of src/funcs/func_0017ABC0.cpp.
void func_0017ABC0(void **first, unsigned int count, void *const &value, Allocator &, Tag)
{
    try {
        for (; 0 < count; --count, ++first) {
            if (first)
                *first = value;
        }
    } catch (...) {
        throw;
    }
}

// Rides along: the body of src/funcs/func_00179F00.cpp. Throws std::length_error("vector<T> too long"): the vector cannot grow that far.
void ListenerList::func_00179F00() const
{
    throw std::length_error(String("vector<T> too long"));
}
