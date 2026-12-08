/* sym: ??0Object_0006E130@@QAE@XZ = 0x0006E000 */
extern "C" int atexit(void (*function)());

inline void *operator new(unsigned int, void *place)
{
    return place;
}

struct Object_0006E130 {
    Object_0006E130();
    virtual ~Object_0006E130();
};

extern Object_0006E130 data_00252790;

void func_0018CAF0();

// Constructs data_00252790 and registers its destructor.
void func_0018AF50()
{
    new (&data_00252790) Object_0006E130;
    atexit(func_0018CAF0);
}
