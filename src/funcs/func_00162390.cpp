struct Guid { unsigned long words[4]; };
struct Effect {
    unsigned long size, flags, duration, samplePeriod, gain, trigger, repeat, axes;
    unsigned long *axis;
    long *direction;
    void *envelope;
    unsigned long dataSize;
    void *data;
    unsigned long startDelay;
};
struct Device {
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
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual long __stdcall slot18(const Guid &id, Effect *effect, void **output, void *outer);
};
struct Object_001E1968 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual long __stdcall slot8(const Guid &id, Effect *effect, void **output, void *outer);
    long __stdcall func_001622A0(const Guid &id, unsigned long duration, unsigned long axis,
        long first, long second, long third, long fourth, void **output);
    long __stdcall func_00162420(unsigned long duration, unsigned long axis,
        long first, long second, long third, long fourth, void **output);
    long __stdcall func_00162390(unsigned long duration, unsigned long axis,
        long first, long second, unsigned long alternate, long fourth, void **output);
    char unknown_04[0x3ac];
    Device *device;
};

extern const Guid data_001E20C8;
extern const Guid data_001E20D8;

// Chooses one of two effect identifiers, with its fifth data value fixed to zero.
long __stdcall Object_001E1968::func_00162390(unsigned long duration, unsigned long axis,
    long first, long second, unsigned long alternate, long fourth, void **output)
{
    Guid id;
    if (alternate)
        id = data_001E20C8;
    else
        id = data_001E20D8;
    return func_001622A0(id, duration, axis, first, second, 0, fourth, output);
}
