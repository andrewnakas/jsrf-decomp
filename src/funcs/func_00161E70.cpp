extern "C" void *__cdecl memset(void *, int, unsigned int);
struct Description { unsigned long unknown_0, unknown_4; unsigned char kind; };
struct Property { unsigned long size, headerSize, object, mode; long minimum, maximum; };
struct Object_001E1968;
long __stdcall func_00161CD0(Object_001E1968 *, const Description *, unsigned int, unsigned long *);
struct Object_001E1968 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual long __stdcall func_00161E70(void *, void *, void *);
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual long __stdcall slot20(void *, void *);
    char unknown_04[0x268];
    Description description;
    unsigned long axes;
    char unknown_27c[0x134];
    void *device;
};
// Applies an axis range property, falling back to individual axes when the all-axis request fails.
long __stdcall Object_001E1968::func_00161E70(void *argument1, void *argument2, void *argument3)
{
    long result;
    Property property;
    if (device) {
        if ((int)argument1 >= 0) {
            unsigned long object;
            result = func_00161CD0(this, &description, (unsigned int)argument1, &object);
            if (result == 0) {
                memset(&property, 0, sizeof(property));
                property.size = 24;
                property.headerSize = 16;
                property.object = object;
                property.mode = 1;
                property.minimum = (long)argument2;
                property.maximum = (long)argument3;
                result = slot20((void *)4, &property);
            }
        } else {
        memset(&property, 0, sizeof(property));
        property.size = 24;
        property.headerSize = 16;
        property.object = 0;
        property.mode = 0;
        property.minimum = (long)argument2;
        property.maximum = (long)argument3;
        result = slot20((void *)4, &property);
        if (result < 0) {
            for (unsigned int i = 0; i < axes; ++i) func_00161E70((void *)i, argument2, argument3);
            result = 0;
        }
        }
    } else result = 0x800401f0;
    return result;
}
