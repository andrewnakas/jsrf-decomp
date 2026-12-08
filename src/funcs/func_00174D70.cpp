extern "C" void *__cdecl memset(void *, int, unsigned int);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned int);
struct Options {
    unsigned long size, flags, values[6];
    unsigned char fill;
    char padding[3]; unsigned long last;
};
struct Stream {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual long __stdcall read(void *, unsigned long, unsigned long *, unsigned long);
    virtual void slot5(); virtual void slot6(); virtual void slot7(); virtual void slot8();
    virtual void slot9(); virtual long __stdcall resize(void *);
    virtual void slot11(); virtual void slot12();
    virtual long __stdcall options(Options *);
};
struct SecondInterface { virtual void slot0(); };
struct MemStream : Stream, SecondInterface {
    char unknown_08[8]; char *buffer;
    unsigned long unknown_14; __int64 size;
    unsigned __int64 capacity, position;
    unsigned long flags, ready;
    char unknown_38[0x28]; unsigned char fill;
    virtual long __stdcall func_00174D70(void *, void *, void *, void *);
};
// Writes bytes, fills bytes, or reads from another stream into the memory buffer.
// The third argument is unused in retail; 0x174E94 uses the fourth argument's slot for the read count.
long __stdcall MemStream::func_00174D70(void *source, void *length, void *unused, void *mode)
{
    long result;
    if (ready) {
        if (!source && ((unsigned long)mode & 0x20)) result = 0x80070057;
        else if (!(unsigned long)length || (!source && !((unsigned long)mode & 0x10))) result = 0x80070057;
        else {
            if (position + (unsigned long)length > capacity) {
                if (flags & 1) {
                    unsigned __int64 required = position + (unsigned long)length;
                    result = resize(&required);
                }
                else { length = (void *)(unsigned long)(capacity - position); result = 0; }
            } else result = 0;
            if (result >= 0) {
                if ((unsigned long)mode & 0x20) {
                    Stream *stream = (Stream *)source;
                    if ((unsigned long)mode & 0x10) {
                        Options options;
                        memset(&options, 0, sizeof(options));
                        options.size = 40;
                        options.flags = 0x20;
                        result = stream->options(&options);
                        if (result >= 0) memset(buffer + (unsigned long)position, options.fill, (unsigned long)length);
                    } else {
                        mode = 0;
                        result = stream->read(buffer + (unsigned long)position, (unsigned long)length, (unsigned long *)&mode, 0x10);
                        if (result >= 0) position += (unsigned long)mode;
                    }
                } else {
                    if ((unsigned long)mode & 0x10) {
                        unsigned char byte = source ? *(unsigned char *)source : fill;
                        memset(buffer + (unsigned long)position, byte, (unsigned long)length);
                    } else memcpy(buffer + (unsigned long)position, source, (unsigned long)length);
                    position += (unsigned long)length;
                }
            }

        }
    } else result = 0x800401f0;
    return result;
}
