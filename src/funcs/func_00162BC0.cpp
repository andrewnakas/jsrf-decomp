struct Guid;

// What slot 4 of the object at +0x20 fills (0x1c bytes).
struct Frame {
    unsigned long unknown_00[3];
    unsigned char *values;
    unsigned long offset;
    unsigned long unknown_14[2];
};

// The object at +0x20.
struct Source {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual long __stdcall slot4(Frame *frame);
    virtual long __stdcall slot5(void *state);
};

// The input device at +0x3b0.
struct Device {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8();
    virtual long __stdcall slot9(unsigned long size, void *state);
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual long __stdcall slot13(void *context, unsigned long level);
};

// The objects in the vectors at +0x3c8 and +0x3d8.
struct Entry {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual long __stdcall slot6(unsigned long value, unsigned long where);

    char unknown_04[0x24];
    long index;
    unsigned long flags;
};

// A std::vector of pointers.
struct EntryList {
    char allocator;
    Entry **first;
    Entry **last;
    Entry **end;
};

// The class whose table is at 0x1E1968 (29 slots; the destructor is the last).
struct Object_001E1968 {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual long __stdcall func_00162C60();

    long __stdcall func_00162BC0();

    void *outer;
    long references;
    unsigned long unknown_0c;
    void *context;
    char unknown_14[8];
    unsigned char **tables;
    Source *source;
    char unknown_24[0x280];
    unsigned long stateSize;
    char unknown_2a8[8];
    unsigned long state[0x40];
    Device *device;
    char unknown_3b4[0x10];
    unsigned long level;
    EntryList first;
    EntryList second;
};

// Reads a frame from the source and hands each entry of the second list with an index its value: the byte (flags
// 0x4 or 0x8) or the word at the index in the frame's values, and the word at the frame's offset in the index's table.
long __stdcall Object_001E1968::func_00162BC0()
{
    Frame frame;
    long result = source->slot4(&frame);
    if (result >= 0)
    {
        unsigned char *values = frame.values;
        unsigned long offset = frame.offset;
        EntryList &list = second;
        for (Entry **at = list.first; at != list.last; ++at)
        {
            Entry *entry = *at;
            if (entry && entry->index != -1)
            {
                // FAKEMATCH: the arms are the same here and in the byte case below. The extra uses of `values` and
                // `offset` give them esi (0x00162BEF) and edi (0x00162BF3), and `result` ebx (0x00162BD9), as in
                // retail; without them the compiler hands these registers out differently.
                unsigned char *row = tables[entry->index];
                unsigned long where;
                if (offset && values)
                    where = *(unsigned long *)(row + offset);
                else
                    where = *(unsigned long *)(row + offset);
                unsigned long value;
                if (entry->flags & 0xc)
                {
                    if (offset && values)
                        value = values[entry->index];
                    else
                        value = values[entry->index];
                }
                else
                {
                    value = *(unsigned long *)(values + entry->index);
                }
                entry->slot6(value, where);
            }
        }
    }
    return result;
}
