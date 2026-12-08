extern "C" int atexit(void (*function)());

struct LargeInteger {
    unsigned long low;
    long high;
};

int __stdcall func_00145571(LargeInteger *frequency);

struct Object_0006E910 {
    virtual ~Object_0006E910();

    char unknown_04[4];
    LargeInteger frequency;
};

extern Object_0006E910 data_0020CC48;

void func_0018CB10();

// Reads the counter frequency into data_0020CC48 and registers its destructor.
void func_0018AF70()
{
    func_00145571(&data_0020CC48.frequency);
    atexit(func_0018CB10);
}
