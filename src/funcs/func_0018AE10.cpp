extern "C" int atexit(void (*function)());

void func_0018CA10();

// Registers the destructor of data_001FA05C.
void func_0018AE10()
{
    atexit(func_0018CA10);
}
