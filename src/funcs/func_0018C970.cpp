// Only the vtable shows here: the destructor does nothing else.
struct Object_0001DEF0 {
    virtual ~Object_0001DEF0() {}
};

extern Object_0001DEF0 data_001EBABC;

// The destructor of data_001EBABC, registered by func_0018AD30.
void func_0018C970()
{
    data_001EBABC.~Object_0001DEF0();
}
