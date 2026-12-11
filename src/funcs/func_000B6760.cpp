struct Vector3 {
    float x;
    float y;
    float z;
};

struct Matrix_001BA950 {
    float m[4][4];
};

struct Model_000178B0;

// A motion: its frame count at +0x2.
struct Motion_0005F060 {
    short unknown_00;
    short frames;
};

struct Item_00016200 {
    char unknown_00[4];
};

struct Object_00016200 {
    void func_0001D940(void **reference);
    void func_00016240(Item_00016200 *item);
    void func_000178B0(Model_000178B0 *model, Motion_0005F060 *motion, float time);
    void func_0001B500(int id);
};

extern Object_00016200 data_0022FCE8;

struct Object_0006A960 {
    int func_0006AAA0(Vector3 *position, int hint);
    float func_0006AC40(Vector3 *position, int hint);
};

extern Object_0006A960 data_0020C6C0;

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_000607B0 {
    int func_000651E0(int kind, void *position, Vector3 *direction);
    void func_00060930(int key, int value);
    void func_000606C0(int key, Vector3 *value);
};

struct Object_00047470 {
    virtual ~Object_00047470();

    void *surface;
    void *frames;
    char unknown_0c[0x4];
    int mode;
    char unknown_14[0x8];
    unsigned int count;
    Matrix_001BA950 *matrices;

    void func_00047970(void *data, int argument);
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAC50(int *angles, int order);
void __fastcall func_001BB270(float *scale);
void __fastcall func_001BADB0(Vector3 *position);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);

// One of the node's entries (0x248 bytes).
struct Entry_000B5CC0 {
    int used;
    char unknown_004[8];
    int state;
    int kind;
    char unknown_014[0x18];
    float scale[3];
    char unknown_038[4];
    int type;
    char unknown_040[4];
    int sound;
    unsigned int flags;
    char unknown_04c[0x58];
    float startTime;
    char unknown_0a8[4];
    int effect;
    char unknown_0b0[4];
    int cell;
    float height;
    char unknown_0bc[4];
    Vector3 position;
    int angles[3];
    Vector3 direction;
    Vector3 origin;
    Object_00047470 *object;
    char unknown_0f4[4];
    int effects[2];
    char unknown_100[0x38];
    int shown;
    unsigned int keyCount;
    int *keys;
    Motion_0005F060 *motion;
    float time;
    float speed;
    char unknown_150[0xe8];
    int registered;
    Model_000178B0 *model;
    Item_00016200 item;
    char unknown_244[4];
};

// One of 17 direct children of Node that share slots 4, 6, 12 and 15 (table 0x1CD910).
struct Object_000B5CC0 {
    char unknown_000[0x44];
    Entry_000B5CC0 *entries;
    unsigned int count;

    void func_000B6760(unsigned int index);
};

