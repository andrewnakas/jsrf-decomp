// Only the vtable shows here: the destructor does nothing else.
struct Object_00039A10 {
    virtual ~Object_00039A10() {}
};

extern Object_00039A10 data_001FB820;

// The destructor of data_001FB820, registered by func_0018AE50.
void func_0018CA50()
{
    data_001FB820.~Object_00039A10();
}
