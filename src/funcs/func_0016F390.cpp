/* sym: ??0Object_001E3B90@@QAE@PAUUnknown@@@Z = 0x0016F020 */
void *__cdecl operator new(unsigned int);
void __cdecl operator delete(void *) throw();
extern "C" void *__cdecl memset(void *, int, unsigned int);
struct Unknown;
struct Description {
    unsigned long size, flags;
    void *sound, *stream, *owner;
    unsigned long value_14, value_18;
    char unknown_1c[0x218];
    unsigned long value_234, value_238;
};
struct Object_001E3B90 {
    Object_001E3B90(Unknown *);
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall slot3(Description *);
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual long __stdcall slot14();
    char unknown_04[8];
    void *sound;
    char unknown_10[0x268];
    unsigned long value_278, value_27c;
    char unknown_280[0x18];
    void *stream;
    char unknown_29c[0x224];
    unsigned long value_4c0;
    char unknown_4c4[0x4ac];
    virtual long __stdcall func_0016F390(void *);
};
// Creates and initialises a second sound object using this object's current description.
long __stdcall Object_001E3B90::func_0016F390(void *argument)
{
    if (argument) {
        Object_001E3B90 *object = new Object_001E3B90(0);
        __declspec(align(8)) Description description;
        memset(&description, 0, sizeof(description));
        description.size = 0x23c;
        description.flags = 0xc0038003;
        description.sound = sound;
        description.stream = stream;
        description.owner = this;
        description.value_234 = value_4c0;
        description.value_14 = value_278;
        description.value_18 = value_27c;
        long result = object->slot3(&description);
        if (result >= 0) {
            result = object->slot14();
            object->slot1();
            *(Object_001E3B90 **)argument = object;
        }
        object->slot2();
        return result;
    }
    return 0x80070057;
}
