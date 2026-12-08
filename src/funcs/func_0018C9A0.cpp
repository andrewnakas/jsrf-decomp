// Only the vtable shows here: the destructor does nothing else.
struct Object_00039BE0 {
    virtual ~Object_00039BE0() {}
};

extern Object_00039BE0 data_001EFFB0;

// The destructor of data_001EFFB0, registered by func_0018AD60.
void func_0018C9A0()
{
    data_001EFFB0.~Object_00039BE0();
}
