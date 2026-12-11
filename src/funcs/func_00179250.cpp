/* sym: ??1Object_001E406C@@UAE@XZ = 0x00179250 */
extern "C" long __cdecl _InterlockedDecrement(long volatile *addend);

struct Guid;

// The controlling object of an aggregate.
struct Unknown {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
};

// A 64-bit value as two words.
struct Pair {
    unsigned long low;
    unsigned long high;
};

// The system library's close, process heap and heap free.
int __stdcall func_00145585(void *handle);
void *__stdcall func_0014A838();
int __stdcall func_0014A821(void *heap, unsigned long flags, void *memory);

// The number of live MFile2 objects.
extern long data_002651BC;

// The class's interface (the table at 0x1E406C). The fields follow it at +4, so the 64-bit ones are not padded.
struct __declspec(novtable) StreamInterface {
    virtual long __stdcall func_00176C10(const Guid &id, void **object);
    virtual unsigned long __stdcall func_00177FE0();
    virtual unsigned long __stdcall func_001766A0();
    virtual long __stdcall func_00178C40(void *argument);
    virtual long __stdcall func_00178F40(void *destination, unsigned long size, unsigned long *read,
                                         unsigned long flags);
    virtual long __stdcall func_00178D80(long offset, int origin);
    virtual long __stdcall func_00176800(unsigned __int64 *position);
    virtual long __stdcall func_00178E00(Pair *size);
    virtual long __stdcall func_001791C0(char *name, unsigned int size);
    virtual long __stdcall func_00179210(const Pair *size);
};

// The class whose table is at 0x1E406C, which the method 0x176D30 of the table 0x1E3FB0 creates (0x158 bytes). It
// has the fields of the MFile2 file object 0x1E3F84 and, at +0x140, an interface it holds; the two tables share
// QueryInterface, AddRef, Release and slots 5 to 9 (the linker folded the identical functions).
struct Object_001E406C : StreamInterface {
    Object_001E406C(Unknown *outer);
    virtual long __stdcall func_00176C10(const Guid &id, void **object);
    virtual unsigned long __stdcall func_00177FE0();
    virtual unsigned long __stdcall func_001766A0();
    virtual long __stdcall func_00178C40(void *argument);
    virtual long __stdcall func_00178F40(void *destination, unsigned long size, unsigned long *read,
                                         unsigned long flags);
    virtual long __stdcall func_00178D80(long offset, int origin);
    virtual long __stdcall func_00176800(unsigned __int64 *position);
    virtual long __stdcall func_00178E00(Pair *size);
    virtual long __stdcall func_001791C0(char *name, unsigned int size);
    virtual long __stdcall func_00179210(const Pair *size);

    virtual ~Object_001E406C();

    Unknown *outer;
    long references;
    void *file;
    unsigned __int64 size;
    unsigned __int64 position;
    void *buffer;
    unsigned long bufferSize;
    unsigned long unknown_28;
    unsigned long unknown_2c;
    unsigned long unknown_30;
    unsigned long unknown_34;
    char name[0x100];
    unsigned long unknown_138;
    unsigned long unknown_13c;
    Unknown *held;
    unsigned long unknown_144[5];
};

// Destructor (called by the deleting destructor 0x179330): lets go of the held interface, frees the buffer, closes
// the file, lets go of the controlling object and counts the object out.
Object_001E406C::~Object_001E406C()
{
    if (held) {
        held->slot2();
        held = 0;
    }
    if (buffer) {
        func_0014A821(func_0014A838(), 0, buffer);
        buffer = 0;
    }
    if (file != (void *)-1)
        func_00145585(file);
    if (outer) {
        outer->slot2();
        outer = 0;
    }
    _InterlockedDecrement(&data_002651BC);
}
