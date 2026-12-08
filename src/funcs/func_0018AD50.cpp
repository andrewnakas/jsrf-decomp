extern "C" int atexit(void (*function)());

void func_0018C990();

// Registers the destructor of data_001EFC74.
void func_0018AD50()
{
    atexit(func_0018C990);
}
