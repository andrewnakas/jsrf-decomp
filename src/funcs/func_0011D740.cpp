/* sym: ?func_00011C80@Object_0011D420@@UAEXH@Z = 0x0011D740 */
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

struct Object_00074E50 {
    int func_00074EA0(int list, int index);
};

// A frame of a model: its matrix at +0x14.
struct Frame_0011D740 {
    char unknown_00[0x14];
    float local[16];
};

// The six models at +0x50: slot 5 draws one; +0x58 is its alpha (-1 for none).
struct Model_0011D740 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);

    int unknown_04;
    Frame_0011D740 *frame;
    char unknown_0c[0x4c];
    float alpha;
};

struct Animated_0011D740 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void *motion, float time);
};

// The class whose table is at 0x1D8C90.
struct Object_0011D420 : Node {
    virtual void func_00011C80(int argument);

    int unknown_44;
    int current;
    int unknown_4c;
    Model_0011D740 *model_50;
    Model_0011D740 *models[2];
    char unknown_5c[0x24];
    Vector3 position;
    Animated_0011D740 *model_8c;
    void *motion;
    float time;
    Model_0011D740 *model_98;
    float amount;
    int unknown_a0;
    float fade;

    void func_0011D5A0(int index, float amount);
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAAE0(float *matrix);
void func_001BB230(float x, float y, float z);
void func_001BB670(float angle);
void func_0003D5D0(float x, float y, float scale, unsigned int color, float first, float second, int text);

extern Game *data_0022FCE0;
extern Device_00251D6C *data_00251D6C;
extern Object_00046670 data_001F93C8;
extern Light_00046920 *data_001F963C;
extern Object_00043700 data_001FC724;
extern Vector3 data_00225910[];
extern int *data_002257E4[];
extern int *data_002258FC[];

// Slot 3: on passes 0 and 8 draws, under a white light from +z at +0x80, the animated model at +0x8c, the models at
// +0x98 and +0x50, then for each of the 13 spots of data_00225910 but the current one the model (of the two at +0x54)
// that object 0x128a's list 3 gives it, scaled by 0.8; then the current spot's model, while fading in (+0xa4 not
// below 0) turned by 0.5 and scaled by (1.5 - fade) * 0.8 with its alpha set to the fade, and func_0011D5A0; then the
// language's captions of the current spot at (90, 88) and (290, 256, black); passes 0, 7 and 8 set the depth to 1.
void Object_0011D420::func_00011C80(int pass)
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
        if (model_8c) {
            model_8c->slot5(motion, time);
        }
        if (model_98) {
            model_98->slot5(0, 0);
        }
        if (model_50) {
            model_50->slot5(0, 0);
        }
        for (int i = 0; i < 13; i++) {
            if (i != current) {
                int index = settings->func_00074EA0(3, i);
                if (index >= 0 && index <= 1 && models[index]) {
                    func_001BA9C0();
                    func_001BAAA0(&data_00225910[i].x);
                    func_001BB230(0.8f, 0.8f, 0.8f);
                    models[index]->slot5(0, 0);
                    func_001BAA50();
                }
            }
        }
        int index = settings->func_00074EA0(3, current);
        if (index >= 0 && index <= 1) {
            func_001BA9C0();
            func_001BAAA0(&data_00225910[current].x);
            if (fade >= 0.0f && models[index]) {
                float scale = (0.5f - fade + 1.0f) * 0.8f;
                func_001BA9C0();
                func_001BB670(0.5f);
                if (scale >= 0.8f) {
                    func_001BB230(scale, scale, 0.0f);
                }
                if (fade < 1.0f) {
                    models[index]->alpha = fade;
                }
                models[index]->slot5(0, 0);
                if (fade < 1.0f) {
                    models[index]->alpha = -1.0f;
                }
                func_001BAA50();
            }
            func_0011D5A0(index, amount);
            func_001BAA50();
        }
        data_001F93C8.func_00046A30();
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        func_0003D5D0(90.0f, 88.0f, 1.1f, 0xffffffff, 0.8f, 0.8f,
                      data_002257E4[data_001FC724.func_00043700()][current]);
        func_0003D5D0(290.0f, 256.0f, 1.1f, 0xff000000, 0.8f, 0.8f,
                      data_002258FC[data_001FC724.func_00043700()][current]);
    }
    case 7:
        depth = 1.0f;
        break;
    }
}
