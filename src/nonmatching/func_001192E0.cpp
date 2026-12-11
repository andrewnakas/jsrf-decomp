/* fuzzy: 99.5 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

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
};

extern Interface_002589F4 *data_002589F4;

// The variants of sounds 3 and 4 of bank 10: four channels each.
extern int data_00224FC0[2][4];

float __fastcall func_0014C580(const Vector3 *a, const Vector3 *b);

// One 0x14-byte entry of a bank's sound table.
struct BankSound_00117BA0 {
    int unknown_00;
    unsigned int flags;
    char unknown_08[0x8];
    float range;
};

struct SampleBank_00117BA0 {
    unsigned int id;
    unsigned int count;
    int copies;
    unsigned int flags;
    char unknown_10[0x28];
    BankSound_00117BA0 *sounds;
};

struct Object_00118CB0 {
    char unknown_0000[0x3eb4];
    int value_3eb4;
    char unknown_3eb8[0x4];
    Vector3 position;
    char unknown_3ec8[0x50];
    unsigned int count;
    SampleBank_00117BA0 *banks[1];

    int find(unsigned int id)
    {
        for (unsigned int i = 0; i < count; i++) {
            if (banks[i]->id == id) {
                return i;
            }
        }
        return -1;
    }

    int func_001191D0(unsigned int bank, int sound, int voice, Vector3 *position, int slot);
    int func_001192E0(unsigned int bank, int sound, Vector3 *position);
};

// Plays sound `sound` of bank `bank`: -1 when the bank is not loaded, 0 when the sound is out of range. Fails
// (-1) for sounds flagged 1 while object 2 exists or +0x3eb4 is set, for sounds flagged 2 while object 0x12ac
// exists, and for sounds placed farther than ten times their range from the listener (unless the bank has flag 1).
// Sounds 3 and 4 of bank 10 take the first free variant of data_00224FC0 among as many as there are objects
// 0xc..0x2b plus one (at most 4). Plays on the first free copy (else copy 0) through func_001191D0.
int Object_00118CB0::func_001192E0(unsigned int bank, int sound, Vector3 *position)
{
    void *pause = data_0022FCE0->func_000128C0(2);
    void *menu = data_0022FCE0->func_000128C0(0x12ac);
    unsigned long status;
    int slot = find(bank);
    if (slot < 0) {
        return -1;
    }
    SampleBank_00117BA0 *samples = banks[slot];
    if (samples->count * samples->copies <= (unsigned int)sound) {
        return 0;
    }
    if ((pause || value_3eb4) && (samples->sounds[sound].flags & 1)) {
        return -1;
    }
    if (menu && (samples->sounds[sound].flags & 2)) {
        return -1;
    }
    if (position && !(samples->flags & 1)) {
        float range = samples->sounds[sound].range * 10.0f;
        if (range * range < func_0014C580(&this->position, position)) {
            return -1;
        }
    }
    if (bank == 10 && (sound == 3 || sound == 4)) {
        int players = 1;
        for (int id = 0xc; id <= 0x2b; id++) {
            if (data_0022FCE0->func_000128C0(id)) {
                players++;
            }
        }
        if (players > 4) {
            players = 4;
        }
        for (int i = 0; i < players; i++) {
            data_002589F4->slot13(10, data_00224FC0[sound - 3][i] + 1, &status);
            if (!(status & 0x80000001)) {
                sound = data_00224FC0[sound - 3][i];
                break;
            }
        }
    }
    int voice = 0;
    for (int copy = 0; copy < banks[slot]->copies; copy++) {
        data_002589F4->slot13(bank, sound + banks[slot]->count * copy + 1, &status);
        if (!(status & 0x80000001)) {
            voice = copy;
            break;
        }
    }
    return func_001191D0(bank, sound, voice, position, slot);
}
