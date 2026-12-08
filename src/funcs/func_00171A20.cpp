struct SoundBuffer;
long __stdcall func_0019F230(SoundBuffer *buffer, unsigned long offset, unsigned long bytes, void **ptr1,
                             unsigned long *bytes1, void **ptr2, unsigned long *bytes2, unsigned long flags);
struct SoundBuffer {
    long lock(unsigned long offset, unsigned long bytes, void **ptr1, unsigned long *bytes1, void **ptr2,
              unsigned long *bytes2, unsigned long flags)
    {
        return func_0019F230(this, offset, bytes, ptr1, bytes1, ptr2, bytes2, flags);
    }
};

struct Source {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual long __stdcall slot4(void *buffer, unsigned long size, unsigned long *read, unsigned long flags);
    virtual void slot5();
    virtual long __stdcall slot6(unsigned __int64 *position);
};

#pragma pack(push, 4)
struct Record {
    unsigned __int64 start;
    unsigned __int64 end;
    unsigned long unknown_10;
    Source *source;
};
#pragma pack(pop)

struct Object_001E3C08 {
    virtual void slot0();

    long __stdcall func_00170A50();
    long __stdcall func_00171A20(unsigned long value);

    char unknown_04[0xc];
    SoundBuffer *buffer;
    char unknown_14[0x10c];
    unsigned long blockSize;
    void *lockPtr;
    unsigned long lockSize;
    Source *source;
    char unknown_130[0x250];
    unsigned long caps;
    unsigned long unknown_384;
    Record records[2];
    unsigned long currentSlot;
    char unknown_3bc[0x20];
    unsigned long pendingSize;
    unsigned long bytesRead;
};

// Locks a streaming buffer slot, starts reading from the source into it, and finishes immediately if synchronous.
long __stdcall Object_001E3C08::func_00171A20(unsigned long value)
{
    long result;
    if (caps & 4) {
        result = 0x80004005;
    } else {
        unsigned __int64 pos;
        result = source->slot6(&pos);
        if (result >= 0) {
            unsigned long offset = blockSize * value;
            currentSlot = value;
            records[value].start = pos;
            records[value].end = pos + blockSize;
            records[value].unknown_10 = 0;
            records[value].source = source;
            result = buffer->lock(offset, blockSize, &lockPtr, &lockSize, 0, 0, 0);
            if (result >= 0) {
                unsigned long flags = 0x22;
                pendingSize = lockSize;
                bytesRead = 0;
                if (caps & 0x10)
                    flags = 2;
                result = source->slot4(lockPtr, lockSize, &bytesRead, flags);
                caps |= 4;
                if (result >= 0)
                    func_00170A50();
            }
        }
    }
    return result;
}
