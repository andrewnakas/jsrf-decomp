/* sym: ??0Object_001E3FB0@@QAE@PAUUnknown@@@Z = 0x00177280 */
void *__cdecl operator new(unsigned int size);
void __cdecl operator delete(void *memory) throw();

struct Guid;
struct Unknown;

// The class whose table is at 0x1E3FB0 (0x18 bytes): the inner object of 0x1E3FE4.
struct Object_001E3FB0 {
    Object_001E3FB0(Unknown *outer);
    virtual long __stdcall func_00177190(const Guid &id, void **object);
    virtual unsigned long __stdcall func_00177FE0();
    virtual unsigned long __stdcall func_00165E90();
    virtual long __stdcall func_00176D30(void *argument);

    Unknown *outer;
    long references;
    Unknown *inner;
    unsigned long first;
    unsigned long second;
};

// The class whose table is at 0x1E3FE4: one of the classes the MFile2 factory (0x1E3F1C) creates (0x34 bytes).
struct Object_001E3FE4 {
    virtual long __stdcall func_00177600(const Guid &id, void **object);
    virtual unsigned long __stdcall func_00177FE0();
    virtual unsigned long __stdcall func_0017B6A0();
    virtual long __stdcall func_001772C0(void *argument);

    Unknown *outer;
    long references;
    Object_001E3FB0 *inner;
};

// Slot 3, open: makes the inner object (0x1E3FB0) and opens it with the argument (its slot 3); 0x800401F1 (already
// open) from it counts as success. On failure the inner object is let go again. 0x800401F1 when there already is
// one, 0x8007000E (out of memory) when it cannot be made.
long __stdcall Object_001E3FE4::func_001772C0(void *argument)
{
    long result;
    if (inner)
        result = 0x800401F1;
    else
    {
        Object_001E3FB0 *object = new Object_001E3FB0(0);
        inner = object;
        if (!object)
            result = 0x8007000E;
        else
        {
            result = object->func_00176D30(argument);
            if (result >= 0 || result == 0x800401F1)
                result = 0;
            if (result < 0)
            {
                if (inner)
                {
                    inner->func_00165E90();
                    inner = 0;
                }
            }
        }
    }
    return result;
}
