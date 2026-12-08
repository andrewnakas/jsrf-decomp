/* const: 0x10000 */
extern "C" void *memset(void *destination, int value, unsigned int size);

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// The stage state (object 9): the area and the stage as two words at +0x104c.
struct Stage_00118170 {
    char unknown_0000[0x104c];
    unsigned int area : 16;
    unsigned int stage : 16;
};

// Twelve room/reverb values (0x30 bytes).
struct Room_00118170 {
    int room;
    int roomHigh;
    float rolloff;
    float decay;
    float decayHigh;
    int reflections;
    float reflectionsDelay;
    int reverb;
    float reverbDelay;
    float diffusion;
    float density;
    float reference;
};

// The settings block handed to slot 12 of data_002589F4 (0x48 bytes).
struct Settings_00118170 {
    int size;
    int flags;
    char unknown_08[0x2c];
    int unknown_34;
    int unknown_38;
    Room_00118170 *room;
    int unknown_40;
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
    virtual long __stdcall slot12(unsigned int id, int voice, Settings_00118170 *settings);
};

extern Interface_002589F4 *data_002589F4;

struct SampleBank_00117BA0 {
    unsigned int id;
};

struct Object_00118CB0 {
    char unknown_0000[0x3ec8];
    char place[0x4c];
    int room;
    unsigned int count;
    SampleBank_00117BA0 *banks[1];

    void func_00118170();
};

// Picks the room of the current stage (1 for stage 2, areas 1 and 3; otherwise 0) and hands it, with the
// position block at +0x3ec8, to slot 12 of data_002589F4 for voice 0 of every loaded bank; when the room is the
// one already set (+0x3f14) only the position (flags 0x38) is sent.
void Object_00118CB0::func_00118170()
{
    Room_00118170 rooms[2] = {
        {-10000, -10000, 0.0f, 1.0f, 1.0f, -10000, 0.0f, -10000, 0.0f, 0.0f, 0.0f, 5000.0f},
        {-1000, -1000, 0.0f, 2.81f, 0.14f, 429, 0.014f, 648, 0.021f, 80.0f, 60.0f, 5000.0f},
    };
    int area = 0;
    int kind = 0;
    int stage = 0;
    Stage_00118170 *state = (Stage_00118170 *)data_0022FCE0->func_000128C0(9);
    Settings_00118170 settings;
    memset(&settings, 0, sizeof settings);
    settings.size = sizeof settings;
    if (state) {
        area = state->area;
        stage = state->stage;
    }
    switch (stage) {
    case 2:
        if (area == 1 || area == 3) {
            kind = 1;
        }
        break;
    }
    if (room == kind) {
        settings.flags = 0x38;
        settings.parameters = place;
    } else {
        settings.flags = 0x10000;
        settings.unknown_34 = 3;
        settings.unknown_38 = 0x40000fff;
        settings.room = &rooms[kind];
        settings.parameters = place;
        room = kind;
    }
    for (unsigned int i = 0; i < count; i++) {
        data_002589F4->slot12(banks[i]->id, 0, &settings);
    }
}
