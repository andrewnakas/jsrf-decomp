struct Effect_00162AB0 {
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
    virtual long __stdcall slot10();
};

struct EffectDesc_00162AB0 {
    unsigned long kind;
    unsigned long duration;
    unsigned long axis;
    long first;
    long second;
    unsigned long third;
    long fourth;
};

struct Object_001E1968 {
    virtual void slot0();
    virtual long __stdcall func_00162AB0(void *argument1, void *argument2);

    long __stdcall func_00162010(unsigned long duration, unsigned long axis, long first, long second, void **output);
    long __stdcall func_001620F0(unsigned long duration, unsigned long axis, long first, void **output);
    long __stdcall func_001621C0(unsigned long duration, unsigned long axis, long first, long second, void **output);
    long __stdcall func_00162390(unsigned long duration, unsigned long axis, long first, long second,
                                 unsigned long alternate, long fourth, void **output);
    long __stdcall func_00162420(unsigned long duration, unsigned long axis, long first, long second, long third,
                                 long fourth, void **output);

    char unknown_04[0x3ac];
    void *device;
};

// Creates a force-feedback effect by kind (1..5) using the matching helper and downloads it via slot 10.
long __stdcall Object_001E1968::func_00162AB0(void *argument1, void *argument2)
{
    long result;
    if (device) {
        if (argument1 && argument2) {
            EffectDesc_00162AB0 *desc = (EffectDesc_00162AB0 *)argument1;
            void **output = (void **)argument2;
            switch (desc->kind) {
            case 1:
                result = func_00162010(desc->duration, desc->axis, desc->first, desc->second, output);
                break;
            case 2:
                result = func_001620F0(desc->duration, desc->axis, desc->first, output);
                break;
            case 3:
                result = func_001621C0(desc->duration, desc->axis, desc->first, desc->second, output);
                break;
            case 4:
                result = func_00162390(desc->duration, desc->axis, desc->first, desc->second, desc->third, desc->fourth,
                                       output);
                break;
            case 5:
                result = func_00162420(desc->duration, desc->axis, desc->first, desc->second, (long)desc->third,
                                       desc->fourth, output);
                break;
            default:
                *output = 0;
                result = 0x80004002;
                break;
            }
            if (result >= 0)
                result = ((Effect_00162AB0 *)*output)->slot10();
        } else {
            result = 0x80070057;
        }
    } else {
        result = 0x800401f0;
    }
    return result;
}
