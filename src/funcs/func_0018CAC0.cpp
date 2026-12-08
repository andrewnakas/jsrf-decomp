// Only the vtable shows here: the destructor does nothing else.
struct Object_0006A960 {
    virtual ~Object_0006A960() {}
};

extern Object_0006A960 data_0020C6C0;

// The destructor of data_0020C6C0, registered by func_0018AF10.
void func_0018CAC0()
{
    data_0020C6C0.~Object_0006A960();
}
