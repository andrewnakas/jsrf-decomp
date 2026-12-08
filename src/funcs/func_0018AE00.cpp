extern "C" int atexit(void (*function)());

void func_0018CA00();

// Registers func_0018CA00, a destructor with nothing to do.
void func_0018AE00()
{
    atexit(func_0018CA00);
}
