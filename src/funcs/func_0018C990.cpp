// Only the vtable shows here: the destructor does nothing else.
struct Object_00039A10 {
    virtual ~Object_00039A10() {}
};

extern Object_00039A10 data_001EFC74;

// The destructor of data_001EFC74, registered by func_0018AD50.
void func_0018C990()
{
    data_001EFC74.~Object_00039A10();
}
