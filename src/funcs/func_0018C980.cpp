// Only the vtable shows here: the destructor does nothing else.
struct Object_0001DEF0 {
    virtual ~Object_0001DEF0() {}
};

extern Object_0001DEF0 data_001EC050;

// The destructor of data_001EC050, registered by func_0018AD40.
void func_0018C980()
{
    data_001EC050.~Object_0001DEF0();
}
