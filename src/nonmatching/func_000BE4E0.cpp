/* fuzzy: 97.2 */
/* sym: ?func_00011C80@Object_000BE1B0@@UAEXH@Z = 0x000BE4E0 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Matrix_001BA950 {
    float values[16];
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
    virtual void __stdcall slot28(int stage, int value);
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
    virtual void __stdcall slot71(int value);
    virtual void __stdcall slot72();
    virtual void __stdcall slot73(int value);
    virtual void __stdcall slot74(int source, int destination);
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78();
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual void __stdcall slot81(int stage, int texture);
    virtual void __stdcall slot82();
    virtual void __stdcall slot83(int first, int second);
    virtual void __stdcall slot84();
    virtual void __stdcall slot85(int stage, int mode);
    virtual void __stdcall slot86();
    virtual void __stdcall slot87();
    virtual void __stdcall slot88();
    virtual void __stdcall slot89();
    virtual void __stdcall slot90();
    virtual void __stdcall slot91();
    virtual void __stdcall slot92();
    virtual void __stdcall slot93(int count, float *values);
};

extern Device_00251D6C *data_00251D6C;

struct Object_0006E130 {
    int func_0006E130(int id);
};

extern Object_0006E130 data_00252790;

struct Effect_00047B10 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
};

struct Object_000BE4E0_598 {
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
};

struct Context_00251D7C {
    char unknown_000[0x574];
    Effect_00047B10 *effect_574;
    char unknown_578[0x20];
    Object_000BE4E0_598 *object_598;
};

extern Context_00251D7C *data_00251D7C;

extern int data_001FA1CC;
extern int data_001FA1D0;
extern int data_00251D54;
extern int data_00251D58;
struct Guard_00257C9C {
    unsigned int initialized : 1;
};

extern float data_00257C8C[4];
extern Guard_00257C9C data_00257C9C;

void __fastcall func_001BA9C0();
void __fastcall func_001BA8F0(Matrix_001BA950 *matrix);
void __fastcall func_001BA950(Matrix_001BA950 *matrix);
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *position);
void __fastcall func_001BAC50(int *angles, int order);
void __fastcall func_001BB270(float *scale);

#define SET_STATE(cache, slot, value) \
    if ((cache) != (value)) { \
        (cache) = (value); \
        data_00251D6C->slot(value); \
    }

#define SET_STAGE(cache, stage, value) \
    if ((cache) != (value)) { \
        (cache) = (value); \
        data_00251D6C->slot81(stage, (value)); \
    }

struct Interface_000BE1B0 {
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
    virtual long __stdcall slot12(int first, int second);
    virtual void __stdcall slot13(int first);
    virtual void __stdcall slot14(int first, void *data);
    virtual void __stdcall slot15();
    virtual void __stdcall slot16(int value);
};

struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C90_5();
    virtual void func_00011C80_2(int argument);
    virtual void func_00011C90_6();
    virtual void func_00011C90_7();
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C90_9();
    virtual void func_00011C80_4(int argument);

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    int sortKey;
    char unknown_18[0xc];
    Node *parent;
    Node *child;
    Node *previous;
    Node *next;
    Node *drawNext;
    Node **drawLink;
    Node ***drawTail;
};

struct Object_000BE1B0 : Node {
    virtual ~Object_000BE1B0();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C80_3(int argument);

    char unknown_040[0x2c];
    int flag_6c;
    char unknown_070[4];
    int texture_74;
    int texture_78;
    char data_7c[0x18];
    Interface_000BE1B0 *mesh_94;
    int *ptr_98;
    char unknown_09c[0xc];
    Vector3 position_a8;
    int rotation_b4[3];
    Vector3 scale_c0;
    float value_cc;
    float value_d0;
    char unknown_0d4[0x5c];
    Matrix_001BA950 matrix_130;
    Interface_000BE1B0 *player;
    int value_174;
    char unknown_178[0x180];
    int busy;
    unsigned int mode;
    Vector3 position_300;
    int texture;
    int active;
};

void Object_000BE1B0::func_00011C80(int argument)
{
    switch (argument) {
    case 7:
        func_001BA9C0();
        func_001BAAA0(&position_a8.x);
        func_001BAC50(rotation_b4, 0);
        func_001BB270(&scale_c0.x);
        func_001BA950(&matrix_130);
        func_001BAA50();
        depth = 10.0f;
        break;
    case 8:
        if (flag_6c) {
            int savedD0 = data_001FA1D0;
            int savedCC = data_001FA1CC;
            SET_STATE(data_001FA1D0, slot73, 1);
            SET_STATE(data_001FA1CC, slot71, 0);
            SET_STAGE(data_00251D54, 0, data_00252790.func_0006E130(texture_78));
            SET_STAGE(data_00251D58, 1, data_00252790.func_0006E130(texture_74));
            func_001BA9C0();
            func_001BA8F0(&matrix_130);
            if (data_00251D7C->effect_574->slot3() >= 0) {
                if (mesh_94->slot12(0, 7) >= 0) {
                    mesh_94->slot14(0, data_7c);
                    // A function-local `static float values[4] = { value_cc, 0, 0, value_d0 }` in retail (guard bit
                    // data_00257C9C, array data_00257C8C); units define no data, so the guard is written out.
                    if (!data_00257C9C.initialized) {
                        data_00257C9C.initialized = 1;
                        data_00257C8C[0] = value_cc;
                        data_00257C8C[1] = 0.0f;
                        data_00257C8C[2] = 0.0f;
                        data_00257C8C[3] = value_d0;
                    }
                    data_00251D6C->slot93(1, data_00257C8C);
                    mesh_94->slot16(*ptr_98);
                    mesh_94->slot13(0);
                    data_00251D6C->slot83(0, 0);
                    data_00251D7C->object_598->slot18();
                }
            }
            data_00251D7C->effect_574->slot4();
            func_001BAA50();
            SET_STATE(data_001FA1D0, slot73, savedD0);
            SET_STATE(data_001FA1CC, slot71, savedCC);
        }
        if (active && busy == 1) {
            data_00251D6C->slot85(0, 0);
            SET_STAGE(data_00251D54, 0, data_00252790.func_0006E130(texture));
            SET_STAGE(data_00251D58, 1, -1);
            SET_STATE(data_001FA1CC, slot71, 0);
            data_00251D6C->slot28(0, -1);
            data_00251D6C->slot74(0x302, 1);
            func_001BA9C0();
            func_001BAAA0(&position_300.x);
            player->slot16(value_174);
            func_001BAA50();
            SET_STAGE(data_00251D54, 0, -1);
            data_00251D6C->slot74(0x302, 0x303);
            data_00251D6C->slot85(0, 1);
        }
        break;
    }
}
