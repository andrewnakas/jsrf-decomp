/* sym: ??0Object_001E1FE4@@QAE@PAUUnknown@@@Z = 0x001654E0 */
void *__cdecl operator new(unsigned int size);
void __cdecl operator delete(void *memory) throw();

struct Guid;
struct Unknown;

// A block of 0x13c bytes whose first word is its size: the description of one of a device's objects.
struct Info {
    unsigned long size;
    char data[0x138];
};

// An object of an input device: what the lists of 0x1E1968 hold.
struct Entry {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall slot3(const Info *info);
};

// The class whose table is at 0x1E1FE4 (0x150 bytes): the device objects 0x1E1968 makes.
struct Object_001E1FE4 : Entry {
    Object_001E1FE4(Unknown *outer);

    Unknown *outer;
    long references;
    int first;
    int second;
    Info info;
};

// A std::vector of pointers.
struct EntryList {
    void func_001637B0(Entry *const &value);

    char allocator;
    Entry **first;
    Entry **last;
    Entry **end;
};

// The input class whose table is at 0x1E1968: the device's objects are kept in the list at +0x3d8.
struct Object_001E1968 {
    char unknown_00[0x3d8];
    EntryList second;
};

// Initialises a new object of the device from its description and adds it to the list of the 0x1E1968 object, or
// releases it if that fails. Returns the initialisation's result, or E_OUTOFMEMORY if there is no object.
inline long addObject(Object_001E1968 *self, Object_001E1FE4 *object, const Info *instance)
{
    Entry *entry = object;
    long result;
    if (!object)
        result = 0x8007000E;
    else {
        result = object->slot3(instance);
        if (result >= 0)
            self->second.func_001637B0(entry);
        else
            object->slot2();
    }
    return result;
}

// The callback the device's object enumeration calls for each object: makes an 0x1E1FE4 object for it and adds it
// to the list at +0x3d8 of the 0x1E1968 object given as the context. Returns whether that worked (nonzero goes on).
int __stdcall func_00163820(const Info *instance, void *context)
{
    return addObject((Object_001E1968 *)context, new Object_001E1FE4(0), instance) >= 0;
}
