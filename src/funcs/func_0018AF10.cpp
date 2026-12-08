extern "C" int atexit(void (*function)());

void func_0018CAC0();

// Registers the destructor of data_0020C6C0.
void func_0018AF10()
{
    atexit(func_0018CAC0);
}
