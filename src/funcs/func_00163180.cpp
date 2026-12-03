void __cdecl operator delete(void *memory) throw();

struct Guid;

// The blocks the object keeps (each with its size first): 0x244 bytes at +0x28, 0x2c bytes at +0x26c (its byte at
// +8 is the kind) and 0x18 bytes at +0x298.
struct State {
    unsigned long size;
    unsigned long words[0x90];
};

struct Caps {
    unsigned long size;
    unsigned long unknown_04;
    unsigned char kind;
    char unknown_09[3];
    unsigned long words[8];
};

struct Format {
    unsigned long size;
    unsigned long words[5];
};

// The object at +0x3b0.
struct Inner {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
};

// The objects in the lists at +0x3c8 and +0x3d8.
struct Entry {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
};

// A std::vector of pointers.
struct EntryList {
    char allocator;
    Entry **first;
    Entry **last;
    Entry **end;

    unsigned int size() const
    {
        return first == 0 ? 0 : last - first;
    }
};

// The class whose table is at 0x1E1968.
struct Object_001E1968 {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual long __stdcall func_001630C0(void *argument);
    virtual long __stdcall func_00163180(void *argument);

    char unknown_04[0xc];
    void *value;
    char unknown_14[0x14];
    State state;
    Caps caps;
    Format format;
    char unknown_2b0[0x100];
    Inner *inner;
    char unknown_3b4[0x10];
    void *other;
    EntryList first;
    EntryList second;
};

// Releases a selected entry, or releases every entry and discards the vector storage.
long __stdcall Object_001E1968::func_00163180(void *argument)
{
    long result;
    if (argument) {
        result = 0x800710d8;
        Entry **entry = second.first;
        Entry **end = second.last;
        for (; entry != end; ++entry) {
            if (*entry == argument) {
                if (*entry) { (*entry)->slot2(); *entry = 0; }
                result = 0;
                break;
            }
        }
    } else {
        for (Entry **entry = second.first; entry != second.last; ++entry) {
            if (*entry) { (*entry)->slot2(); *entry = 0; }
        }
        if (second.first) operator delete(second.first);
        second.first = 0;
        second.last = 0;
        second.end = 0;
        result = 0;
    }
    return result;
}
