// Only the vtable shows here: the destructor does nothing else.
struct Object_0001DEF0 {
    virtual ~Object_0001DEF0() {}
};

extern Object_0001DEF0 data_0020CC58;

// The destructor of data_0020CC58, registered by func_0018AF90.
void func_0018CB20()
{
    data_0020CC58.~Object_0001DEF0();
}
