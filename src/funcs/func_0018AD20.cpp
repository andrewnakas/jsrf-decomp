extern "C" int atexit(void (*function)());

void func_0018C960();

// Registers the destructor of data_001EBAA8.
void func_0018AD20()
{
    atexit(func_0018C960);
}
