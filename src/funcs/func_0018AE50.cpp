extern "C" int atexit(void (*function)());

struct Object_00039A10 {
    virtual ~Object_00039A10();

    char unknown_04[0x10];
    int slots[0x20];
};

extern Object_00039A10 data_001FB820;

void func_0018CA50();

// Marks every slot of data_001FB820 free and registers its destructor.
void func_0018AE50()
{
    for (int i = 0; i < 0x20; i++) {
        data_001FB820.slots[i] = -1;
    }
    atexit(func_0018CA50);
}
