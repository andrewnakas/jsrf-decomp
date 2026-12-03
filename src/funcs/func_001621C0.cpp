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
    long __stdcall func_001621C0(unsigned long duration, unsigned long axis, long first, long second, void **output);
    char unknown_04[0x3ac];
    Device *device;
};

extern const Guid data_001E20B8;

// Creates a one-axis effect with 24 bytes of type-specific parameters.
long __stdcall Object_001E1968::func_001621C0(unsigned long duration, unsigned long axis, long first, long second, void **output)
{
    if (device) {
        if (output) {
            unsigned long axisValue;
            long direction;
            long values[6];
            Effect effect;
            values[0] = first;
            values[1] = second;
            values[2] = second;
            values[3] = 10000;
            values[4] = 10000;
            values[5] = 0;
            axisValue = axis;
            direction = 0;
            effect.size = 0x38;
            effect.flags = 0x12;
            effect.duration = duration;
            effect.samplePeriod = 10000;
            effect.gain = 10000;
            effect.trigger = -1;
            effect.repeat = 0;
            effect.axes = 1;
            effect.axis = &axisValue;
            effect.direction = &direction;
            effect.envelope = 0;
            effect.dataSize = 24;
            effect.data = values;
            return slot8(data_001E20B8, &effect, output, 0);
        }
        return 0x80070057;
    }
    return 0x800401f0;
}
