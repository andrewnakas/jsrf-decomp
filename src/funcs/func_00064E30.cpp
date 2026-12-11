/* sym: ?func_00011C80@Object_00062390@@UAEXH@Z = 0x00064E30 */
struct Vector3 {
    float x;
    float y;
    float z;
};

// A bounding sphere for the device's visibility test (slot 39).
struct Sphere_00064E30 {
    Vector3 center;
    float radius;
};

// A rotation as a quaternion: w first.
struct Quaternion_00060220 {
    float w;
    float x;
    float y;
    float z;
};

struct Matrix_001BA950 {
    float m[4][4];
};

struct Device_00251D6C {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8();
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14();
    virtual void __stdcall slot15();
    virtual void __stdcall slot16();
    virtual void __stdcall slot17();
    virtual void __stdcall slot18();
    virtual void __stdcall slot19();
    virtual void __stdcall slot20();
    virtual void __stdcall slot21();
    virtual void __stdcall slot22();
    virtual void __stdcall slot23();
    virtual void __stdcall slot24();
    virtual void __stdcall slot25();
    virtual void __stdcall slot26();
    virtual void __stdcall slot27();
    virtual void __stdcall slot28();
    virtual void __stdcall slot29();
    virtual void __stdcall slot30();
    virtual void __stdcall slot31();
    virtual void __stdcall slot32();
    virtual void __stdcall slot33();
    virtual void __stdcall slot34();
    virtual void __stdcall slot35();
    virtual void __stdcall slot36();
    virtual void __stdcall slot37();
    virtual void __stdcall slot38();
    virtual int __stdcall slot39(const Sphere_00064E30 *sphere);
    virtual void __stdcall slot40();
    virtual void __stdcall slot41();
    virtual void __stdcall slot42();
    virtual void __stdcall slot43();
    virtual void __stdcall slot44();
    virtual void __stdcall slot45();
    virtual void __stdcall slot46();
    virtual void __stdcall slot47();
    virtual void __stdcall slot48();
    virtual void __stdcall slot49();
    virtual void __stdcall slot50();
    virtual void __stdcall slot51();
    virtual void __stdcall slot52();
    virtual void __stdcall slot53();
    virtual void __stdcall slot54();
    virtual void __stdcall slot55();
    virtual void __stdcall slot56();
    virtual void __stdcall slot57();
    virtual void __stdcall slot58();
    virtual void __stdcall slot59();
    virtual void __stdcall slot60();
    virtual void __stdcall slot61();
    virtual void __stdcall slot62();
    virtual void __stdcall slot63();
    virtual void __stdcall slot64();
    virtual void __stdcall slot65();
    virtual void __stdcall slot66(int value);
    virtual void __stdcall slot67();
    virtual void __stdcall slot68();
    virtual void __stdcall slot69();
    virtual void __stdcall slot70();
    virtual void __stdcall slot71(int texture);
    virtual void __stdcall slot72();
    virtual void __stdcall slot73(int value);
    virtual void __stdcall slot74(int source, int destination);
    virtual void __stdcall slot75();
    virtual void __stdcall slot76(int value);
    virtual void __stdcall slot77();
    virtual void __stdcall slot78(int value);
};

extern Device_00251D6C *data_00251D6C;
extern int data_001FA1CC;
extern int data_001FA1D0;
extern int data_00251D84;

// The blend factor pairs, by mode.
struct Blend_00064E30 {
    int source;
    int destination;
};

extern const Blend_00064E30 data_001CAF90[];

void __fastcall func_001BA950(Matrix_001BA950 *matrix);
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC50(int *angles, int zero);
void func_001BB460();
void __fastcall func_001BB7C0(Quaternion_00060220 *rotation);

// Hands `value` to the device slot when the cached state differs.
#define SET_STATE(cache, slot, value) \
    if (cache != (value)) { \
        cache = (value); \
        data_00251D6C->slot(value); \
    }

struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

    unsigned int flags;
    int id;
    unsigned int mask;
    int value_10;
    char unknown_14[0x30];
};

// An entry (table 0x1CB040, constructor 0x60CB0, destructor 0x62390; 0x1558 bytes).
struct Object_00062390 : Node {
    virtual void func_00011C80(int argument);

