// Only the vtable shows here: the destructor does nothing else.
struct Object_00039A10 {
    virtual ~Object_00039A10() {}
};

extern Object_00039A10 data_001EBAA8;

// The destructor of data_001EBAA8, registered by func_0018AD20.
void func_0018C960()
{
    data_001EBAA8.~Object_00039A10();
}
