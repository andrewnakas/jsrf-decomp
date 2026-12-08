// Only the vtable shows here: the destructor does nothing else.
struct Object_00042CC0 {
    virtual ~Object_00042CC0() {}
};

extern Object_00042CC0 data_001F90C0;

// The destructor of data_001F90C0, registered by func_0018ADA0.
void func_0018C9C0()
{
    data_001F90C0.~Object_00042CC0();
}