// The handler of kind-0 entries (entry 0 of data_00215D60). State 0 clears 0x138 and moves to state 3; with an effect
// kind (0xac) it asks object 0xe8 (func_000651E0) for two effects at the position (type 0xc1b) or one at the origin
// (0xe4) along the direction (0xd8, type 0x852, switched to 1 by func_00060930); with a sound (0x44) and once
// registered (0x238) it hands the model at 0x23c to data_0022FCE8 twice under the entry's matrix; then sets the
// time from 0xa4 and takes the cell and height of the position from data_0020C6C0. State 3 (and after state 0) looks
// the cell up again while it is -1, runs the motion (0x144) by its speed (0x14c), looping or, with flag bit 31,
// bouncing between its ends, draws the model a step ahead and hands the item at 0x240 to data_0022FCE8; with an effect
// kind it poses the object at 0xf0 and moves the two effects to (-3, -14, -/+7) under its first matrix (type 0xc1b), or
// switches the effect to 0 once between frames 2 and 25 and back to 1 outside them (type 0x852, 0x138 tracks it). With
// keys (0x140) they are drawn under the object's first (type 0xc43) or second (0xc44) matrix.
void Object_000B5CC0::func_000B6760(unsigned int index)
{
    switch (entries[index].state) {
    case 0:
        entries[index].shown = 0;
        entries[index].state = 3;
        if (entries[index].effect != -1) {
            Object_000607B0 *effects = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
            if (effects) {
                switch (entries[index].type) {
                case 0xc1b:
                    entries[index].effects[0] =
                        effects->func_000651E0(entries[index].effect, &entries[index].position, 0);
                    entries[index].effects[1] =
                        effects->func_000651E0(entries[index].effect, &entries[index].position, 0);
                    break;
                case 0x852:
                    entries[index].effects[0] = effects->func_000651E0(entries[index].effect, &entries[index].origin,
                                                                       &entries[index].direction);
                    effects->func_00060930(entries[index].effects[0], 1);
                    break;
                }
            }
        }
        if (entries[index].sound != -1 && entries[index].registered) {
            func_001BAA00();
            func_001BAAA0(&entries[index].position.x);
            func_001BAC50(entries[index].angles, 0);
            func_001BB270(entries[index].scale);
            data_0022FCE8.func_0001D940((void **)entries[index].model);
            data_0022FCE8.func_0001D940((void **)entries[index].model);
            func_001BAA50();
        }
        entries[index].time = entries[index].startTime;
        entries[index].cell = data_0020C6C0.func_0006AAA0(&entries[index].position, entries[index].cell);
        entries[index].height = data_0020C6C0.func_0006AC40(&entries[index].position, entries[index].cell);
    case 3: {
        if (entries[index].cell == -1) {
            entries[index].cell = data_0020C6C0.func_0006AAA0(&entries[index].position, -1);
            entries[index].height = data_0020C6C0.func_0006AC40(&entries[index].position, entries[index].cell);
        }
        if (entries[index].motion) {
            entries[index].time += entries[index].speed;
            if (!(entries[index].flags & 0x80000000)) {
                if (entries[index].time >= entries[index].motion->frames - 1.0f) {
                    entries[index].time = 0.0f;
                }
            } else if (entries[index].speed > 0.0f) {
                if (entries[index].time >= entries[index].motion->frames) {
                    entries[index].time = entries[index].motion->frames - 1.0f;
                    entries[index].speed *= -1.0f;
                }
            } else if (entries[index].time < 0.0f) {
                entries[index].time = 0.0f;
                entries[index].speed *= -1.0f;
            }
            if (entries[index].sound != -1 && entries[index].registered && !(entries[index].flags & 0x800000)) {
                float time = entries[index].time + entries[index].speed;
                if (!(entries[index].flags & 0x80000000)) {
                    if (time >= entries[index].motion->frames) {
                        time = 0.0f;
                    }
                } else if (entries[index].speed > 0.0f) {
                    if (time >= entries[index].motion->frames) {
                        time = entries[index].motion->frames - 1.0f;
                    }
                } else if (time <= 0.0f) {
                    time = 0.0f;
                }
                func_001BAA00();
                func_001BAAA0(&entries[index].position.x);
                func_001BAC50(entries[index].angles, 0);
                func_001BB270(entries[index].scale);
                data_0022FCE8.func_000178B0(entries[index].model, entries[index].motion, time);
                func_001BAA50();
            }
        }
        if (entries[index].sound != -1 && entries[index].registered) {
            data_0022FCE8.func_00016240(&entries[index].item);
        }
        if (entries[index].effect != -1) {
            Object_000607B0 *effects = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
            if (entries[index].motion && effects) {
                Vector3 offset;
                offset.x = 0.0f;
                offset.y = 0.0f;
                offset.z = 0.0f;
                entries[index].object->func_00047970(entries[index].motion, *(int *)&entries[index].time);
                func_001BA9C0();
                func_001BAAA0(&entries[index].position.x);
                func_001BAC50(entries[index].angles, 0);
                func_001BB270(entries[index].scale);
                func_001BADB0((Vector3 *)entries[index].object->matrices);
                switch (entries[index].type) {
                case 0xc1b:
                    func_001BA9C0();
                    offset.x = -3.0f;
                    offset.y = -14.0f;
                    offset.z = -7.0f;
                    func_001BAAA0(&offset.x);
                    offset.x = 0.0f;
                    offset.y = 0.0f;
                    offset.z = 0.0f;
                    func_001BAB20(&offset, &offset);
                    if (entries[index].effects[0] != -1) {
                        effects->func_000606C0(entries[index].effects[0], &offset);
                    }
                    func_001BAA50();
                    func_001BA9C0();
                    offset.x = -3.0f;
                    offset.y = -14.0f;
                    offset.z = 7.0f;
                    func_001BAAA0(&offset.x);
                    offset.x = 0.0f;
                    offset.y = 0.0f;
                    offset.z = 0.0f;
                    func_001BAB20(&offset, &offset);
                    if (entries[index].effects[1] != -1) {
                        effects->func_000606C0(entries[index].effects[1], &offset);
                    }
                    func_001BAA50();
                    break;
                case 0x852:
                    if (2.0f <= entries[index].time && entries[index].time < 25.0f) {
                        if (!entries[index].shown) {
                            effects->func_00060930(entries[index].effects[0], 0);
                            entries[index].shown = 1;
                        }
                    } else if (entries[index].shown) {
                        effects->func_00060930(entries[index].effects[0], 1);
                        entries[index].shown = 0;
                    }
                    break;
                }
                func_001BAA50();
            }
        }
        break;
    }
    }
    if (entries[index].keys) {
        if (entries[index].motion) {
            entries[index].object->func_00047970(entries[index].motion, *(int *)&entries[index].time);
        }
        func_001BA9C0();
        func_001BAAA0(&entries[index].position.x);
        func_001BAC50(entries[index].angles, 0);
        func_001BB270(entries[index].scale);
        if (entries[index].motion) {
            switch (entries[index].type) {
            case 0xc44:
                func_001BADB0((Vector3 *)&entries[index].object->matrices[1]);
                break;
            case 0xc43:
                func_001BADB0((Vector3 *)&entries[index].object->matrices[0]);
                break;
            }
        }
        for (unsigned int i = 0; i < entries[index].keyCount; i++) {
            data_0022FCE8.func_0001B500(entries[index].keys[i]);
        }
        func_001BAA50();
    }
}
