/* fuzzy: 97.8 */
/* const: 0x10000 */
/* const: 0x100e0 */
/* const: 0x18503 */
/* const: 0x40110 */
/* const: 0x40000 */
/* const: 0x18007 */
extern "C" void *memset(void *destination, int value, unsigned int size);

struct Game {
    int func_000127E0(int index);
};

extern Game *data_0022FCE0;
extern char data_001E3980[];

// One row of a bank's playback table (20 bytes).
struct BankSlot_00117BA0 {
    int value;
    unsigned int flags;
    int unknown_08;
    int unknown_0C;
    int unknown_10;
};

// A loaded sample bank (0x3c bytes, built by 0x117BA0).
struct SampleBank_00117BA0 {
    unsigned int id;
    unsigned int count;
    unsigned int copies;
    unsigned int flags;
    int unknown_10;
    int *words;
    char **waves;
    int *slots;
    int *loopStarts;
    unsigned int *loopEnds;
    float *volumes;
    float *pitches;
    int *unknown_30;
    int *unknown_34;
    BankSlot_00117BA0 *table;
};

// One 0x38-byte voice record handed to slot 4 of data_002589F4.
struct Voice_00118D70 {
    int size;
    int kind;
    int mode;
    int unknown_0C;
    int index;
    int sample;
    int unknown_18;
    int unknown_1C;
    char *wave;
    int word;
    int unknown_28;
    int unknown_2C;
    int state;
    int unknown_34;
};

// The voice list given to slot 4: its size, the record count and the records.
struct VoiceList_00118D70 {
    int size;
    unsigned int count;
    Voice_00118D70 *voices;
};

// Twelve room/reverb values (0x30 bytes).
struct Room_00118D70 {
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

// Position parameters (0x40 bytes).
struct Place_00118D70 {
    int size;
    char unknown_04[0x20];
    float unknown_24;
    float unknown_28;
    float unknown_2C;
    int unknown_30;
    float closest;
    float farthest;
    int unknown_3C;
};

// Per-voice parameters (0x4c bytes).
struct Tone_00118D70 {
    int size;
    char unknown_04[0x30];
    int unknown_34;
    int unknown_38;
    char unknown_3C[0x10];
};

// The parameters a settings block points at: a position (first call) or a voice tone.
union Parameters_00118D70 {
    Place_00118D70 place;
    Tone_00118D70 tone;
};

// The settings block handed to slot 12 of data_002589F4 (0x48 bytes).
struct Settings_00118D70 {
    int size;
    int flags;
    char unknown_08[0x2c];
    int unknown_34;
    int unknown_38;
    Room_00118D70 *room;
    int unknown_40;
    Parameters_00118D70 *parameters;
};

struct Buffer_00118D70 {
    virtual long __stdcall slot0();
};

struct Interface_002589F4 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4(unsigned int id, VoiceList_00118D70 *list, Buffer_00118D70 **buffer);
    virtual long __stdcall slot5();
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8();
    virtual long __stdcall slot9();
    virtual long __stdcall slot10();
    virtual long __stdcall slot11();
    virtual long __stdcall slot12(unsigned int id, int voice, Settings_00118D70 *settings);
};

extern Interface_002589F4 *data_002589F4;

struct Object_00118CB0 {
    char unknown_0000[0x50];
    Buffer_00118D70 *buffers[0xfb1];
    int unknown_3F14;
    unsigned int count;
    SampleBank_00117BA0 *banks[1];

    void func_00118D70(unsigned int slot);
};

