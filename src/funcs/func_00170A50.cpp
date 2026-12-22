extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);

struct SoundBuffer;

// DirectSound's library code: the buffer's Unlock and GetStatus.
long __stdcall func_0019E4F2(SoundBuffer *buffer, void *pointer1, unsigned long bytes1, void *pointer2,
                             unsigned long bytes2);
long __stdcall func_0019F1D8(SoundBuffer *buffer, unsigned long *status);

// The wave format (its block alignment at +0xc).
struct Format {
    unsigned short tag;
    unsigned short channels;
    unsigned long rate;
    unsigned long bytesPerSecond;
    unsigned short blockAlign;
    unsigned short bitsPerSample;
};

// The 0x30-byte information the source's slot 11 fills in (its size first; the fill byte at +0x20).
struct Information {
    unsigned long size;
    unsigned long flags;
    unsigned long unknown_08[6];
    unsigned char fill;
    unsigned char unknown_21[0xf];
};

// The source of the stream.
struct Source {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual long __stdcall slot4(void *buffer, unsigned long size, unsigned long *read, unsigned long flags);
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual long __stdcall slot11(Information *information);
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual long __stdcall slot15(void *argument);
};

#pragma pack(push, 4)
// A record of the read into each half of the buffer.
struct Record {
    unsigned __int64 start;
    unsigned __int64 end;
    unsigned long done;
    Source *source;
};
#pragma pack(pop)

// The class whose table is at 0x1E3C08.
struct Object_001E3C08 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual long __stdcall slot23(void *argument);

    long __stdcall func_00170A50();

    char unknown_04[0xc];
    SoundBuffer *buffer;
    char unknown_14[0xe0];
    Format *format;
    char unknown_f8[0x2c];
    unsigned char *lockPtr;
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

static __forceinline long unlock(SoundBuffer * a0, void * a1, unsigned long  a2) { return func_0019E4F2(a0, a1, a2, 0, 0); }
// Finishes the read into the locked part of the buffer (flag 4): asks the source (slot 15) whether it is done; while
// bytes are still due, reads them (slot 4, the flags 0x22, or 0x12 / 0x16 when slot 23 says 1: 0x16 for flag 2,
// otherwise with flag 0x10 set when flag 1 is set and the buffer is not playing), first padding to a whole block
// with the source's fill byte; 0 when the source reports 0x8000000A (pending). Then unlocks the buffer, marks the
// record of the current half done and clears the lock and flag 4. 0x800401F0 without a buffer.
long __stdcall Object_001E3C08::func_00170A50()
{
    long result;
    if (buffer) {
        if (!(caps & 4))
            return 0;
        result = source->slot15(0);
        if (result >= 0) {
            if (bytesRead < pendingSize) {
                unsigned long flags = 0x22;
                if (slot23(0) == 1) {
                    if (caps & 2) {
                        flags = 0x26;
                    } else {
                        unsigned long status;
                        func_0019F1D8(buffer, &status);
                        if ((caps & 1) && !(status & 1))
                            caps |= 0x10;
                        flags = 2;
                    }
                    flags |= 0x10;
                }
                pendingSize -= bytesRead;
                unsigned char *pointer = lockPtr + lockSize - pendingSize;
                unsigned long offset = lockSize - pendingSize;
                if (offset % format->blockAlign) {
                    Information information;
                    memset(&information, 0, sizeof(information));
                    information.size = sizeof(information);
                    information.flags = 0x20;
                    source->slot11(&information);
                    while (offset < lockSize && offset % format->blockAlign) {
                        *pointer++ = information.fill;
                        offset++;
                        pendingSize--;
                    }
                }
                if (pendingSize) {
                    result = source->slot4(pointer, pendingSize, &bytesRead, flags);
                    if (result == 0x8000000A)
                        return 0;
                }
            }
            // FAKEMATCH: the one-pass loop gives the unlock a block of its own until late. Retail loads its arguments into
            // eax, ecx and edx (0x00170BD5-0x00170BE1); without the loop the registers rotate here and at 0x00170B9E.
            for (int pass = 0; pass < 1; pass++)
                result = unlock(buffer, lockPtr, lockSize);
            if (result >= 0) {
                lockPtr = 0;
                lockSize = 0;
                records[currentSlot].done = 1;
                caps &= ~4;
            }
        }
    } else {
        result = 0x800401F0;
    }
    return result;
}
