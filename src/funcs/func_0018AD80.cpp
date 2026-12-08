/* sym: ??0Object_0003E750@@QAE@XZ = 0x0003E690 */
extern "C" int atexit(void (*function)());

inline void *operator new(unsigned int, void *place)
{
    return place;
}

struct Object_0003E750 {
    Object_0003E750();
    virtual ~Object_0003E750();
};

extern Object_0003E750 data_002314B0;

void func_0018C9B0();

// Constructs data_002314B0 and registers its destructor.
void func_0018AD80()
{
    new (&data_002314B0) Object_0003E750;
    atexit(func_0018C9B0);
}
