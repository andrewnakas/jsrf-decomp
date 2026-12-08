struct Object_0004D8C0 {
    virtual ~Object_0004D8C0()
    {
        func_0004DAA0();
    }

    void func_0004DAA0();
};

extern Object_0004D8C0 data_001FA05C;

// The destructor of data_001FA05C, registered by func_0018AE10: empties its list.
void func_0018CA10()
{
    data_001FA05C.~Object_0004D8C0();
}