    char unknown_044[8];
    int count;
    int delay;
    char unknown_054[0x40];
    Matrix_001BA950 world;
    Matrix_001BA950 local;
    char unknown_114[0x48];
    int drawn;
    char unknown_160[0xc];
    int savedState;
    char unknown_170[0x10c];
    Vector3 center;
    Vector3 axis;
    char unknown_294[0x13c];
    int blend;
    char unknown_3d4[0xc];
    int kind;
    char unknown_3e4[0x394];
    int transformed;
    char unknown_77c[4];
    unsigned char options;
    char unknown_781[0xd5f];
    float angles[4];
    char unknown_14f0[0x28];
    int value_1518;
    char unknown_151c[0xc];
    float radius;
    char unknown_152c[4];
    int culled;
    char unknown_1534[0x24];

    int func_0005FE80();
    void func_0005FF50();
    Quaternion_00060220 *func_00060220(Quaternion_00060220 *out, Vector3 axis, float degrees);
    void func_00063760();
    void func_00063BA0();
    void func_00064170();
    void func_000649D0();
};
// Slot 3: waits out the delay; for draw passes other than 2, 7 and 12 sets up the matrices, skips entries outside the
// view (when culled) or not ready, then draws by kind with z writes off, the mode's blend and the entry's rotation;
// those passes only clear 0x10 and finish (func_0005FF50).
void Object_00062390::func_00011C80(int argument)
{
    if (delay > 0) {
        delay--;
        return;
    }
    func_001BA950(&world);
    func_001BA9C0();
    func_001BB460();
    func_001BA950(&local);
    local.m[3][2] = 0.0f;
    local.m[3][1] = 0.0f;
    local.m[3][0] = 0.0f;
    func_001BAA50();
    if (argument == 2 || argument == 7 || argument == 0xc) {
        value_10 = 0;
        func_0005FF50();
        return;
    }
    if (culled) {
        Sphere_00064E30 sphere;
        func_001BAB20(&sphere.center, &center);
        sphere.radius = radius;
        if (!data_00251D6C->slot39(&sphere)) {
            return;
        }
    }
    drawn++;
    if (!func_0005FE80() || count <= 0 || !value_1518) {
        return;
    }
    SET_STATE(data_001FA1D0, slot73, 1);
    savedState = data_00251D84;
    SET_STATE(data_00251D84, slot78, 0);
    data_00251D6C->slot74(data_001CAF90[blend].source, data_001CAF90[blend].destination);
    data_00251D6C->slot76(0);
    func_001BA9C0();
    if (transformed == 1) {
        func_001BAAA0(&center.x);
    }
    int turn[4];
    turn[0] = (int)(angles[0] * 182.04445f);
    turn[1] = (int)(angles[1] * 182.04445f);
    turn[2] = (int)(angles[2] * 182.04445f);
    turn[3] = (int)(angles[3] * 182.04445f);
    func_001BAC50(turn, 0);
    Quaternion_00060220 rotation;
    Quaternion_00060220 made;
    rotation = *func_00060220(&made, axis, angles[3]);
    func_001BB7C0(&rotation);
    switch (kind) {
    case 0:
        data_00251D6C->slot66(0);
        SET_STATE(data_001FA1CC, slot71, 0);
        func_00063760();
        data_00251D6C->slot66(1);
        break;
    case 1:
        SET_STATE(data_001FA1CC, slot71, 0);
        func_00064170();
        break;
    case 3:
        if (options & 2) {
            data_00251D6C->slot66(0);
        } else {
            data_00251D6C->slot66(1);
        }
        func_000649D0();
        if (options & 2) {
            data_00251D6C->slot66(1);
        }
        break;
    case 2:
        data_00251D6C->slot66(0);
        SET_STATE(data_001FA1CC, slot71, 0);
        func_00063BA0();
        data_00251D6C->slot66(1);
        break;
    }
    func_001BAA50();
    data_00251D6C->slot76(1);
    data_00251D6C->slot74(0x302, 0x303);
    SET_STATE(data_00251D84, slot78, savedState);
}
