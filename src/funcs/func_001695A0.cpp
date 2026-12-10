/* sym: ??0Object_001E3C08@@QAE@PAUUnknown@@@Z = 0x001722F0 */
/* sym: ??0Object_001E3B90@@QAE@PAUUnknown@@@Z = 0x0016F020 */
/* const: 0x10000 */
/* const: 0x20000 */
extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);
extern "C" char *__cdecl func_0017C750(char *destination, const char *source, unsigned int size);
void *operator new(unsigned int size);
void operator delete(void *memory);

struct Unknown;

struct Block16_001695A0 {
    unsigned long w[4];
};

struct Voice_001695A0 {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall slot3(void *desc);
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
    virtual long __stdcall slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual long __stdcall slot21(void *desc);
};

struct Object_001E3C08 : Voice_001695A0 {
    Object_001E3C08(Unknown *outer);
    char unknown_04[0x844];
};

struct Object_001E3B90 : Voice_001695A0 {
    Object_001E3B90(Unknown *outer);
    char unknown_04[0x96c];
};

struct InputDesc_001695A0 {
    unsigned long size;
    unsigned long flags;
    unsigned long value_08;
    unsigned long value_0c;
    unsigned long index_10;
    unsigned long index_14;
    unsigned long value_18;
    unsigned long value_1c;
    unsigned long value_20;
    unsigned long value_24;
    Block16_001695A0 *block_28;
    unsigned long unknown_2c;
    unsigned long value_30;
    unsigned long value_34;
};

struct InitDescAligned_001695A0 {
    unsigned long size;
    unsigned long flags;
    void *sound;
    unsigned long value_0c;
    union {
        struct {
            union {
                unsigned long u10;
                Voice_001695A0 *held;
            };
            unsigned long u14;
            unsigned long u18;
            unsigned short u1c;
        };
        char path0[0x104];
    };
    char path1[0x104];
    unsigned long value_218;
    Block16_001695A0 block_21c;
    unsigned long value_22c;
    unsigned long unknown_230;
    unsigned long value_234;
    unsigned long value_238;
};

struct Object_001E3B00 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual long __stdcall func_001695A0(void *argument);
    virtual long __stdcall slot6(unsigned long index, Voice_001695A0 *voice);
    virtual long __stdcall slot7(unsigned long index, Voice_001695A0 **voice);
    virtual void slot8();
    virtual void slot9();
    virtual long __stdcall slot10(unsigned long index, Voice_001695A0 *voice);

    char unknown_04[8];
    void *sound;
};

// Slot 5 of Object_001E3B00: translates the 0x38-byte creation descriptor into a 0x23c-byte
// internal descriptor and either updates an existing voice (flag 0x20000) or allocates a new
// Object_001E3C08 (streaming) or Object_001E3B90 (buffered) voice and registers it.
long __stdcall Object_001E3B00::func_001695A0(void *argument)
{
    long result;
    if (sound) {
        InputDesc_001695A0 *input = (InputDesc_001695A0 *)argument;
        if (input && input->size == 0x38 && (input->flags & 2)) {
            InitDescAligned_001695A0 desc;
            memset(&desc, 0, sizeof(desc));
            desc.size = sizeof(desc);
            desc.sound = sound;
            desc.flags = 0x80000001;
            if (input->flags & 1) {
                desc.flags |= 2;
                desc.value_0c = input->value_08;
            }
            if (input->flags & 8) {
                desc.flags |= 0x20;
                desc.u10 = input->value_18;
            } else if ((input->flags & 0x2000) && input->value_18) {
                desc.flags |= 0x800;
                desc.value_22c = input->value_18;
            }
            if (input->flags & 0x20) {
                desc.flags |= 0x40;
                desc.u14 = input->value_1c;
            } else if ((input->flags & 0x10) && input->value_1c) {
                desc.flags |= 4;
                func_0017C750(desc.path0, (const char *)input->value_1c, 0x104);
                desc.path0[0x103] = 0;
            }
            if (input->flags & 0x80) {
                desc.flags |= 0x80;
                desc.u18 = input->value_20;
            } else if ((input->flags & 0x100) && input->value_20) {
                desc.flags |= 0x200;
                desc.u10 = input->value_20;
            } else if ((input->flags & 0x40) && input->value_20) {
                desc.flags |= 8;
                func_0017C750(desc.path1, (const char *)input->value_20, 0x104);
                desc.path1[0x103] = 0;
            }
            if (input->flags & 0x800) {
                desc.flags |= 0x100;
                desc.u1c = (unsigned short)input->value_24;
            } else if ((input->flags & 0x400) && input->value_24) {
                desc.flags |= 0x400;
                desc.u14 = input->value_24;
            } else if ((input->flags & 0x200) && input->value_24) {
                desc.flags |= 0x10;
                desc.value_218 = input->value_24;
            }
            if ((input->flags & 0x1000) && input->block_28) {
                desc.flags |= 0x1000;
                desc.block_21c = *input->block_28;
            }
            if (input->flags & 0x8000)
                desc.value_234 = input->value_30;
            if ((input->flags & 0x8000) && (input->value_30 & 0x10))
                desc.value_238 = input->value_34;
            if (input->flags & 4) {
                Voice_001695A0 *held;
                if (slot7(input->index_14, &held) >= 0) {
                    held->slot1();
                    desc.flags |= 0x8000;
                    desc.held = held;
                    if (held)
                        held->slot2();
                }
            }
            if (input->flags & 0x20000) {
                Voice_001695A0 *existing;
                result = slot7(input->index_10, &existing);
                if (result >= 0) {
                    result = existing->slot21(&desc);
                    if (result >= 0 && !(input->flags & 0x80000000))
                        result = existing->slot14();
                    if (existing)
                        existing->slot2();
                }
            } else {
                Voice_001695A0 *voice;
                if (desc.flags & 0x10)
                    voice = new Object_001E3C08(0);
                else
                    voice = new Object_001E3B90(0);
                if (!voice) {
                    result = 0x8007000e;
                } else {
                    result = voice->slot3(&desc);
                    if (result >= 0) {
                        if (!(input->flags & 0x80000000))
                            result = voice->slot14();
                        if (result >= 0) {
                            result = slot6(input->index_10, voice);
                            if (result >= 0 && (input->flags & 0x10000))
                                slot10(input->value_0c, voice);
                        }
                    }
                    voice->slot2();
                }
            }
        }
    } else {
        result = 0x800401f0;
    }
    return result;
}
