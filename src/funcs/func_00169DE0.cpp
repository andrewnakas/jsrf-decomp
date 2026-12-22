struct Guid;
struct Target;
struct Unknown;
struct Buffer;

// The DirectSound object at +0xc: its add-reference (0x19E4C6) and release (0x19E4DC).
struct Sound;
unsigned long __stdcall func_0019E4C6(Sound *sound);
unsigned long __stdcall func_0019E4DC(Sound *sound);

// The voice's description: its size (0xc), the number of parts and the parts (0x38 bytes each).
struct Part {
    char unknown_00[0x38];
};

struct Description {
    unsigned long size;
    unsigned long count;
    Part *parts;
};

// The class whose table is at 0x1E3B00: the voices MGameSound8 makes (0x30 bytes).
struct Object_001E3B00 {
    virtual long __stdcall func_00169D50(const Guid &id, void **object);
    virtual unsigned long __stdcall func_00177FE0();
    virtual unsigned long __stdcall func_00169550();
    virtual long __stdcall func_00169DE0(Sound *sound, const Description *description);
    virtual long __stdcall func_00169F50();
    virtual long __stdcall func_001695A0(void *argument);
    virtual long __stdcall func_0016AE50(unsigned int index, Buffer *buffer);
    virtual long __stdcall func_00169E90(void *argument1, void *argument2);
    virtual long __stdcall func_0016A5C0(void *argument);
    virtual long __stdcall func_00169580(Target *target, void *argument);
    virtual long __stdcall func_0016B6D0(unsigned int index, Buffer *buffer);
    virtual long __stdcall func_0016B240(void *argument);
    virtual long __stdcall func_00169960(unsigned int index, void *argument);
    virtual long __stdcall func_00169FA0(unsigned int index, void *argument);
    virtual long __stdcall func_001699B0(unsigned int index, void *argument);
    virtual long __stdcall func_0016A030(unsigned int index, void *argument);
    virtual long __stdcall func_0016A0C0(unsigned int index, void *argument);
    virtual long __stdcall func_0016A150(unsigned int index, void *argument1, void *argument2);
    virtual long __stdcall func_0016A1F0(unsigned int index, void *argument1, void *argument2);
    virtual long __stdcall func_0016A290(unsigned int index);
    virtual long __stdcall func_0016A310(unsigned int index);
    virtual long __stdcall func_0016A390(unsigned int index, void *argument);
    virtual long __stdcall func_00169A60(unsigned int index, void *argument);
    virtual long __stdcall func_0016A420(unsigned int index, void *argument);
    virtual long __stdcall func_0016A4B0(unsigned int index, void *argument);
    virtual long __stdcall func_00169A00(unsigned int index, void *argument1, void *argument2);
    virtual long __stdcall func_00169EF0(void *argument1, void *argument2);
    virtual long __stdcall func_00169AB0(unsigned int index, void *argument);
    virtual long __stdcall func_00169B00(unsigned int index, void *argument1, void *argument2);
    virtual long __stdcall func_00169B60(unsigned int index, void *argument);
    virtual long __stdcall func_00169BB0(unsigned int index, void *argument);
    virtual long __stdcall func_00169C00(unsigned int index, void *argument);
    virtual long __stdcall func_00169C50(unsigned int index, void *argument);
    virtual long __stdcall func_00169CA0(unsigned int index, void *argument);
    virtual long __stdcall func_00169CF0(unsigned int index, void *argument1, void *argument2);

    Unknown *outer;
    long references;
    Sound *sound;
};

// Slot 3, initialise: keeps a reference to the DirectSound object and adds each part of the description (slot 5).
// When a part fails, slot 8 undoes the parts and the DirectSound object is let go again. 0x800401F1 when already
// initialised, E_INVALIDARG without a DirectSound object or a description of size 0xc.
long __stdcall Object_001E3B00::func_00169DE0(Sound *sound, const Description *description)
{
    long result;
    if (this->sound) {
        result = 0x800401F1;
    } else {
        if (sound && description && description->size == 0xc) {
            func_0019E4C6(sound);
            this->sound = sound;
            unsigned int i = 0;
            if (i < description->count) {
                do {
                    result = func_001695A0(&description->parts[i]);
                    if (0 > result)
                        break;
                    i++;
                } while (i < description->count);
            } else {
                // FAKEMATCH: the volatile read takes the result for no parts (0) from the counter's stack slot.
                // Retail does so: 0x00169E1C stores 0 in [esp+0x14], 0x00169E49 loads edi from it when the
                // loop is skipped.
                result = *(volatile unsigned int *)&i;
            }
            if (result < 0)
                func_0016A5C0(0);
            if (result < 0) {
                if (this->sound) {
                    func_0019E4DC(this->sound);
                    this->sound = 0;
                }
            }
        } else {
            result = 0x80070057;
        }
    }
    return result;
}
