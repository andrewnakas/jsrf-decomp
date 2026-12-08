// Only the vtable shows here: the destructor does nothing else.
struct Object_00065730 {
    virtual ~Object_00065730() {}
};

extern Object_00065730 data_001FB8E8;

// The destructor of data_001FB8E8, registered by func_0018AEA0.
void func_0018CA80()
{
    data_001FB8E8.~Object_00065730();
}
