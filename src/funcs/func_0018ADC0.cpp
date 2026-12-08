extern "C" int atexit(void (*function)());

void func_0018C9E0();

// Registers func_0018C9E0, a destructor with nothing to do.
void func_0018ADC0()
{
    atexit(func_0018C9E0);
}
