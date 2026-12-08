extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);

void *__stdcall func_00145A2F(void *address, unsigned long size, unsigned long type, unsigned long protect);
int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);
void *__stdcall func_001455A3(const char *name, unsigned long access, unsigned long share, void *security,
                              unsigned long creation, unsigned long flags, void *templateFile);
unsigned long __stdcall func_001463C6(void *file, unsigned long *high);
void *__stdcall func_0014A83E(unsigned long flags, unsigned long size);
int __stdcall func_0014A85B(void *handle);
unsigned long func_00024340(void *file, void *buffer, unsigned long size);
int __stdcall func_00146310(void *handle);
int __stdcall func_00145585(void *handle);

// The Direct3D device wrapper (table 0x1E0F00).
struct Object_001E0F00 {
    long func_00154EE0(void *resource);
};

extern Object_001E0F00 *data_002650D8;
extern int data_00264F70;

// The class whose table is at 0x1E1248 (created by 0x151CA0).
struct Object_001E1248 {
    virtual void slot0();

    long func_001516D0(void *memory, unsigned long index, const unsigned char *data);
    long func_00151B00(unsigned long argument1, unsigned long argument2, unsigned long argument3);

    char unknown_04[0x10];
    void *memory;
    unsigned long index;
};

// Allocates a 0x600-byte zeroed block, populates it via func_001516D0 from memory (argument3 == 1) or from a file
// path (argument3 == 2), and registers the object on the device's list.
long Object_001E1248::func_00151B00(unsigned long argument1, unsigned long argument2, unsigned long argument3)
{
    void *block = func_00145A2F(0, 0x600, 0x3000, 4);
    if (block) {
        memset(block, 0, 0x600);
        if (argument1 == (unsigned long)-1)
            argument1 = data_00264F70 - 1;
        index = argument1;
        long result;
        if (argument3 == 1) {
            result = func_001516D0(block, argument1, (const unsigned char *)argument2);
        } else if (argument3 == 2) {
            void *file = func_001455A3((const char *)argument2, 0x80000000, 0, 0, 3, 0x80, 0);
            if (file != (void *)-1) {
                unsigned long size = func_001463C6(file, 0);
                void *buffer = func_0014A83E(0x40, size);
                if (buffer) {
                    func_00024340(file, buffer, size);
                    result = func_001516D0(block, index, (const unsigned char *)buffer);
                    func_0014A85B(buffer);
                } else {
                    result = 0x8007000E;
                }
                func_00146310(file);
                func_00145585(file);
            } else {
                result = 0x80004005;
            }
        } else {
            result = 0x80070057;
        }
        if (result >= 0) {
            memory = block;
            data_002650D8->func_00154EE0(this);
        } else {
            func_00145A5D(block, 0, 0x8000);
        }
        return result;
    }
    return 0x8007000E;
}
