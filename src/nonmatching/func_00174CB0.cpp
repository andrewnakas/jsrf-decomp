/* fuzzy: 74.8 */
struct Guid;

void *__stdcall func_0014A838();
void *__stdcall func_001497DC(void *heap, unsigned long flags, unsigned long size);

// MemStream's first interface: the table at 0x1E3EA8.
struct FirstInterface {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall func_00174CB0(void *data, unsigned long size);
};

// MemStream's second interface, at +4: the table at 0x1E3E98.
struct SecondInterface {
    virtual long __stdcall slot0(const Guid &id, void **object);
};

// MemStream, a stream over a block of memory (two interfaces, like MGameSound8).
struct MemStream : FirstInterface, SecondInterface {
    virtual long __stdcall func_00174CB0(void *data, unsigned long size);

    void *outer;
    long references;
    void *data;
    char unknown_14[4];
    __int64 length;
    unsigned __int64 capacity;
    __int64 position;
    int growable;
    int mode;
};

// Slot 3: opens the stream once (0x800401F1 when already open). Over the caller's block: its size as the length and
// capacity, or both unbounded (-1) when the size is zero (mode 1). Without a block: a growable empty stream when the
// size is zero (mode 1), or a block of that size from the heap (mode 3; 0x8007000E when out of memory).
long __stdcall MemStream::func_00174CB0(void *data, unsigned long size)
{
    long result;
    if (mode) {
        result = 0x800401F1;
    } else {
        if (data) {
            mode = 1;
            this->data = data;
            if (size) {
                length = size;
                capacity = length;
            } else {
                length = -1;
                capacity = -1;
            }
            return 0;
        } else if (size) {
            this->data = func_001497DC(func_0014A838(), 0, size);
            if (this->data)
                result = 0;
            else
                result = 0x8007000E;
            if (result >= 0) {
                length = size;
                capacity = length;
                mode = 3;
            }
        } else {
            growable = 1;
            mode = 1;
            return 0;
        }
    }
    return result;
}
