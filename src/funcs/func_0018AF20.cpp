extern "C" int atexit(void (*function)());

void func_0018CAD0();

// Registers func_0018CAD0, a destructor with nothing to do.
void func_0018AF20()
{
    atexit(func_0018CAD0);
}
