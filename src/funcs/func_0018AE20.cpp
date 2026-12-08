extern "C" int atexit(void (*function)());

void *operator new(unsigned int size);

struct Object_00065730 {
    virtual ~Object_00065730();

    char unknown_04[0x10];
    void *buffer;
    int count;
};

extern Object_00065730 data_001FB804;

void func_0018CA30();

// Gives data_001FB804 its 0x2ee0-byte buffer and registers its destructor.
void func_0018AE20()
{
    data_001FB804.buffer = operator new(0x2ee0);
    data_001FB804.count = 0;
    atexit(func_0018CA30);
}
