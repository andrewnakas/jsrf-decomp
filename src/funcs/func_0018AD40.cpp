extern "C" int atexit(void (*function)());

void func_0018C980();

// Registers the destructor of data_001EC050.
void func_0018AD40()
{
    atexit(func_0018C980);
}
