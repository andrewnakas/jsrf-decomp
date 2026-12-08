extern "C" void *__cdecl memcpy(void *destination, const void *source, unsigned int size);

struct Guid;

// A 64-bit value as two words.
struct Pair {
    unsigned long low;
    unsigned long high;
};

// The file object as the overlapped read 0x178E70 sees it.
struct AsyncFile;

// Reads `count` bytes at the 64-bit position into the destination and waits for it; the bytes read go to
// `transferred`.
long __stdcall func_00178E70(AsyncFile *self, const unsigned long *position, void *destination, unsigned long count,
                             unsigned long *transferred);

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

struct Unknown;

// MFile2: a file read through a cache block (the window [cacheStart, cacheEnd) of the file held in `buffer`).
struct Object_001E406C : StreamInterface {
    virtual long __stdcall func_00178F40(void *destination, unsigned long size, unsigned long *read,
                                         unsigned long flags);

    Unknown *outer;
    long references;
    void *file;
    unsigned __int64 size;
    unsigned __int64 position;
    unsigned char *buffer;
    unsigned long bufferSize;
    unsigned __int64 cacheStart;
    unsigned __int64 cacheEnd;
};

// Slot 4 (Read): with flag 2 reads straight from the file, the whole 0x800-byte sectors first and then the rest;
// otherwise copies through the cache block, refilling it (at a multiple of its size) whenever the position leaves
// it, and stops at the end of the file. Moves the position on by the bytes read and reports them. 1 (S_FALSE) when
// fewer than `size` bytes were read, 0x80004005 at the end of the file, 0x80070057 without a destination or size,
// 0x800401F0 without a file.
long __stdcall Object_001E406C::func_00178F40(void *destination, unsigned long size, unsigned long *read,
                                              unsigned long flags)
{
    unsigned long total = 0;
    long result;
    if (file != (void *)-1) {
    if (destination && size) {
    if (flags & 2) {
        unsigned long whole = size / 0x800 * 0x800;
        unsigned long rest = size % 0x800;
        unsigned long done = 0;
        unsigned long more = 0;
        result = 0;
        if (whole) {
            result = func_00178E70((AsyncFile *)this, (const unsigned long *)&position, destination, whole, &done);
            if (result >= 0)
                total = done;
        }
        if (result >= 0) {
            if (rest) {
                unsigned __int64 at = position + done;
                result = func_00178E70((AsyncFile *)this, (const unsigned long *)&at, (char *)destination + done,
                                       rest, &more);
                if (result >= 0)
                    total += more;
            }
            if (result >= 0)
                result = total != size;
        }
        position += total;
    } else {
        unsigned __int64 start = position;
        unsigned __int64 end = position + size < this->size ? position + size : this->size;
        result = 0x80004005;
        if (start < end) {
            do {
                unsigned __int64 current = start + total;
                if (cacheStart == cacheEnd || current < cacheStart || current >= cacheEnd) {
                    unsigned long done;
                    cacheStart = current / bufferSize * bufferSize;
                    result = func_00178E70((AsyncFile *)this, (const unsigned long *)&cacheStart, buffer, bufferSize,
                                           &done);
                    if (result >= 0) {
                        cacheEnd = cacheStart + done;
                    } else {
                        cacheStart = 0;
                        cacheEnd = 0;
                    }
                    if (result < 0)
                        goto finish;
                }
                unsigned long offset = (unsigned long)current - (unsigned long)cacheStart;
                unsigned long count = size - total;
                if (count >= bufferSize - offset)
                    count = bufferSize - offset;
                memcpy((char *)destination + total, buffer + offset, count);
                total += count;
            } while (start + total < end);
            position += total;
            result = total != size;
        }
    }
    } else {
        result = 0x80070057;
    }
    } else {
        result = 0x800401F0;
    }
finish:
    if (read)
        *read = total;
    return result;
}