// Builds the voices of bank `slot`: one header record, then `copies` rows of `count` sample voices (looping
// when the sample is not marked 0x10000 and setting 0x1b8 is at most 1), hands them to slot 4 of
// data_002589F4, sets the room and position of the bank and, unless no voice loops (flag 1), the tone of each
// unmarked voice.
void Object_00118CB0::func_00118D70(unsigned int slot)
{
    unsigned int level = data_0022FCE0->func_000127E0(0x1b8);
    SampleBank_00117BA0 *bank = banks[slot];
    unsigned int total = bank->count * bank->copies;
    unsigned int size = (total + 1) * sizeof(Voice_00118D70);
    int looping = 0;
    Voice_00118D70 *voices = (Voice_00118D70 *)operator new(size);
    memset(voices, 0, size);
    voices[0].size = sizeof(Voice_00118D70);
    voices[0].kind = 0x2003;
    voices[0].mode = 0x111;
    voices[0].unknown_18 = (int)data_001E3980;
    unknown_3F14 = -1;
    unsigned int i;
    for (i = 0; i < bank->count; i++) {
        Voice_00118D70 *voice = &voices[i + 1];
        voice->size = sizeof(Voice_00118D70);
        voice->kind = 0x18503;
        if (!(bank->table[i].flags & 0x10000) && level <= 1) {
            voice->mode = 0x40110;
            looping = 1;
        } else {
            voice->mode = 0x40000;
        }
        voice->unknown_0C = 0;
        voice->index = i + 1;
        voice->wave = bank->waves[i];
        voice->word = bank->words[i];
        voice->state = 1;
        if (bank->id >= 100) {
            if (bank->loopEnds[i] > 0) {
                voice->state = 3;
            }
        } else if (bank->slots[i] == 0) {
            voice->state = 3;
        }
    }
    if (!looping) {
        bank->flags |= 1;
    }
    unsigned int copy;
    for (copy = 1; copy < bank->copies; copy++) {
        for (i = 0; i < bank->count; i++) {
            Voice_00118D70 *voice = &voices[bank->count * copy + i + 1];
            voice->size = sizeof(Voice_00118D70);
            voice->kind = 0x18007;
            if (!(bank->table[i].flags & 0x10000) && level <= 1) {
                voice->mode = 0x40110;
            } else {
                voice->mode = 0x40000;
            }
            voice->unknown_0C = 0;
            voice->index = bank->count * copy + i + 1;
            voice->sample = i + 1;
            voice->state = 1;
            if (bank->id >= 100) {
                if (bank->loopEnds[i] > 0) {
                    voice->state = 3;
                }
            } else if (bank->slots[i] == 0) {
                voice->state = 3;
            }
        }
    }
    VoiceList_00118D70 list;
    list.size = sizeof list;
    list.count = total + 1;
    list.voices = voices;
    data_002589F4->slot4(bank->id, &list, &buffers[bank->id]);
    Settings_00118D70 settings;
    memset(&settings, 0, sizeof settings);
    Room_00118D70 room;
    room.room = -10000;
    room.roomHigh = -10000;
    room.reflections = -10000;
    room.reverb = -10000;
    Parameters_00118D70 parameters;
    memset(&parameters.place, 0, sizeof parameters.place);
    Interface_002589F4 *device = data_002589F4;
    settings.parameters = &parameters;
    settings.room = &room;
    settings.size = sizeof settings;
    settings.flags = 0x100e0;
    settings.unknown_34 = 3;
    settings.unknown_38 = 0x40000fff;
    unsigned int id = bank->id;
    room.rolloff = 0.0f;
    room.decay = 1.0f;
    room.decayHigh = 1.0f;
    room.reflectionsDelay = 0.0f;
    room.reverbDelay = 0.0f;
    room.diffusion = 0.0f;
    room.density = 0.0f;
    room.reference = 5000.0f;
    parameters.place.size = sizeof parameters.place;
    parameters.place.unknown_24 = 1.0f;
    parameters.place.unknown_2C = 1.0f;
    parameters.place.closest = 0.1f;
    parameters.place.farthest = 0.2f;
    device->slot12(id, 0, &settings);
    if (!(bank->flags & 1)) {
        for (copy = 0; copy < bank->copies; copy++) {
            for (i = 0; i < bank->count; i++) {
                if (!(bank->table[i].flags & 0x10000)) {
                    BankSlot_00117BA0 *entry = &bank->table[i];
                    memset(&parameters.tone, 0, sizeof parameters.tone);
                    parameters.tone.size = sizeof parameters.tone;
                    parameters.tone.unknown_34 = entry->unknown_0C;
                    parameters.tone.unknown_38 = entry->unknown_10;
                    settings.flags = 0x300;
                    settings.parameters = &parameters;
                    data_002589F4->slot12(bank->id, bank->count * copy + i + 1, &settings);
                }
            }
        }
    }
    operator delete(voices);
}
