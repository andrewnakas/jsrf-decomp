struct Guid;
struct Unknown;

struct Interface_001E40DC {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall slot3(void *argument1, void *argument2, void *argument3, void *argument4);
};

long __stdcall func_00179770(void *argument1, void *argument2, void *argument3, void *argument4,
                             Interface_001E40DC **object, Unknown *outer);
void *__stdcall func_001455A3(const char *name, unsigned long access, unsigned long share, void *security,
                              unsigned long creation, unsigned long flags, void *templateFile);
unsigned long __stdcall func_001463C6(void *file, unsigned long *high);
void *__stdcall func_0014A838();
void *__stdcall func_001497DC(void *heap, unsigned long flags, unsigned long size);
extern "C" char *__cdecl func_0017C750(char *destination, const char *source, unsigned int size);
unsigned long __stdcall func_00146401();
int __stdcall func_00145585(void *handle);
char *__stdcall func_00148126(char *destination, const char *source);

extern char data_0022EC08[];

struct __declspec(novtable) StreamInterface {
    virtual long __stdcall slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall func_00178C40(void *argument);
};

struct Object_001E406C : StreamInterface {
    virtual long __stdcall func_00178C40(void *argument);

    char unknown_04[8];
    void *file;
    unsigned long sizeLow;
    unsigned long sizeHigh;
    unsigned long positionLow;
    unsigned long positionHigh;
    void *buffer;
    unsigned long bufferSize;
    unsigned long unknown_28;
    unsigned long unknown_2c;
    unsigned long unknown_30;
    unsigned long unknown_34;
    char name[0x104];
    unsigned long unknown_13c;
    Interface_001E40DC *held;
};

// Opens the named file for overlapped reading, creates the helper event (+0x140), records its
// 64-bit size, allocates its read buffer, and copies the path into +0x38.
long __stdcall Object_001E406C::func_00178C40(void *argument)
{
    long result;
    if (file != (void *)-1) {
        result = 0x800401f1;
    } else {
        const char *path = (const char *)argument;
        if (path) {
            result = func_00179770(0, (void *)1, 0, 0, &held, 0);
            if (result >= 0) {
                file = func_001455A3(path, 0x80000000, 1, 0, 3, 0x40000080, 0);
                if (file != (void *)-1) {
                    unsigned long high;
                    unsigned long low = func_001463C6(file, &high);
                    if (low != 0xffffffff) {
                        sizeLow = low;
                        sizeHigh = high;
                        buffer = func_001497DC(func_0014A838(), 0, bufferSize);
                        if (buffer) {
                            result = 0;
                            func_0017C750(name, path, 0x104);
                        } else {
                            result = 0x8007000e;
                        }
                    } else {
                        result = (long)func_00146401() <= 0 ? (long)func_00146401()
                                                            : (long)((func_00146401() & 0xffff) | 0x80070000);
                    }
                    if (result < 0) {
                        func_00145585(file);
                        file = (void *)-1;
                    }
                } else {
                    func_00148126(data_0022EC08, path);
                    result = (long)((unsigned long)data_0022EC08 | 0x80000000);
                }
                if (result < 0 && held) {
                    held->slot2();
                    held = 0;
                }
            }
        } else {
            result = 0x80070057;
        }
    }
    return result;
}
