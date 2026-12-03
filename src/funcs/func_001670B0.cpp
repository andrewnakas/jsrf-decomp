struct Buffer { void *data; unsigned short count; };
struct Object_001E3828 {
    virtual void slot0();
    char unknown_04[0x10];
    void *device;
    void *buffer;
    unsigned long last;
    virtual long __stdcall func_001670B0(void *, unsigned long version, const Buffer *buffer);
};
long __stdcall func_00166CD0(Object_001E3828 *self);
// Accepts version 0x800 and a nonempty input buffer, then initialises the device.
long __stdcall Object_001E3828::func_001670B0(void *, unsigned long version, const Buffer *source)
{
    long result;
    if (device) return 0x800401f1;
    if (version == 0x800) {
        if (source->data && source->count) {
            buffer = source->data;
            last = source->count - 1;
            result = func_00166CD0(this);
        } else goto failed;
    } else if (version > 0x800) result = 0x8007047e;
    else goto failed;
    return result;
failed:
    return 0x80004005;
}
