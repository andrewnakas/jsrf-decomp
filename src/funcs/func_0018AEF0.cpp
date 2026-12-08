/* sym: ??0Object_000694A0@@QAE@XZ = 0x000694C0 */
extern "C" int atexit(void (*function)());

inline void *operator new(unsigned int, void *place)
{
    return place;
}

struct Object_000694A0 {
    Object_000694A0();
    ~Object_000694A0();
};

extern Object_000694A0 data_00251F5C;

void func_0018CAA0();

// Constructs data_00251F5C and registers its destructor.
void func_0018AEF0()
{
    new (&data_00251F5C) Object_000694A0;
    atexit(func_0018CAA0);
}
