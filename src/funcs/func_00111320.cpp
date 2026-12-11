/* sym: ?func_00011C80@Object_001112A0@@UAEXH@Z = 0x00111320 */
struct Node {
    Node(Node *owner, int id, unsigned int flags);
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
    char unknown_34[0x10];
};

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Light_00046920 {
    int unknown_00;
    unsigned int color_04;
    unsigned int color_08;
    int unknown_0c;
    Vector3 direction;
    char unknown_1c[0x24];
    unsigned int color_40;
    int unknown_44;
    unsigned int color_48;
    int unknown_4c;
    int value_50;
    char unknown_54[0x1c];
};

struct Object_00046670 {
    void func_000466D0();
    void func_00046740(Light_00046920 *light);
    void func_00046940(int enable);
    void func_00046A30();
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
    virtual void __stdcall slot33(float value);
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
    virtual void __stdcall slot73();
    virtual void __stdcall slot74();
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78();
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual void __stdcall slot81();
    virtual void __stdcall slot82();
    virtual void __stdcall slot83();
    virtual void __stdcall slot84();
    virtual void __stdcall slot85();
    virtual void __stdcall slot86();
    virtual void __stdcall slot87();
    virtual void __stdcall slot88();
    virtual void __stdcall slot89();
    virtual void __stdcall slot90();
    virtual void __stdcall slot91();
    virtual void __stdcall slot92();
    virtual void __stdcall slot93();
    virtual void __stdcall slot94();
    virtual void __stdcall slot95();
    virtual void __stdcall slot96();
    virtual void __stdcall slot97();
    virtual void __stdcall slot98();
    virtual void __stdcall slot99();
    virtual void __stdcall slot100();
    virtual void __stdcall slot101();
    virtual void __stdcall slot102();
    virtual void __stdcall slot103();
    virtual void __stdcall slot104();
    virtual void __stdcall slot105();
    virtual void __stdcall slot106();
    virtual void __stdcall slot107();
    virtual void __stdcall slot108();
    virtual void __stdcall slot109();
    virtual void __stdcall slot110();
    virtual void __stdcall slot111(unsigned int stage, int kind, unsigned int *value);
};

struct Object_00043700 {
    int func_00043700();
};

struct Material_00111320 {
    char unknown_00[0x10];
    unsigned int stage;
};

struct Mesh_00111320 {
    char unknown_00[0xc];
    Material_00111320 *material;
};

// The models of the badge; slot 5 draws one (some with a motion and its time).
struct Model_00111320 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);

    int unknown_04;
    Mesh_00111320 *mesh;
    char unknown_0c[0x4c];
    float value_58;
};

struct Motion_00111320;

struct Animated_00111320 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(Motion_00111320 *motion, float time);

    char unknown_04[0x54];
    float value_58;
};

// The class whose table is at 0x1D2788.
struct Object_001112A0 : Node {
    virtual void func_00011C80(int argument);

    int value_44;
    Model_00111320 *model_48;
    Model_00111320 *model_4c;
    Model_00111320 *model_50;
    Animated_00111320 *model_54;
    Motion_00111320 *motion_58;
    float time_5c;
    Model_00111320 *model_60;
    Animated_00111320 *model_64;
    Motion_00111320 *motion_68;
    float time_6c;
    Vector3 position;
    int value_7c;
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void func_001BAA60(float x, float y, float z);
void __fastcall func_001BAAA0(float *vector);
void func_001BB230(float x, float y, float z);
float func_0003D750(float scale, int text);
void func_0003D5D0(float x, float y, float scale, unsigned int color, float first, float second, int text);

extern Device_00251D6C *data_00251D6C;
extern Object_00046670 data_001F93C8;
extern Light_00046920 *data_001F963C;
extern Object_00043700 data_001FC724;
extern int data_00221940[];

// Slot 3: on passes 0 and 8 draws the models at the position +0x70 under a white light from +z (the one at +0x60
// after reading its stage's states 1 and 4, then +0x48 to +0x54 with device slot 33 at -25, and +0x64 at (9, -19, 0)
// half size with +0x58 at -1 for the draw), and with +0x7c at 1 the language's caption right-aligned at 580; pass 7
// sets the depth to 1.
void Object_001112A0::func_00011C80(int pass)
{
    switch (pass) {
    case 0:
    case 8: {
        func_001BAA00();
        func_001BAAA0(&position.x);
        Light_00046920 light = *data_001F963C;
        light.direction.x = 0.0f;
        light.direction.y = 0.0f;
        light.direction.z = 1.0f;
        light.value_50 = 0;
        light.color_04 = 0xffffff;
        light.color_08 = 0;
        data_001F93C8.func_000466D0();
        data_001F93C8.func_00046740(&light);
        data_001F93C8.func_00046940(0);
        if (model_60) {
            unsigned int first;
            unsigned int second;
            data_00251D6C->slot111(model_60->mesh->material->stage, 1, &first);
            data_00251D6C->slot111(model_60->mesh->material->stage, 4, &second);
            model_60->slot5(0, 0);
        }
        data_00251D6C->slot33(-25.0f);
        if (model_48) {
            model_48->slot5(0, 0);
        }
        if (model_4c) {
            model_4c->slot5(0, 0);
        }
        if (model_54) {
            model_54->slot5(motion_58, time_5c);
        }
        if (model_50) {
            model_50->slot5(0, 0);
        }
        if (model_64) {
            func_001BA9C0();
            func_001BAA60(9.0f, -19.0f, 0.0f);
            func_001BB230(0.5f, 0.5f, 1.0f);
            float saved = model_64->value_58;
            model_64->value_58 = -1.0f;
            model_64->slot5(motion_68, time_6c);
            model_64->value_58 = saved;
            func_001BAA50();
        }
        data_001F93C8.func_00046A30();
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        if (value_7c == 1) {
            if (data_001FC724.func_00043700() == 0) {
                float width = func_0003D750(0.7f, data_00221940[data_001FC724.func_00043700()]);
                func_0003D5D0(580.0f - width, 412.0f, 1.1f, 0xffffffff, 0.7f, 0.7f,
                              data_00221940[data_001FC724.func_00043700()]);
            } else {
                float width = func_0003D750(1.0f, data_00221940[data_001FC724.func_00043700()]);
                func_0003D5D0(580.0f - width, 410.0f, 1.1f, 0xffffffff, 1.0f, 1.0f,
                              data_00221940[data_001FC724.func_00043700()]);
            }
        }
        break;
    }
    case 7:
        depth = 1.0f;
        break;
    }
}
