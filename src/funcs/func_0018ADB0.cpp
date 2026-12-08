extern "C" int atexit(void (*function)());

void func_0018C9D0();

// Registers func_0018C9D0, a destructor with nothing to do.
void func_0018ADB0()
{
    atexit(func_0018C9D0);
}
