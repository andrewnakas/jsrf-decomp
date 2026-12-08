// Only the vtable shows here: the destructor does nothing else.
struct Object_0006E910 {
    virtual ~Object_0006E910() {}
};

extern Object_0006E910 data_0020CC48;

// The destructor of data_0020CC48, registered by func_0018AF70.
void func_0018CB10()
{
    data_0020CC48.~Object_0006E910();
}
