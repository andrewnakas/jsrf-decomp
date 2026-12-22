/* sym: ??0Object_001E2008@@QAE@PAUUnknown@@@Z = 0x00165DC0 */
void *__cdecl operator new(unsigned int size);
void __cdecl operator delete(void *memory) throw();
extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);

struct Info;
struct Guid;
struct Unknown;
struct Object_001E1968;

// The input library's blocks, each with its size first: the device information (0x244 bytes), the capabilities (0x2c
// bytes; the device type is the third word), the data format (0x18 bytes) and a word property (0x14 bytes).
struct State {
    unsigned long size;
    unsigned long words[0x90];
};

struct Caps {
    unsigned long size;
    unsigned long flags;
    unsigned long type;
    unsigned long words[8];
};

struct Format {
    unsigned long size;
    unsigned long words[5];
};

struct Property {
    unsigned long size;
    unsigned long headerSize;
    unsigned long object;
    unsigned long how;
    unsigned long data;
};

// The three words copied to +0x14.
struct Triple {
    unsigned long words[3];
};

// The joystick data format and the default words at +0x14.
extern const Format data_001E2188;
extern const Triple data_001E1FCC;

// The input device (the input library's device interface).
struct Device {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall slot3(Caps *caps);
    virtual long __stdcall slot4(int(__stdcall *callback)(const Info *, void *), void *context, unsigned long flags);
    virtual void slot5();
    virtual long __stdcall slot6(unsigned long property, Property *header);
    virtual long __stdcall slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual long __stdcall slot11(const Format *format);
    virtual void slot12();
    virtual long __stdcall slot13(void *window, unsigned long flags);
    virtual void slot14();
    virtual long __stdcall slot15(State *state);
};

// The object at +0x20 (table 0x1E2008, 0x950 bytes).
struct Object_001E2008 {
    Object_001E2008(Unknown *outer);
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall slot3(Object_001E1968 *owner);

    char unknown_04[0x94c];
};

// The callback that receives each of the device's objects.
int __stdcall func_00163820(const Info *instance, void *context);

// Gives the count for the kind of object.
long __stdcall func_00161C90(Object_001E1968 *self, unsigned long kind, unsigned int *count);

// The class whose table is at 0x1E1968.
struct Object_001E1968 {
    virtual long __stdcall func_00162A20(const Guid &id, void **object);
    virtual unsigned long __stdcall func_00177FE0();
    virtual unsigned long __stdcall func_00161C60();
    virtual long __stdcall func_001638D0(void *argument1, void *argument2, void *argument3);
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual long __stdcall func_00161E70(void *argument1, void *argument2, void *argument3);

    char unknown_04[8];
    void *value;
    void *window;
    Triple words;
    Object_001E2008 *child;
    unsigned long unknown_24;
    State state;
    Caps caps;
    Format format;
    char unknown_2b0[0x100];
    Device *device;
    char unknown_3b4[0x10];
    unsigned int count;
};

// Slot 3: sets the object up on an input device: reads its information and capabilities, keeps it (with a
// reference), sets the joystick data format, the cooperative level with the window (second argument) and the
// flags for the kind, the range of every axis (-10000 to 10000) and a dead zone of 2500, lists the device's
// objects to 0x163820, acquires it and creates the object at +0x20 (0x1E2008), which it hands itself. On failure
// lets go of what it made. 0x800401F1 when already set up.
long __stdcall Object_001E1968::func_001638D0(void *argument1, void *argument2, void *argument3)
{
    if (value)
        return 0x800401F1;
    Device *input = (Device *)argument3;
    value = argument1;
    window = argument2;
    memset(&state, 0, sizeof(state));
    state.size = sizeof(state);
    long hr = input->slot15(&state);
    if (hr >= 0) {
        memset(&caps, 0, sizeof(caps));
        caps.size = sizeof(caps);
        hr = input->slot3(&caps);
        if (hr >= 0) {
            input->slot1();
            device = input;
            format = data_001E2188;
            words = data_001E1FCC;
            long result = input->slot11(&format);
            if (result >= 0) {
                result = func_00161C90(this, caps.type, &count);
                if (result >= 0) {
                    result = input->slot13(window, count);
                    if (result >= 0) {
                        func_00161E70((void *)-1, (void *)-10000, (void *)10000);
                        Property property;
                        memset(&property, 0, sizeof(property));
                        property.size = sizeof(property);
                        property.headerSize = 0x10;
                        property.how = 0;
                        property.object = 0;
                        property.data = 2500;
                        input->slot6(5, &property);
                        input->slot4(func_00163820, this, 0);
                        result = input->slot7();
                        if (result >= 0) {
                            child = new Object_001E2008(0);
                            if (!child) {
                                result = 0x8007000E;
                            } else {
                                result = child->slot3(this);
                                if (result >= 0)
                                    return result;
                                if (child) {
                                    child->slot2();
                                    child = 0;
                                }
                            }
                        }
                    }
                }
            }
            if (device) {
                device->slot2();
                device = 0;
            }
            return result;
        }
    }
    return hr;
}
