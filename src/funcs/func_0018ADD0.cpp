extern "C" int atexit(void (*function)());

struct Light_00046920 {
    char unknown_00[0x70];
};

extern Light_00046920 data_001F9358;

struct Object_00046670 {
    Light_00046920 lights[5];
};

extern Object_00046670 data_001F93C8;

void func_0018C9F0();

// Starts data_001F93C8's light stack with the default light and registers its destructor.
void func_0018ADD0()
{
    data_001F93C8.lights[0] = data_001F9358;
    atexit(func_0018C9F0);
}
