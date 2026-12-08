struct Object_0006E130 {
    virtual ~Object_0006E130()
    {
        operator delete(pool);
    }

    void *pool;
};

extern Object_0006E130 data_00252790;

// The destructor of data_00252790, registered by func_0018AF50.
void func_0018CAF0()
{
    data_00252790.~Object_0006E130();
}
