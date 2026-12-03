/* sym: ??0Object_001E1968@@QAE@PAUUnknown@@@Z = 0x001636D0 */
struct Unknown;
struct Device {
    virtual void slot0();
    virtual void slot1();
    virtual unsigned long __stdcall slot2();
};
struct Source {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual long __stdcall slot3(void *, Device **, void *);
};
struct MGameInput8;
struct Object_001E1968 {
    Object_001E1968(Unknown *);
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall slot3(MGameInput8 *, void *, Device *);
    char unknown_04[0x3e4];
};
struct MGameInput8 {
    virtual void slot0();
    char unknown_04[0xc];
    void *context;
    char unknown_14[0x10];
    Source *source;
    virtual long __stdcall func_0015FD70(void *, void *, void *);
};
// Creates an input device, wraps it, and returns a referenced wrapper.
long __stdcall MGameInput8::func_0015FD70(void *argument1, void *argument2, void *argument3)
{
    long result;
    if (source) {
        *(void **)argument2 = 0;
        Device *device;
        result = source->slot3(argument1, &device, argument3);
        if (result >= 0) {
            Object_001E1968 *entry = new Object_001E1968(0);
            if (!entry) result = 0x8007000e;
            else {
                result = entry->slot3(this, context, device);
                if (result >= 0) { entry->slot1(); *(Object_001E1968 **)argument2 = entry; }
                entry->slot2();
            }
            if (device) device->slot2();
        }
    } else result = 0x800401f0;
    return result;
}
