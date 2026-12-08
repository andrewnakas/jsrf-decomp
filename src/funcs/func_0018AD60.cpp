extern "C" int atexit(void (*function)());

struct Object_00039BE0 {
    void func_0003AED0();
};

extern Object_00039BE0 data_001EFFB0;

void func_0018C9A0();

// Sets up data_001EFFB0 and registers its destructor.
void func_0018AD60()
{
    data_001EFFB0.func_0003AED0();
    atexit(func_0018C9A0);
}
