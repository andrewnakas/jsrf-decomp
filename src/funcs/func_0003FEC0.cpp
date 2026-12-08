struct Vector3 {
    float x;
    float y;
    float z;
};

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);

struct Matrix_001BA950;
void __fastcall func_001BA8F0(Matrix_001BA950 *matrix);

struct Motion_0005F060;
int func_0005E030(Motion_0005F060 *motion, float *time, float speed, int loop);

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_000607B0 {
    int func_000651E0(int kind, void *position, Vector3 *direction);
};

// One part of an effect entry (0xb8 bytes).
struct Part_0003EE90 {
    char unknown_00[0x90];
    float scale;
    char unknown_94[0x24];
};

// An effect entry: its parts (+0x94) and their count (+0x98), its key (+0x9c), three bits per part (+0xa4) and the
// ones wanted (+0xa8), a matrix (+0xfc) and the next entry of its bucket (+0x104).
struct Entry_0003E720 {
    char unknown_00[0x94];
    Part_0003EE90 *parts;
    unsigned int count;
    int key;
    int unknown_a0;
    unsigned int slots;
    unsigned int wanted;
    char unknown_ac[0x38];
    int unknown_e4;
    char unknown_e8[0x14];
    Matrix_001BA950 *matrix;
    char unknown_100[4];
    Entry_0003E720 *next;
};

// The table at 0x2314B0: entries hashed by the low byte of their key (heads at +0x8).
struct Object_0003E750 {
    void *vtable;
    unsigned int count;
    Entry_0003E720 *buckets[0x100];

    void func_0003F410(int key, int value);

    Entry_0003E720 *find(int key)
    {
        int index = key & 0xff;
        for (Entry_0003E720 *entry = buckets[index]; entry; entry = entry->next) {
            if (entry->key == key)
                return entry;
        }
        return 0;
    }
};

extern Object_0003E750 data_002314B0;

struct Item_0003F4E0 {
    char unknown_00[8];
    int kind;
};

// The node class whose table is at 0x1CA558.
struct Object_0003F760 {
    char unknown_00[0x4c];
    unsigned int slots;
    unsigned int wanted;
    char unknown_54[4];
    int key;
    char unknown_5c[4];
    int state;
    char unknown_64[0x18];
    Motion_0005F060 *motion;
    float time;
    char unknown_84[8];
    Item_0003F4E0 *item;
    char unknown_90[0xfc];
    int effect;

    void func_0003F7F0();
    void func_0003FEC0();
};

// Runs the motion at +0x7c (half speed) and then, by the state at +0x60: 0 clears +0xa0 of the effect entry (key at
// +0x58); 1 sets it when one of its parts is fully shown, grows the parts, marks the entry (+0xe4) when the item's
// kind is 5 and, for a marked entry with a matrix that is not flagged, makes object 0xe8 spawn effect 0x1c (+0x18c)
// at the matrix's origin along its y axis; 2 copies this object's three bits per part into the entry (clearing the
// scale of each part that changes), grows the parts and keeps the entry's bits. Then func_0003F7F0.
void Object_0003F760::func_0003FEC0()
{
    func_0005E030(motion, &time, 0.5f, 0);
    switch (state) {
    case 0:
        data_002314B0.func_0003F410(key, 0);
        break;
    case 1: {
        Entry_0003E720 *entry = data_002314B0.find(key);
        unsigned int i;
        for (i = 0; i < entry->count; i++) {
            if ((entry->slots & 7 << (i * 3)) == 7 << (i * 3))
                break;
        }
        if (i < entry->count) {
            Entry_0003E720 *found = data_002314B0.find(key);
            if (found)
                found->unknown_a0 = 1;
        } else {
            Entry_0003E720 *found = data_002314B0.find(key);
            if (found)
                found->unknown_a0 = 0;
        }
        for (i = 0; i < entry->count; i++) {
            if ((entry->slots >> (i * 3) & 7) != 7) {
                if (entry->parts[i].scale < 1.5f)
                    entry->parts[i].scale += 0.05f;
                if (entry->parts[i].scale > 1.5f)
                    entry->parts[i].scale = 1.5f;
            }
        }
        if (item->kind == 5) {
            Entry_0003E720 *found = data_002314B0.find(key);
            if (found)
                found->unknown_e4 = 1;
        }
        if (entry->unknown_e4 && !entry->unknown_a0 && entry->matrix) {
            Object_000607B0 *object = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
            if (object) {
                func_001BAA00();
                func_001BA8F0(entry->matrix);
                Vector3 position;
                func_001BAB20(&position, 0);
                Vector3 axisY = {0.0f, 1.0f, 0.0f};
                Vector3 direction;
                func_001BAC00(&direction, &axisY);
                if (effect < 0)
                    effect = object->func_000651E0(0x1c, &position, &direction);
                func_001BAA50();
            }
        }
        break;
    }
    case 2: {
        Entry_0003E720 *entry = data_002314B0.find(key);
        for (unsigned int i = 0; i < entry->count; i++) {
            unsigned int bits = slots >> (i * 3) & 7;
            if ((entry->slots >> (i * 3) & 7) != bits) {
                entry->wanted = entry->wanted & ~(7 << (i * 3)) | bits << (i * 3);
                entry->parts[i].scale = 0.0f;
            }
        }
        for (unsigned int i = 0; i < entry->count; i++) {
            if ((entry->slots >> (i * 3) & 7) != 7) {
                if (entry->parts[i].scale < 1.5f)
                    entry->parts[i].scale += 0.05f;
                if (entry->parts[i].scale > 1.5f)
                    entry->parts[i].scale = 1.5f;
            }
        }
        slots = entry->slots;
        wanted = entry->wanted;
        break;
    }
    }
    func_0003F7F0();
}
