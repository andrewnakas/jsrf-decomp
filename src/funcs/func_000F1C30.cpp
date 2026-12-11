/* sym: ?func_000CD1E0@Object_000F1820@@UAEXXZ = 0x000F1C30 */
struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C8B0(Vector3 *out, const Vector3 *first, const Vector3 *second, float factor);

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_00047470 {
    void func_00047970(void *data, int argument);
    void func_000480C0(unsigned int index);
};

struct Object_000607B0 {
    void func_000606C0(int handle, Vector3 *position);
    void func_00060930(int handle, int flag);
    int func_000609A0(int handle);
    int func_000651E0(int kind, void *position, Vector3 *extra);
};

struct Object_00066980 {
    float func_00066950();
};

struct Object_000C1270 {
    char unknown_00[0x78];
    Object_00066980 *random;
};

extern Object_000C1270 *data_00257CE4;

struct Object_00157F10 {
    void func_000C1EA0(int handle);
};

extern Object_00157F10 *data_00257CE8;

struct Object_0006DB80 {
    void func_0006DFC0(int key, const Vector3 *position);
};

extern Object_0006DB80 data_00251F78;

extern unsigned int data_0021AFC0[];
extern unsigned int data_0021AFD0[];
extern Vector3 data_0021B050[];
extern unsigned int data_0021B080[];
extern Vector3 data_0021B090[];
extern Vector3 data_0021B0C0[];
extern Vector3 data_0021B0E4;

struct Object_000C5B50 {
    char unknown_00[0x44];
    Vector3 position;
    char unknown_50[0xc];
    float value_5c;
    char unknown_60[0x44];
    unsigned int flags_a4;
};

struct Object_000CC600 {
    virtual void func_000CD1E0() = 0;
};

// The class whose table is at 0x1CF02C (constructor func_000F1820).
struct Object_000F1820 : Object_000CC600 {
    virtual void func_000CD1E0();

    Object_000C5B50 *owner;
    char unknown_008[0x3c];
    int effectA[3];
    int effectB;
    int effectC[4];
    int effectD[4];
    int flag_74;
    Object_00047470 *pose0;
    Object_00047470 *pose1;
    char unknown_080[0x28];
    void *motion0;
    void *motion1;
    char unknown_0b0[0xbc];
    int partHandle[4];
    char unknown_17c[0x20];
    int soundKey;

    void func_000F12E0();
    void func_000F13D0();
    void func_000F1480();
    void func_000F16C0();
};

// Updates Object_000F1820 each tick: delegates to func_000F16C0 when owner flag 0x2000 is set; otherwise steps
// both skeletal poses, interpolates owner position between nodes 8 and 21, spawns/updates effects via object 0xe8,
// syncs active part handles on data_00257CE8, updates sound position at y+20, and calls func_000F13D0/func_000F1480.
void Object_000F1820::func_000CD1E0()
{
    if (owner->flags_a4 & 0x2000) {
        func_000F16C0();
        return;
    }

    func_000F12E0();

    Vector3 pos;
    Vector3 points[2];
    points[0].x = 0.0f;
    points[0].y = 0.0f;
    points[0].z = -50.0f;
    points[1].x = 0.0f;
    points[1].y = 0.0f;
    points[1].z = -50.0f;

    func_001BA9C0();
    pose0->func_00047970(motion0, 0);
    pose1->func_00047970(motion1, 0);
    pose0->func_000480C0(8);
    func_001BAB20(&points[0], &points[0]);
    pose0->func_000480C0(0x15);
    func_001BAB20(&points[1], &points[1]);
    func_0014C8B0(&owner->position, &points[0], &points[1], 0.5f);

    Object_000607B0 *effects = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
    if (effects) {
        pose0->func_000480C0(0);
        for (unsigned int i = 0; i < 3; i++) {
            func_001BAB20(&pos, &data_0021B0C0[i]);
            if (effectA[i]) {
                effects->func_000606C0(effectA[i], &pos);
            } else {
                effectA[i] = effects->func_000651E0(0x4c, &pos, 0);
            }
        }
        if (effects->func_000609A0(effectB)) {
            if (data_00257CE4->random->func_00066950() < 0.01f) {
                func_001BAB20(&pos, &data_0021B0E4);
                effectB = effects->func_000651E0(0x4d, &pos, 0);
            }
        } else {
            func_001BAB20(&pos, &data_0021B0E4);
            effects->func_000606C0(effectB, &pos);
        }
        if (owner->value_5c > 0.0f) {
            for (unsigned int i = 0; i < 4; i++) {
                pose0->func_000480C0(data_0021B080[i]);
                func_001BAB20(&pos, &data_0021B090[i]);
                if (flag_74) {
                    effects->func_00060930(effectC[i], 0);
                }
                if (effectC[i]) {
                    effects->func_000606C0(effectC[i], &pos);
                } else {
                    effectC[i] = effects->func_000651E0(0x4e, &pos, 0);
                }
            }
            flag_74 = 0;
        } else if (!flag_74) {
            effects->func_00060930(effectC[0], 1);
            effects->func_00060930(effectC[1], 1);
            effects->func_00060930(effectC[2], 1);
            effects->func_00060930(effectC[3], 1);
            flag_74 = 1;
        }
        for (unsigned int i = 0; i < 4; i++) {
            if (partHandle[i] == -1) {
                pose0->func_000480C0(data_0021AFD0[i]);
                func_001BAB20(&pos, &data_0021B050[i]);
                if (effectD[i]) {
                    effects->func_000606C0(effectD[i], &pos);
                } else {
                    effectD[i] = effects->func_000651E0(0x34, &pos, 0);
                }
            }
        }
    }

    for (unsigned int i = 0; i < 4; i++) {
        if (partHandle[i] != -1) {
            pose1->func_000480C0(data_0021AFC0[i]);
            data_00257CE8->func_000C1EA0(partHandle[i]);
        }
    }

    func_001BAA50();
    func_000F13D0();
    if (soundKey != -1) {
        pos = owner->position;
        pos.y += 20.0f;
        data_00251F78.func_0006DFC0(soundKey, &pos);
    }
    func_000F1480();
}
