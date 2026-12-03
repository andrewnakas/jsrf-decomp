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

struct Object_001E19E0 {
    virtual long __stdcall func_00163BC0(void *argument1, void *argument2);
    char unknown_04[8];
    void *ready;
    char unknown_10[0x104];
    unsigned int count;
};

// Builds an entry from a description whose index is within this object's range.
long __stdcall Object_001E19E0::func_00163BC0(void *argument1, void *argument2)
{
    if (ready) {
        Description *description = (Description *)argument1;
        if (argument2 && description && description->unknown_04 < count) {
            Object_001E202C *entry = new Object_001E202C(0);
            if (!entry) return 0x8007000e;
            long result = entry->slot3(description);
            if (result >= 0) {
                entry->slot1();
                *(Object_001E202C **)argument2 = entry;
            }
            entry->slot2();
            return result;
        }
        return 0x80070057;
    }
    return 0x800401f0;
}
