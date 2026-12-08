/* sym: ??0Object_00016200@@QAE@XZ = 0x00016040 */
extern "C" int atexit(void (*function)());

inline void *operator new(unsigned int, void *place)
{
    return place;
}

struct Object_00016200 {
    Object_00016200();
    ~Object_00016200();
};

extern Object_00016200 data_0022FCE8;

void func_0018C950();

// Constructs data_0022FCE8 and registers its destructor.
void func_0018AD00()
{
    new (&data_0022FCE8) Object_00016200;
    atexit(func_0018C950);
}
