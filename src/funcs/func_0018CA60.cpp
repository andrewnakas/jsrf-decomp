void operator delete(void *block);

struct Object_00039A10 {
    virtual ~Object_00039A10()
    {
        if (buffer) {
            operator delete(buffer);
        }
    }

    char unknown_04[0x10];
    void *buffer;
    int count;
};

extern Object_00039A10 data_001FB8CC;

// The destructor of data_001FB8CC, registered by func_0018AE70.
void func_0018CA60()
{
    data_001FB8CC.~Object_00039A10();
}
