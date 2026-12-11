/* fuzzy: 68.4 */
extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);

struct Guid;

// What a read with flag 0x20 delivers to instead of a buffer: slot 5 takes the bytes.
struct Target {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual long __stdcall slot5(const void *data, unsigned long size, unsigned long unknown, unsigned long flags);
};

// MemStream's first interface: the table at 0x1E3EA8.
struct FirstInterface {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual long __stdcall func_00175900(void *buffer, unsigned long size, unsigned long *read, unsigned long flags);
    virtual void slot5();
    virtual long __stdcall func_00174F60(long offset, int origin);
};

// MemStream's second interface, at +4: the table at 0x1E3E98.
struct SecondInterface {
    virtual long __stdcall slot0(const Guid &id, void **object);
};

// MemStream, a stream over a block of memory (two interfaces, like MGameSound8).
struct MemStream : FirstInterface, SecondInterface {
    virtual long __stdcall func_00175900(void *buffer, unsigned long size, unsigned long *read, unsigned long flags);

    long __stdcall func_001754C0(void *buffer, unsigned long size, unsigned long *done, unsigned long count);
    long __stdcall func_001756E0(void *buffer, unsigned long size, unsigned long *done, unsigned long count);

    void *outer;
    long references;
    void *data;
    unsigned long unknown_14;
    __int64 length;
    unsigned __int64 capacity;
    __int64 position;
    int growable;
    int mode;
    unsigned long loops;
    unsigned long loop;
    __int64 loopStart;
    unsigned __int64 loopEnd;
    unsigned long unknown_50;
    unsigned long unknown_54;
    unsigned long unknown_58;
    unsigned long unknown_5c;
    bool fill;
};

// Slot 4, read: copies up to `size` bytes from the position (0x1754C0, or 0x1756E0 into a Target with flag 0x20).
// Flag 8 seeks to the start first; flag 4 loops: whenever the read reaches the loop end (+0x48, else the
// capacity) the position goes back to the loop start (+0x40), up to +0x38 times (-1: forever). With flag 0x10 a
// short read is padded with the byte at +0x60. The count stored is always `size`.
long __stdcall MemStream::func_00175900(void *buffer, unsigned long size, unsigned long *read, unsigned long flags)
{
    if (mode) {
        if (buffer && size) {
            unsigned long done = 0;
            int wrapped;
            if (flags & 8)
                func_00174F60(0, 0);
            unsigned long target;
            if (flags & 4) {
                int more = 1;
                target = flags & 0x20;
                do {
                    wrapped = 0;
                    unsigned long count;
                    if (loops != 0xffffffff && loop >= loops) {
                        count = size - done;
                        more = 0;
                    } else {
                        unsigned __int64 end = loopEnd;
                        if (!end)
                            end = capacity;
                        if ((unsigned __int64)size - done + position >= end) {
                            count = (unsigned long)(end - position);
                            wrapped = 1;
                        } else
                            count = size - done;
                    }
                    if (target)
                        func_001756E0(buffer, size, &done, count);
                    else
                        func_001754C0(buffer, size, &done, count);
                    if (wrapped) {
                        ++loop;
                        position = loopStart;
                    }
                } while (more && done < size);
            } else {
                target = flags & 0x20;
                if (target)
                    func_001756E0(buffer, size, &done, size);
                else
                    func_001754C0(buffer, size, &done, size);
            }
            if ((flags & 0x10) && done < size) {
                unsigned long rest = size - done;
                if (target)
                    ((Target *)buffer)->slot5(&fill, rest, 0, 0x10);
                else
                    memset((char *)buffer + done, fill, rest);
            }
            if (read)
                *read = size;
            return 0;
        }
        return 0x80070057;
    }
    return 0x800401F0;
}
