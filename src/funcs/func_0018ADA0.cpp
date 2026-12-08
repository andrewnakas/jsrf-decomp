extern "C" int atexit(void (*function)());

void func_0018C9C0();

// Registers the destructor of data_001F90C0.
void func_0018ADA0()
{
    atexit(func_0018C9C0);
}
