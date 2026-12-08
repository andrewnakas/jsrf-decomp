extern "C" void *memset(void *destination, int value, unsigned int size);

struct Vector3 {
    float x;
    float y;
    float z;
};

// Per-voice parameters (0x4c bytes): a position at +4.
struct Tone_001189D0 {
    int size;
    Vector3 position;
    char unknown_10[0x3c];
};

// The settings block handed to slot 12 of data_002589F4 (0x48 bytes).
struct Settings_001189D0 {
    int size;
    int flags;
    char unknown_08[0x3c];
    void *parameters;
};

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
    virtual long __stdcall slot12(unsigned int id, int voice, Settings_001189D0 *settings);
};

extern Interface_002589F4 *data_002589F4;

struct Object_00118CB0 {
    void func_001189D0(unsigned int id, int voice, Vector3 *position, int unused);
};

// Moves voice `voice` of bank `id` (settings flag 8) to `position`.
void Object_00118CB0::func_001189D0(unsigned int id, int voice, Vector3 *position, int unused)
{
    Tone_001189D0 tone;
    memset(&tone, 0, sizeof tone);
    tone.size = sizeof tone;
    tone.position = *position;
    Settings_001189D0 settings;
    memset(&settings, 0, sizeof settings);
    settings.size = sizeof settings;
    settings.flags = 8;
    settings.parameters = &tone;
    data_002589F4->slot12(id, voice + 1, &settings);
}
