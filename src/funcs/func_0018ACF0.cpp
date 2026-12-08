extern "C" int atexit(void (*function)());

void func_0018C940();

// Registers the zone tracker's (data_001EB994) destructor.
void func_0018ACF0()
{
    atexit(func_0018C940);
}
