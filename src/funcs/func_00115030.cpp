/* sym: ?func_00011C80_2@Object_00114FD0@@UAEXH@Z = 0x00115030 */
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

// A model with a colour (func_00047F40); slot 5 draws it.
struct Model_00133370 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);

    void func_00047F40(int value);
};

struct Animated_00115030 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void *motion, float time);
};

// A text record of the language's table data_0022220C (0x18 bytes): the title and five item texts.
struct Texts_00115030 {
    const char *title;
    const char *items[5];
};

// The class whose table holds slot 9 at 0x115030.
struct Object_00114FD0 : Node {
    virtual void func_00011C80_2(int argument);

    char unknown_44[0x54];
    Model_00133370 *model_98;
    Model_00133370 *model_9c;
    Model_00133370 *model_a0;
    Model_00133370 *model_a4;
    Model_00133370 *items[5];
    Model_00133370 *model_bc;
    Model_00133370 *model_c0;
    Animated_00115030 *model_c4;
    void *motion;
    float time;
    Model_00133370 *model_d0;
    char unknown_d4[0x10];
    int text;
    unsigned int flags;
    Vector3 position;
};

extern "C" unsigned int strlen(const char *string);

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
float func_0003D750(float scale, int text);
void func_0003D5D0(float x, float y, float scale, unsigned int color, float first, float second, int text);

extern Game *data_0022FCE0;
extern Device_00251D6C *data_00251D6C;
extern Object_00046670 data_001F93C8;
extern Light_00046920 *data_001F963C;
extern Object_00043700 data_001FC724;
extern Texts_00115030 *data_0022220C[];
extern Vector3 *data_00222688[];
extern int data_002221F8[];

// Slot 9: on passes 0 and 8 draws, under a light from +z at +0xec, the models at +0xd0, +0xc4 (animated), +0x98,
// +0x9c and +0xbc, the title model +0xa4 (lit with the marker +0xc0 at spot 5 while flag 0x2000000 of +0xe8 is set)
// with text +0xe4's title, and while +0xe8 is negative the model at +0xa0 and the five item models (lit by flags
// 0x40000000 >> i) with their texts 29 apart; greyed when the text is empty; then the caption right-aligned at 576.
// Pass 7 sets the depth to 1.
void Object_00114FD0::func_00011C80_2(int pass)
{
    data_0022FCE0->func_000128C0(0x1167);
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
        if (model_d0) {
            model_d0->slot5(0, 0);
        }
        data_00251D6C->slot33(-25.0f);
        if (model_c4) {
            model_c4->slot5(motion, time);
        }
        if (model_98) {
            model_98->slot5(0, 0);
        }
        if (model_9c) {
            model_9c->slot5(0, 0);
        }
        if (model_bc) {
            model_bc->slot5(0, 0);
        }
        if (model_a4) {
            if (strlen(data_0022220C[data_001FC724.func_00043700()][text].title) != 0) {
                if (flags & 0x2000000) {
                    model_a4->func_00047F40(0xff646464);
                    model_a4->slot5(0, 0);
                    model_a4->func_00047F40(-1);
                    if (model_c0) {
                        func_001BA9C0();
                        func_001BAAA0(&data_00222688[data_001FC724.func_00043700()][5].x);
                        model_c0->slot5(0, 0);
                        func_001BAA50();
                    }
                } else {
                    model_a4->slot5(0, 0);
                }
                func_0003D5D0(90.0f, 170.0f, 1.265f, 0xff005064, 0.8f, 0.8f,
                              (int)data_0022220C[data_001FC724.func_00043700()][text].title);
            } else {
                model_a4->func_00047F40(0xff646464);
                model_a4->slot5(0, 0);
                model_a4->func_00047F40(-1);
            }
        }
        if (flags & 0x80000000) {
            if (model_a0) {
                model_a0->slot5(0, 0);
            }
            for (int i = 0; i < 5; i++) {
                if (items[i]) {
                    if (strlen(data_0022220C[data_001FC724.func_00043700()][text].items[i]) != 0) {
                        switch (i) {
                        case 0:
                            if (!(flags & 0x40000000)) {
                                goto plain;
                            }
                            break;
                        case 1:
                            if (!(flags & 0x20000000)) {
                                goto plain;
                            }
                            break;
                        case 2:
                            if (!(flags & 0x10000000)) {
                                goto plain;
                            }
                            break;
                        case 3:
                            if (!(flags & 0x8000000)) {
                                goto plain;
                            }
                            break;
                        case 4:
                            if (!(flags & 0x4000000)) {
                                goto plain;
                            }
                            break;
                        default:
                            goto plain;
                        }
                        items[i]->func_00047F40(0xff646464);
                        items[i]->slot5(0, 0);
                        items[i]->func_00047F40(-1);
                        if (model_c0) {
                            func_001BA9C0();
                            func_001BAAA0(&data_00222688[data_001FC724.func_00043700()][i].x);
                            model_c0->slot5(0, 0);
                            func_001BAA50();
                        }
                        goto text;
                    plain:
                        items[i]->slot5(0, 0);
                    text:
                        func_0003D5D0(90.0f, (i * 29.0f) + 260.0f, 1.265f, 0xff005064, 0.8f, 0.8f,
                                      (int)data_0022220C[data_001FC724.func_00043700()][text].items[i]);
                    } else {
                        items[i]->func_00047F40(0xff646464);
                        items[i]->slot5(0, 0);
                        items[i]->func_00047F40(-1);
                    }
                }
            }
        }
        data_001F93C8.func_00046A30();
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        float width = func_0003D750(0.7f, data_002221F8[data_001FC724.func_00043700()]);
        func_0003D5D0(576.0f - width, 410.0f, 1.1f, 0xffffffff, 0.7f, 0.7f, data_002221F8[data_001FC724.func_00043700()]);
        break;
    }
    case 7:
        depth = 1.0f;
        break;
    }
}
