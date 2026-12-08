void operator delete(void *block);

struct Object_00065730 {
    virtual ~Object_00065730()
    {
        if (buffer) {
            operator delete(buffer);
        }
    }

    char unknown_04[0x10];
    void *buffer;
    int count;
};

extern Object_00065730 data_001FB804;

// The destructor of data_001FB804, registered by func_0018AE20.
void func_0018CA30()
{
    data_001FB804.~Object_00065730();
}
