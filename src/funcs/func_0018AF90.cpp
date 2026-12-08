extern "C" int atexit(void (*function)());

void func_0018CB20();

// Registers the destructor of data_0020CC58.
void func_0018AF90()
{
    atexit(func_0018CB20);
}
