/* fuzzy: 73.7 */
void *__stdcall func_001455A3(const char *, unsigned long, unsigned long, void *, unsigned long, unsigned long, void *);
unsigned long __stdcall func_001463C6(void *, unsigned long *);
unsigned long __stdcall func_00146401();
void *__stdcall func_0014A838();
void *__stdcall func_001497DC(void *, unsigned long, unsigned long);
int __stdcall func_00145585(void *);
extern "C" char *__cdecl func_0017C750(char *, const char *, unsigned int);

// The file reader of table 0x1E3F84: the file handle at +0xc (-1 when closed), its size, a read buffer of
// bufferSize bytes and the file's name.
struct Object_001E3F84 {
    virtual void slot0();
    char unknown_04[8];
    void *file;
    unsigned long sizeLow;
    unsigned long sizeHigh;
    char unknown_18[8];
    void *buffer;
    unsigned long bufferSize;
    char unknown_28[0x10];
    char name[0x104];
    virtual long __stdcall func_001766D0(void *argument);
};

// Opens the file named by the argument for reading (only when none is open: else 0x800401F1; no name:
// E_INVALIDARG), keeps its size, allocates the read buffer and copies the name. On a failure the file is closed
// again and the error returned (E_OUTOFMEMORY for the buffer, else the last error as an HRESULT).
long __stdcall Object_001E3F84::func_001766D0(void *argument)
{
    if (file == (void *)-1) {
        const char *path = (const char *)argument;
        if (path) {
            file = func_001455A3(path, 0x80000000, 1, 0, 3, 0x80, 0);
            if (file != (void *)-1) {
                long result;
                unsigned long high;
                unsigned long low = func_001463C6(file, &high);
                if (low != (unsigned long)-1) {
                    sizeLow = low;
                    sizeHigh = high;
                    buffer = func_001497DC(func_0014A838(), 0, bufferSize);
                    if (buffer) {
                        result = 0;
                        func_0017C750(name, path, 260);
                    } else {
                        result = 0x8007000e;
                        func_00145585(file);
                        file = (void *)-1;
                    }
                } else {
                    result = (long)func_00146401() <= 0 ? (long)func_00146401()
                                                     : (long)((func_00146401() & 0xffff) | 0x80070000);
                    if (result < 0) {
                        func_00145585(file);
                        file = (void *)-1;
                    }
                }
                return result;
            }
            return (long)func_00146401() <= 0 ? (long)func_00146401()
                                             : (long)((func_00146401() & 0xffff) | 0x80070000);
        }
        return 0x80070057;
    }
    return 0x800401f1;
}
