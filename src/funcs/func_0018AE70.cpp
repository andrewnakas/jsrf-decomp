extern "C" int atexit(void (*function)());

void *operator new(unsigned int size);

struct Object_00039A10 {
    virtual ~Object_00039A10();

    char unknown_04[0x10];
    void *buffer;
    int count;
};

extern Object_00039A10 data_001FB8CC;

void func_0018CA60();

// Gives data_001FB8CC its 0x320-byte buffer and registers its destructor.
void func_0018AE70()
{
    data_001FB8CC.buffer = operator new(0x320);
    data_001FB8CC.count = 0;
    atexit(func_0018CA60);
}
