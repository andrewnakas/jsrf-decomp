/* fuzzy: 99.0 */
/* const: 0x10000 */
struct Vector3;

struct Interface_002589F4 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5();
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8();
    virtual long __stdcall slot9();
    virtual long __stdcall slot10();
    virtual long __stdcall slot11();
    virtual long __stdcall slot12();
    virtual long __stdcall slot13(unsigned int bank, int channel, unsigned long *status);
    virtual long __stdcall slot14(unsigned int bank, int channel, int flags);
    virtual long __stdcall slot15(unsigned int bank, int channel, int value);
    virtual long __stdcall slot16();
    virtual long __stdcall slot17(unsigned int bank, int channel, int minimum, int volume);
};

struct Sound_001191D0 {
    int unknown_00;
    unsigned int flags;
    char unknown_08[0xc];
};

// A sound bank (destructor 0x117E10).
struct Object_00117E10 {
    unsigned int index;
    int voices;
    int users;
    char unknown_0c[0x1c];
    float *levels;
};

struct Object_00118CB0 {
    char unknown_0000[0x3eb8];
    float fade;
    char unknown_3ebc[0x5c];
    unsigned int count;
    Object_00117E10 *banks[1];

    int func_00118A60(int sound, Vector3 *position);
    int func_001191D0(unsigned int bank, int sound, int voice, Vector3 *position, int slot);
};

extern Interface_002589F4 *data_002589F4;
extern Sound_001191D0 *data_00224ED8[100];

// Plays sound `sound` of bank `bank` (loaded at list slot `slot`) on voice `voice`: sets its level to 1, sets the
// channel's volume from the fade at +0x3eb8 ((1 - fade)^2 * -2500, or -9999 at no fade; slot 17), places it
// with func_00118A60 unless the bank's table marks the sound with 0x10000, resets the channel (slot 15) when
// slot 13 reports it busy, and starts it (slot 14, 0x20). Returns bank << 16 | sound, or -1 when it fails.
int Object_00118CB0::func_001191D0(unsigned int bank, int sound, int voice, Vector3 *position, int slot)
{
    banks[slot]->levels[sound] = 1.0f;
    float level = 1.0f - fade;
    int channel = banks[slot]->voices * voice + sound + 1;
    int volume;
    if (level == 1.0f) {
        volume = -9999;
    } else {
        volume = (int)(level * level * -2500.0f);
    }
    data_002589F4->slot17(bank, channel, -10000, volume);
    if (bank < 100) {
        if (!(data_00224ED8[bank][sound].flags & 0x10000)) {
            func_00118A60(bank << 16 | sound, position);
        }
    } else {
        func_00118A60(bank << 16 | sound, position);
    }
    unsigned long status;
    data_002589F4->slot13(bank, channel, &status);
    if (status & 0x80000001) {
        data_002589F4->slot15(bank, channel, 0);
    }
    if (data_002589F4->slot14(bank, channel, 0x20) >= 0) {
        return bank << 16 | sound;
    }
    return -1;
}
