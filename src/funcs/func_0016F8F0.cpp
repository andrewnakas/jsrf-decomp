/* sym: ??0Object_001E3C80@@QAE@PAUUnknown@@@Z = 0x00172BE0 */
/* const: 0x307f8 */
extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);
void *operator new(unsigned int size);
void operator delete(void *memory);

struct Guid;
struct Caps;

// The controlling object of an aggregate.
struct Unknown {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
};

// The 0x30-byte object made at +0x960 (constructor 0x172BE0); its slot 3 attaches it to the owner.
struct Object_001E3C80 {
    Object_001E3C80(Unknown *outer);
    virtual long __stdcall func_00172B50(const Guid &id, void **object);
    virtual unsigned long __stdcall func_00177FE0();
    virtual unsigned long __stdcall func_00165570();
    virtual long __stdcall func_00172820(void *handle);

    char unknown_04[0x2c];
};

// The 0x4c-byte block: its size first.
struct Block_4c {
    unsigned long size;
    unsigned long unknown_04[0x12];
};

// The 0x24-byte block.
struct Block_24 {
    unsigned long unknown_00[9];
};

// The 0x354-byte block: its size and flags first.
struct Block_354 {
    unsigned long size;
    unsigned long flags;
    unsigned long unknown_08[0xd3];
};

// The 0x48-byte description handed to the held object (slot 6) and to slot 7.
struct StreamDescription {
    unsigned long size;
    unsigned long flags;
    unsigned long unknown_08[0xb];
    unsigned long unknown_34;
    unsigned long unknown_38;
    Block_24 *block_24;
    Block_354 *block_354;
    Block_4c *block_4c;
};

// The object the description holds (+0x29c) with flag 0x8000.
struct Held {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual long __stdcall slot6(StreamDescription *description);
};

// The description at +0x28c: its flags, the held object and, at +0x4c0 / +0x4c4, the buffer flags and count.
struct Description {
    unsigned long unknown_00;
    unsigned long flags;
    unsigned long unknown_08[2];
    Held *object;
    char unknown_14[0x220];
    unsigned long flags_234;
    unsigned int count;
};

struct Buffer;

// A std::vector of buffer pointers (resize: 0x16ACD0).
struct BufferList {
    void func_0016ACD0(unsigned int count, Buffer *value);

    char allocator;
    Buffer **first;
    Buffer **last;
    Buffer **end;
};

// The class whose table is at 0x1E3B90 (its first 15 slots).
struct Object_001E3B90 {
    virtual long __stdcall func_00170170(const Guid &id, void **object);
    virtual unsigned long __stdcall func_00177FE0();
    virtual unsigned long __stdcall func_0016FCE0();
    virtual long __stdcall func_0016FAD0(void *argument);
    virtual long __stdcall func_0016B810(Caps *caps);
    virtual long __stdcall func_0016F390(void *argument);
    virtual long __stdcall func_0016BAE0(void *argument);
    virtual long __stdcall func_0016D300(void *argument);
    virtual long __stdcall func_0016CFF0();
    virtual long __stdcall func_0016B7B0(unsigned long *value);
    virtual long __stdcall func_0016F4B0(unsigned long flags);
    virtual long __stdcall func_0016E3C0(void *argument);
    virtual long __stdcall func_0016C310(void *argument1, void *argument2);
    virtual long __stdcall func_0016C580(unsigned long value1, unsigned long value2);
    virtual long __stdcall func_0016F8F0();

    Unknown *outer;
    long references;
    void *sound;
    void *buffer;
    char unknown_14[0x278];
    Description description;
    char unknown_4c8[0xc];
    BufferList buffers;
    char unknown_4e4[0x47c];
    Object_001E3C80 *child;
};

long __stdcall func_0016C6A0(Object_001E3B90 *self);
long __stdcall func_0016BAA0(Object_001E3B90 *self);

// Slot 14: creates the object at +0x960 and attaches it (its slot 3), then runs 0x16C6A0 and 0x16BAA0. With flag
// 0x8000 in the description hands a zeroed stream description (with its three blocks) to the held object (slot 6)
// and to slot 7; otherwise, with flag 0x10 at +0x4c0, sizes the buffer list to the count at +0x4c4 and passes each
// entry to slot 5, returning the last result. 0x80004005 when +0x10 is already set.
long __stdcall Object_001E3B90::func_0016F8F0()
{
    if (buffer)
        return 0x80004005;
    child = new Object_001E3C80(0);
    child->func_00172820(this);
    long result = func_0016C6A0(this);
    if (result < 0)
        return result;
    result = func_0016BAA0(this);
    if (result < 0)
        return result;
    if (description.flags & 0x8000) {
        StreamDescription streamDescription;
        Block_24 block_24;
        Block_4c block_4c;
        Block_354 block_354;
        memset(&block_4c, 0, sizeof(block_4c));
        memset(&block_354, 0, sizeof(block_354));
        memset(&block_24, 0, sizeof(block_24));
        memset(&streamDescription, 0, sizeof(streamDescription));
        block_4c.size = sizeof(block_4c);
        block_354.size = sizeof(block_354);
        block_354.flags = 0x80038000;
        streamDescription.size = sizeof(streamDescription);
        streamDescription.flags = 0x307f8;
        streamDescription.block_4c = &block_4c;
        streamDescription.block_354 = &block_354;
        streamDescription.block_24 = &block_24;
        streamDescription.unknown_38 = 0x1ff;
        streamDescription.unknown_34 = 3;
        description.object->slot6(&streamDescription);
        func_0016D300(&streamDescription);
    } else if (description.flags_234 & 0x10) {
        buffers.func_0016ACD0(description.count, 0);
        unsigned int i = 0;
        if (i < description.count) {
            long status;
            do {
                Buffer **entry = &buffers.first[i];
                status = func_0016F390(entry);
                i++;
            } while (i < description.count);
            return status;
        }
    }
    return result;
}
