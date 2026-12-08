extern "C" int atexit(void (*function)());

void func_0018C970();

// Registers the destructor of data_001EBABC.
void func_0018AD30()
{
    atexit(func_0018C970);
}
