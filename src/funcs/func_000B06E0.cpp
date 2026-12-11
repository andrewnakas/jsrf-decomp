/* sym: ?func_00011C80@Object_000B0190@@UAEXH@Z = 0x000B06E0 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Matrix_001BA950 {
    float m[16];
};

struct Object_0006A960 {
    int func_0006AC10(int key);
};

extern Object_0006A960 data_0020C6C0;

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
    virtual void __stdcall slot39();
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
    virtual void __stdcall slot66();
    virtual void __stdcall slot67();
    virtual void __stdcall slot68();
    virtual void __stdcall slot69();
    virtual void __stdcall slot70();
    virtual void __stdcall slot71();
    virtual void __stdcall slot72();
    virtual void __stdcall slot73(int value);
};

extern Device_00251D6C *data_00251D6C;
extern int data_001FA1D0;

static __forceinline void setRenderState(int value)
{
    if (data_001FA1D0 != value) {
        data_001FA1D0 = value;
        data_00251D6C->slot73(value);
    }
}

struct Model_00101A70 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void *motion, int time);

    char unknown_04[0x54];
    float fade;
    int value_5c;
};

void __fastcall func_001BA8F0(Matrix_001BA950 *matrix);
void __fastcall func_001BA950(Matrix_001BA950 *matrix);
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAC50(int *angles, int order);
void __fastcall func_001BB270(float *scale);
unsigned int func_000B9B50(Model_00101A70 *model, float *time);
float func_000B9C70(float value);

struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    char unknown_14[0x2c];
};

// One of 17 direct children of Node (table 0x1CD7F8, destructor func_000B0190).
struct Object_000B0190 : Node {
    virtual ~Object_000B0190();
    virtual void func_00011C80(int argument);

    char unknown_040[0x30];
    unsigned int flags_70;
    char unknown_074[0xb4];
    int key;
    int value_12c;
    int drawn;
    int visible;
    Model_00101A70 *boundModel;
    Model_00101A70 *models[11];
    void *motions[10];
    int time;
    int current;
    char unknown_198[0xc];
    Vector3 position;
    int angles[3];
    Vector3 scale;
    char unknown_1c8[0x28];
    Matrix_001BA950 matrix;
    unsigned int state;
    float distance;
};

// Slot 3: when the key at 0x128 is active in data_0020C6C0, draws the active model at 0x13c[current] directly on
// passes 0/5, caches its transform and visibility state via func_000B9B50 on 2/7, and draws it with optional fade
// (func_000B9C70) and cached render state 1 on passes 3/8.
void Object_000B0190::func_00011C80(int argument)
{
    if (key == -1) {
        return;
    }
    if (!data_0020C6C0.func_0006AC10(key)) {
        return;
    }
    drawn = 1;
    int saved = data_001FA1D0;
    switch (argument) {
    case 0:
    case 5:
        if (models[current]) {
            models[current]->value_5c = value_12c;
            if (flags_70 & 0x80000000) {
                setRenderState(1);
            }
            func_001BA9C0();
            func_001BAAA0(&position.x);
            func_001BAC50(angles, 0);
            func_001BB270(&scale.x);
            models[current]->slot5(motions[current], time);
            func_001BAA50();
            if (flags_70 & 0x80000000) {
                setRenderState(saved);
            }
        }
        break;
    case 3:
    case 8:
        if (!(flags_70 & 0x40000000)) {
            if (state == 2 || state == 3) {
                break;
            }
            if (!models[current]) {
                break;
            }
            if (flags_70 & 0x80000000) {
                setRenderState(1);
            }
            if (state == 1) {
                setRenderState(1);
                if (!(flags_70 & 0x40000000)) {
                    models[current]->fade = func_000B9C70(distance);
                }
            }
            if (models[current]->fade != 0.0f) {
                func_001BA9C0();
                func_001BA8F0(&matrix);
                models[current]->slot5(motions[current], time);
                func_001BAA50();
            }
            if (state == 1) {
                models[current]->fade = -1.0f;
            }
            setRenderState(saved);
        } else {
            if (state == 3) {
                break;
            }
            if (!models[current]) {
                break;
            }
            if (flags_70 & 0x80000000) {
                setRenderState(1);
            }
            func_001BA9C0();
            func_001BA8F0(&matrix);
            models[current]->slot5(motions[current], time);
            func_001BAA50();
            if (flags_70 & 0x80000000) {
                setRenderState(saved);
            }
        }
        break;
    case 2:
    case 7:
        func_001BA9C0();
        func_001BAAA0(&position.x);
        func_001BAC50(angles, 0);
        func_001BB270(&scale.x);
        func_001BA950(&matrix);
        state = func_000B9B50(boundModel, &distance);
        if (state != 2 && state != 3) {
            visible = 1;
        }
        func_001BAA50();
        depth = distance;
        break;
    }
}
