/* fuzzy: 98.2 */
extern "C" void *memset(void *, int, unsigned int);
extern "C" void *memcpy(void *, const void *, unsigned int);

struct Vector3 {
    float x;
    float y;
    float z;
};

// One sound of a bank (0x14 bytes).
struct Sound_00118A60 {
    char unknown_00[0x10];
    float range;
};

struct Bank_00118A60 {
    int id;
    char unknown_04[8];
    unsigned int flags;
    char unknown_10[0x28];
    Sound_00118A60 *sounds;
};

struct Node_00118A60 {
    char unknown_00[0x44];
    Vector3 position;

    Vector3 *getPosition()
    {
        return &position;
    }
};

struct Object_00118CB0 {
    char unknown_0000[0x3ebc];
    Vector3 listener;
    char unknown_3ec8[0x50];
    unsigned int count;
    Bank_00118A60 *banks[256];

    int find(int id)
    {
        for (unsigned int i = 0; i < count; i++) {
            if (banks[i]->id == id) {
                return i;
            }
        }
        return -1;
    }

    int func_00117F40(int id, unsigned int index);
    void func_001189D0(unsigned int id, int voice, Vector3 *position, int unused);
    int func_00118A60(int sound, Vector3 *position);
};

struct Game {
    void *func_000128C0(int id);
};

float __fastcall func_0014C580(const Vector3 *a, const Vector3 *b);

extern Game *data_0022FCE0;

// Plays the sound `sound` (bank id in the high word, index in the low word) at `position`, or at object 0x4c's
// position (+0x44) when none is given; a sound of a bank without flag 1 that is further from the listener (+0x3ebc)
// than ten times its range is passed to func_00117F40 instead. Returns 1 when the sound was started.
int Object_00118CB0::func_00118A60(int sound, Vector3 *position)
{
    if (sound < 0) {
        return 0;
    }
    int id = (sound >> 16) & 0xffff;
    unsigned int index = sound & 0xffff;
    int slot = find(id);
    if (slot < 0) {
        return 0;
    }
    Bank_00118A60 *bank = banks[slot];
    Vector3 at;
    if (position) {
        if (!(bank->flags & 1)) {
            float range = bank->sounds[index].range * 10.0f;
            float limit = range * range;
            if (limit < func_0014C580(&listener, position)) {
                func_00117F40(id, index);
                return 0;
            }
        }
        at = *position;
    } else {
        Node_00118A60 *player = (Node_00118A60 *)data_0022FCE0->func_000128C0(0x4c);
        if (player) {
            at = *player->getPosition();
        } else {
            memset(&at, 0, sizeof(at));
        }
    }
    func_001189D0(id, index, &at, slot);
    return 1;
}
