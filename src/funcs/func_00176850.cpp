extern "C" void *__cdecl memcpy(void *destination, const void *source, unsigned int size);

unsigned long __stdcall func_0014614E(void *file, long distanceLow, long *distanceHigh, unsigned long origin);
int __stdcall func_00145F8B(void *file, void *buffer, unsigned long size, unsigned long *done, void *overlapped);
unsigned long __stdcall func_00146401();

struct Guid;
struct Unknown;

union UInt64 {
    struct {
        unsigned long low;
        unsigned long high;
    };
    unsigned __int64 quad;
};

struct __declspec(novtable) FileInterface {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual long __stdcall func_00176850(void *argument1, void *argument2, void *argument3, void *argument4);
};

struct Object_001E3F84 : FileInterface {
    virtual long __stdcall func_00176850(void *argument1, void *argument2, void *argument3, void *argument4);

    Unknown *outer;
    long references;
    void *file;
    unsigned __int64 size;
    UInt64 position;
    unsigned char *buffer;
    unsigned long bufferSize;
    UInt64 cacheStart;
    unsigned __int64 cacheEnd;
};

// Slot 4 (Read): synchronous twin of Object_001E406C::func_00178F40. With flag 2 seeks and reads
// directly (0x800-byte sectors then remainder); otherwise copies through the cache window
// [cacheStart, cacheEnd), refilling it on misses via func_0014614E and func_00145F8B.
long __stdcall Object_001E3F84::func_00176850(void *argument1, void *argument2, void *argument3, void *argument4)
{
    unsigned long total = 0;
    long result;
    if (file != (void *)-1) {
        unsigned long size = (unsigned long)argument2;
        if (argument1 && size) {
            if ((unsigned long)argument4 & 2) {
                long high = (long)position.high;
                if (func_0014614E(file, (long)position.low, &high, 0) == 0xffffffff) {
                    result = (long)func_00146401() <= 0 ? (long)func_00146401()
                                                        : (long)((func_00146401() & 0xffff) | 0x80070000);
                } else {
                    unsigned long whole = size / 0x800 * 0x800;
                    unsigned long rest = size % 0x800;
                    unsigned long done = 0;
                    unsigned long more = 0;
                    result = 0;
                    if (whole) {
                        if (func_00145F8B(file, argument1, whole, &done, 0))
                            total = done;
                        else
                            result = (long)func_00146401() <= 0
                                         ? (long)func_00146401()
                                         : (long)((func_00146401() & 0xffff) | 0x80070000);
                    }
                    if (result >= 0) {
                        if (rest) {
                            if (func_00145F8B(file, (char *)argument1 + done, rest, &more, 0))
                                total += more;
                            else
                                result = (long)func_00146401() <= 0
                                             ? (long)func_00146401()
                                             : (long)((func_00146401() & 0xffff) | 0x80070000);
                        }
                        if (result >= 0)
                            result = total != size;
                    }
                    position.quad += total;
                }
            } else {
                unsigned __int64 start = position.quad;
                unsigned __int64 end = position.quad + size < this->size ? position.quad + size : this->size;
                result = 0x80004005;
                if (start < end) {
                    do {
                        unsigned __int64 current = start + total;
                        if (cacheStart.quad == cacheEnd || current < cacheStart.quad || current >= cacheEnd) {
                            unsigned long done;
                            cacheStart.quad = current / bufferSize * bufferSize;
                            long high = (long)cacheStart.high;
                            result = 0;
                            if (func_0014614E(file, (long)cacheStart.low, &high, 0) == 0xffffffff) {
                                result = (long)func_00146401() <= 0
                                             ? (long)func_00146401()
                                             : (long)((func_00146401() & 0xffff) | 0x80070000);
                            } else if (func_00145F8B(file, buffer, bufferSize, &done, 0)) {
                                cacheEnd = cacheStart.quad + done;
                            } else {
                                cacheStart.quad = 0;
                                cacheEnd = 0;
                                result = (long)func_00146401() <= 0
                                             ? (long)func_00146401()
                                             : (long)((func_00146401() & 0xffff) | 0x80070000);
                            }
                            if (result < 0)
                                goto finish;
                        }
                        unsigned long offset = (unsigned long)current - cacheStart.low;
                        unsigned long count = size - total;
                        if (count >= bufferSize - offset)
                            count = bufferSize - offset;
                        memcpy((char *)argument1 + total, buffer + offset, count);
                        total += count;
                    } while (start + total < end);
                    position.quad += total;
                    result = total != size;
                }
            }
        } else {
            result = 0x80070057;
        }
    } else {
        result = 0x800401f0;
    }
finish:
    if (argument3)
        *(unsigned long *)argument3 = total;
    return result;
}
