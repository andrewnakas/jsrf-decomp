/* sym: ??0Object_001E202C@@QAE@PAUUnknown@@@Z = 0x00166330 */
struct Unknown;
struct Description {
    unsigned long size;
    unsigned long unknown_04;
    unsigned long values[4];
    void *entries[8];
    char block[0x20];
    unsigned long last;
};
struct Object_001E202C {
    Object_001E202C(Unknown *outer);
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall slot3(const Description *description);
    virtual long __stdcall func_001663E0(void *argument);
    char unknown_04[0x2c];
    Description description;
};

// Creates a copy of this object's description and returns it with a reference.
long __stdcall Object_001E202C::func_001663E0(void *argument)
{
    if (description.size == 0x5c) {
        if (argument) {
            Object_001E202C *copy = new Object_001E202C(0);
            if (!copy) return 0x8007000e;
            long result = copy->slot3(&description);
            if (result >= 0) {
                copy->slot1();
                *(Object_001E202C **)argument = copy;
            }
            copy->slot2();
            return result;
        }
        return 0x80070057;
    }
    return 0x800401f0;
}
