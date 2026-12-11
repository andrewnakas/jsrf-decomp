struct Device {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
};

struct Registered;
struct Object_001E19E0;

struct DeviceList {
    char allocator;
    Device **first;
    Device **last;
    Device **end;
};

struct RegisteredList {
    unsigned int size() const
    {
        return first ? (unsigned int)(last - first) : 0;
    }
    void func_001615F0(unsigned int count, Registered *value);

    char allocator;
    Registered **first;
    Registered **last;
    Registered **end;
};

struct Entry {
    char data[0x114];
};

struct Layout {
    unsigned long size;
    unsigned long count;
    Entry *entries;
};

struct MGameInput8 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual long __stdcall func_0015FE60(void *argument, Object_001E19E0 **object);
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual long __stdcall func_00161B00(void *argument);
    virtual long __stdcall func_0015FFB0();

    char unknown_04[0x20];
    void *inner;
    DeviceList devices;
    RegisteredList registered;
    unsigned long unknown_48;
};

// Configures the registered input maps from a layout descriptor, retaining only devices that remain referenced.
long __stdcall MGameInput8::func_00161B00(void *argument)
{
    long result;
    if (inner) {
        if (registered.size() != 0)
            result = 0x800401f1;
        else {
            Layout *layout = (Layout *)argument;
            if (layout && layout->size == sizeof(Layout)) {
                unknown_48 = (unsigned long)layout;
                result = 0;
                registered.func_001615F0(layout->count, 0);
                for (Device **at = devices.first; at != devices.last; ++at) {
                    if (*at)
                        (*at)->slot1();
                }
                for (unsigned long i = 0; i < layout->count; ++i) {
                    Object_001E19E0 **object = (Object_001E19E0 **)&registered.first[i];
                    result = func_0015FE60(&layout->entries[i], object);
                    if (result < 0)
                        break;
                }
                if (result < 0)
                    func_0015FFB0();
                else {
                    for (Device **at = devices.first; at != devices.last; ++at) {
                        if (*at && (*at)->slot2() == 1) {
                            if (*at) {
                                (*at)->slot2();
                                *at = 0;
                            }
                        }
                    }
                }
            } else
                result = 0x80070057;
        }
    } else
        result = 0x800401f0;
    return result;
}
