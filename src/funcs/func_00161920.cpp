extern "C" int __cdecl memcmp(const void *first, const void *second, unsigned int size);
void __cdecl operator delete(void *memory) throw();

struct Guid {
    unsigned long data1;
    unsigned short data2;
    unsigned short data3;
    unsigned char data4[8];
};

// The device class id the enumeration skips (0x1E4CA4).
extern const Guid data_001E4CA4;

// The 0x244-byte entries the enumeration fills in (DirectInput's DIDEVICEINSTANCEA): the size, then the instance id.
struct Info {
    unsigned long size;
    Guid instance;
    char unknown_14[0x230];
};

// A std::vector of them: empty when made, its block freed when destroyed.
struct InfoList {
    InfoList()
    {
        first = 0;
        last = 0;
        end = 0;
    }
    ~InfoList()
    {
        if (first)
            operator delete(first);
        first = 0;
        last = 0;
        end = 0;
    }
    unsigned int size() const
    {
        return first == 0 ? 0 : last - first;
    }
    bool func_00160050() const;

    char allocator;
    Info *first;
    Info *last;
    Info *end;
};

struct Registered;

// A std::vector of pointers.
struct RegisteredList {
    unsigned int size() const
    {
        return first == 0 ? 0 : last - first;
    }
    void func_00161780(Registered *const &value);

    char allocator;
    Registered **first;
    Registered **last;
    Registered **end;
};

// The enumeration callback 0x1618D0: appends each entry to the list it is given.
int __stdcall func_001618D0(const Info *instance, void *list);

// The inner DirectInput object at +0x24.
struct Inner {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual long __stdcall slot4(unsigned long type, int(__stdcall *callback)(const Info *, void *), void *context,
                                 unsigned long flags);
};

struct MGameInput8 {
    virtual long __stdcall func_0015FD70(void *argument1, void *argument2, void *argument3);
    long __stdcall func_00161920();

    char unknown_04[0x14];
    unsigned long unknown_18;
    char unknown_1c[8];
    Inner *inner;
    RegisteredList devices;
};

// Enumerates the attached devices into a list; when none are known yet, wraps every one but the skipped class
// (through 0x15FD70) and appends it to the device list, otherwise checks that the counts agree.
long __stdcall MGameInput8::func_00161920()
{
    if (inner) {
        InfoList infos;
        unknown_18 = 0;
        long result = inner->slot4(0, func_001618D0, &infos, 1);
        if (result >= 0) {
            if (devices.size() == 0 && !infos.func_00160050()) {
                for (Info *info = infos.first; info != infos.last; info++) {
                    Registered *device = 0;
                    if (memcmp(&info->instance, &data_001E4CA4, sizeof(Guid)))
                        MGameInput8::func_0015FD70(&info->instance, &device, 0);
                    devices.func_00161780(device);
                }
                result = 1;
            } else
                result = devices.size() == infos.size() ? 0 : 0x80004005;
        }
        return result;
    }
    return 0x800401F0;
}
