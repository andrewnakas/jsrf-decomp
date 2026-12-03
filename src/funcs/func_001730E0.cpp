struct Guid;
struct Unknown;
struct Interface_001E3F44 {
    virtual void slot0();
    virtual void slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual long __stdcall slot8(char *name, unsigned int size);
};
long __stdcall func_00176630(void *argument1, void *argument2, void *argument3, void *argument4, void *argument5,
    Interface_001E3F44 **object, Unknown *outer);
struct Object_001E3D30;
long __stdcall func_00173040(Object_001E3D30 *self);
struct Object_001E3D30 {
    virtual long __stdcall func_001730E0(void *argument1, void *argument2, void *argument3, void *argument4,
        void *argument5);
    char unknown_04[8];
    Interface_001E3F44 *inner;
    void *second;
    char name[0x104];
};

// Opens the underlying file, gets its name, and creates the RIFF reader; releases the file on failure.
long __stdcall Object_001E3D30::func_001730E0(void *argument1, void *argument2, void *argument3, void *argument4,
    void *argument5)
{
    long result;
    if (inner) {
        result = 0x800401f1;
    } else {
        long opened = func_00176630(argument1, argument2, argument3, argument4, argument5, &inner, 0);
        if (opened < 0) {
            result = opened;
        } else {
            result = inner->slot8(name, sizeof(name));
            if (result >= 0) result = func_00173040(this);
            if (result < 0 && inner) {
                inner->slot2();
                inner = 0;
            }
        }
    }
    return result;
}
