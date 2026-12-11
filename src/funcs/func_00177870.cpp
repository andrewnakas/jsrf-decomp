struct Guid;
struct Unknown;

extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);

// The 16-byte record slot 11 of the inner object fills in: its size and a mask go in, the length comes out.
struct Status {
    unsigned long size;
    unsigned long mask;
    unsigned long unknown_08;
    unsigned long length;
};

// The object at +0xc.
struct Inner {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual long __stdcall slot4(void *buffer, unsigned long size, unsigned long *read, unsigned long flags);
    virtual long __stdcall slot5(long offset, int origin);
    virtual long __stdcall slot6(unsigned __int64 *position);
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual long __stdcall slot11(Status *status);
};

// The class whose table is at 0x1E3FE4.
struct Object_001E3FE4 {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual long __stdcall func_00177870(void *buffer, unsigned long size, unsigned long *read, unsigned long flags);
    virtual long __stdcall slot5(long offset, int origin);

    long __stdcall func_00177690(void *buffer, unsigned long size, unsigned long *read, unsigned long flags);

    Unknown *outer;
    long references;
    Inner *inner;
    unsigned long loops;
    unsigned long loopStart;
    unsigned long loopEnd;
    unsigned long loop;
    unsigned long alignment;
    unsigned char fill;
};

// Slot 4, read: flag 8 seeks to the start first; without flag 4 the read goes straight to 0x177690. With flag 4
// it loops: whenever the read reaches the loop end (+0x18, else the length) the inner object seeks back to the loop
// start (+0x14), up to +0x10 times (-1: forever). After each piece the count read is padded with the byte at +0x24
// to a multiple of +0x20; flag 0x40 stops at the first wrap and pads the rest of the buffer. Pieces that are not a
// multiple of 0x800 bytes at a 0x20-aligned offset are read without flag 2.
long __stdcall Object_001E3FE4::func_00177870(void *buffer, unsigned long size, unsigned long *read, unsigned long flags)
{
    long result;
    if (inner) {
        result = 0;
        if (flags & 8)
            result = slot5(0, 0);
        if (result >= 0) {
            if (flags & 4) {
                Status status;
                memset(&status, 0, sizeof(status));
                status.size = 0x10;
                status.mask = 2;
                result = inner->slot11(&status);
                if (result >= 0) {
                    int more = 1;
                    unsigned long done = 0;
                    do {
                        unsigned __int64 position;
                        result = inner->slot6(&position);
                        if (result < 0)
                            continue;
                        unsigned long count = 0;
                        unsigned long mask = flags;
                        unsigned long got = 0;
                        int wrapped = 0;
                        if (loops != 0xffffffff && loop >= loops) {
                            count = size - done;
                            more = 0;
                        } else {
                            unsigned long end = loopEnd != 0 ? loopEnd : status.length;
                            if ((unsigned __int64)size - done + position >= end) {
                                if (end >= position)
                                    count = (unsigned long)(end - position);
                                wrapped = 1;
                            } else
                                count = size - done;
                        }
                        if ((count & 0x7ff) || (done & 0x1f))
                            mask = flags & ~2;
                        if (count)
                            result = func_00177690((char *)buffer + done, count, &got, mask);
                        else
                            result = 0;
                        if (result < 0)
                            continue;
                        done += got;
                        if (alignment && done < size) {
                            unsigned long remainder = done % alignment;
                            if (remainder) {
                                unsigned long pad = alignment - remainder;
                                if (done + pad <= size) {
                                    memset((char *)buffer + done, fill, pad);
                                    done += pad;
                                } else {
                                    result = 0x8007046c;
                                    continue;
                                }
                            }
                        }
                        if (wrapped) {
                            ++loop;
                            result = inner->slot5(loopStart, 0);
                            if (flags & 0x40) {
                                if (done < size) {
                                    unsigned long rest = size - done;
                                    memset((char *)buffer + done, fill, rest);
                                    done += rest;
                                }
                                break;
                            }
                        }
                    } while (more && result >= 0 && done < size);
                    if (read)
                        *read = done;
                }
            } else
                result = func_00177690(buffer, size, read, flags);
        }
    } else
        result = 0x800401F0;
    return result;
}
