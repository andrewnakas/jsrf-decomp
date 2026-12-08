extern "C" int atexit(void (*function)());

void func_0018CA80();

// Registers the destructor of data_001FB8E8.
void func_0018AEA0()
{
    atexit(func_0018CA80);
}
