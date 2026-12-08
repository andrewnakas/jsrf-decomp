extern "C" void *__cdecl memcpy(void *destination, const void *source, unsigned int size);
void *__stdcall func_0014A838();
void *__stdcall func_001497DC(void *heap, unsigned long flags, unsigned long size);
int __stdcall func_0014A821(void *heap, unsigned long flags, void *memory);

struct FirstInterface {
    virtual void firstSlot0();
};
struct SecondInterface {
    virtual void secondSlot0();
};

struct MemStream : FirstInterface, SecondInterface {
    virtual long __stdcall func_00175070(void *argument);

    void *outer;
    long references;
    void *data;
    unsigned long unknown_14;
    unsigned __int64 length;
    unsigned __int64 capacity;
    __int64 position;
    int growable;
    int mode;
};

// Resizes the memory stream's logical capacity, growing the heap buffer when allowed.
long __stdcall MemStream::func_00175070(void *argument)
{
    if (mode) {
        unsigned __int64 *size = (unsigned __int64 *)argument;
        if (*size > capacity) {
            if (*size > length) {
                if (growable & 1) {
                    void *block = func_001497DC(func_0014A838(), 0, (unsigned long)*size);
                    if (!block)
                        return 0x8007000e;
                    memcpy(block, data, (unsigned long)capacity);
                    if (data) {
                        func_0014A821(func_0014A838(), 0, data);
                        data = 0;
                    }
                    capacity = length = *size;
                    data = block;
                    return 0;
                }
                return 0x80004005;
            }
            capacity = *size;
        } else if (*size < capacity) {
            capacity = *size;
        }
        return 0;
    }
    return 0x800401f0;
}
