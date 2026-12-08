/* sym: ??0Object_0006DB80@@QAE@XZ = 0x0006DA80 */
extern "C" int atexit(void (*function)());

inline void *operator new(unsigned int, void *place)
{
    return place;
}

struct Object_0006DB80 {
    Object_0006DB80();
    virtual ~Object_0006DB80();
};

extern Object_0006DB80 data_00251F78;

void func_0018CAE0();

// Constructs data_00251F78 and registers its destructor.
void func_0018AF30()
{
    new (&data_00251F78) Object_0006DB80;
    atexit(func_0018CAE0);
}
