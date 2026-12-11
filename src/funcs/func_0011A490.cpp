/* sym: ?func_00011C80@Object_0011A210@@UAEXH@Z = 0x0011A490 */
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
};

struct Game {
    void *func_000128C0(int id);
};

struct Object_00043700 {
    int func_00043700();
};

struct Object_00074F00 {
    void func_00074F00(int value);
};

struct Object_00074E50 : Object_00074F00 {
    int func_00074E50(int index);
    int func_00074E70(int list, int index);
};

struct Motion_0005F060 {
    short unknown_00;
    short frames;
};

// A frame of a model: matrices at +0x14 and +0x54.
struct Frame_0011A490 {
    char unknown_00[0x14];
    float local[16];
    float world[16];
};

// The models at +0x54 to +0x60; slot 5 draws one (the one at +0x60 with the motion and its time).
struct Model_0011A490 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);

    int unknown_04;
    Frame_0011A490 *frame;
};

struct Animated_0011A490 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(Motion_0005F060 *motion, float time);
};

struct Object_0011A210 : Node {
    virtual void func_00011C80(int argument);

    int mode;
    int unknown_48;
    int value_4c;
    int value_50;
    Model_0011A490 *model_54;
    Model_0011A490 *model_58;
    Model_0011A490 *model_5c;
    Animated_0011A490 *model_60;
    Motion_0005F060 *motion;
    float time;
    Vector3 position;
    char unknown_78[0x8];
    int value_80;
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void func_001BAA60(float x, float y, float z);
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAAE0(float *matrix);
float func_0003D750(float scale, int text);
void func_0003D5D0(float x, float y, float scale, unsigned int color, float first, float second, int text);

extern Game *data_0022FCE0;
extern Device_00251D6C *data_00251D6C;
extern Object_00046670 data_001F93C8;
extern Light_00046920 *data_001F963C;
extern Object_00043700 data_001FC724;
extern Vector3 data_00225028[];
extern int *data_0021BA68[];
extern int *data_002250F8[];

// Slot 3: on passes 0 and 8 draws, under a white light from +z, the four models at +0x60 (animated), +0x58 (at the
// setting's spot from data_00225028), +0x5c (on its frame, moved by (8.66, -40.62, 2)) and +0x54 at the position
// +0x6c, then the name of the setting value +0x4c in list mode + 8 of object 0x128a right-aligned at 580 and the
// language's caption at (300, 404) with the alpha at +0x80; passes 0, 7 and 8 set the depth to 1.
void Object_0011A210::func_00011C80(int pass)
{
    Object_00074E50 *settings = (Object_00074E50 *)data_0022FCE0->func_000128C0(0x128a);
    switch (pass) {
    case 0:
    case 8: {
        data_00251D6C->slot33(-25.0f);
        func_001BAA00();
        func_001BAAA0(&position.x);
        Light_00046920 light = *data_001F963C;
        light.direction.x = 0.0f;
        light.direction.y = 0.0f;
        light.direction.z = 1.0f;
        light.value_50 = 0;
        light.color_04 = 0xffffff;
        light.color_08 = 0x644600;
        data_001F93C8.func_000466D0();
        data_001F93C8.func_00046740(&light);
        data_001F93C8.func_00046940(0);
        if (model_60) {
            model_60->slot5(motion, time);
        }
        func_001BA9C0();
        func_001BAAA0(&data_00225028[value_4c].x);
        if (model_58) {
            model_58->slot5(0, 0);
        }
        func_001BAA50();
        func_001BA9C0();
        if (model_5c) {
            func_001BAAE0(model_5c->frame->world);
            func_001BAAE0(model_5c->frame->local);
            func_001BAA60(8.655578f, -40.618755f, 2.0f);
            model_5c->slot5(0, 0);
        }
        func_001BAA50();
        if (model_54) {
            model_54->slot5(0, 0);
        }
        data_001F93C8.func_00046A30();
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        float width = func_0003D750(0.75f, data_0021BA68[data_001FC724.func_00043700()][settings->func_00074E70(mode + 8, value_4c)]);
        func_0003D5D0(580.0f - width, 56.0f, 1.0f, 0xffffffff, 0.75f, 0.75f,
                      data_0021BA68[data_001FC724.func_00043700()][settings->func_00074E70(mode + 8, value_4c)]);
        func_0003D5D0(300.0f, 404.0f, 1.0f, value_80 << 24 | 0xffffff, 0.75f, 0.75f,
                      *data_002250F8[data_001FC724.func_00043700()]);
    }
    case 7:
        depth = 1.0f;
        break;
    }
}
