/* sym: ?func_00011C80@Object_0011CC70@@UAEXH@Z = 0x0011CF10 */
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

struct Object_00043700 {
    int func_00043700();
};

// A frame of a model: matrices at +0x14 and +0x54.
struct Frame_0011CF10 {
    char unknown_00[0x14];
    float local[16];
    float world[16];
};

// The six models at +0x50: slot 5 draws one; +0x58 is its alpha (-1 for none).
struct Model_0011CF10 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);

    int unknown_04;
    Frame_0011CF10 *frame;
    char unknown_0c[0x4c];
    float alpha;
};

struct Animated_0011CF10 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void *motion, float time);
};

struct Sprite_0011CDE0 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);
};

// The class whose table is at 0x1D8898.
struct Object_0011CC70 : Node {
    virtual void func_00011C80(int argument);

    int unknown_44;
    int current;
    int unknown_4c;
    int chosen;
    float speed_54;
    float speed_58;
    char unknown_5c[0xc];
    Model_0011CF10 *model_68;
    Model_0011CF10 *models[3];
    char unknown_78[0xc];
    Vector3 position;
    Sprite_0011CDE0 *sprites[2];
    Animated_0011CF10 *model_98;
    Animated_0011CF10 *model_9c;
    void *motion_a0;
    char unknown_a4[0x8];
    Animated_0011CF10 *model_ac;
    void *motion;
    float time;
    char unknown_b8[0x8];
    float fade;

    void func_0011CDE0(Sprite_0011CDE0 *sprite, float amount);
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAAE0(float *matrix);
void func_001BB230(float x, float y, float z);
void func_001BB670(float angle);
void func_0003D5D0(float x, float y, float scale, unsigned int color, float first, float second, int text);

extern Device_00251D6C *data_00251D6C;
extern Object_00046670 data_001F93C8;
extern Light_00046920 *data_001F963C;
extern Object_00043700 data_001FC724;
extern int *data_002256CC[];

// Slot 3: on passes 0 and 8 draws, under a white light from +z at +0x84, the animated model at +0xac, the model at
// +0x68 and the three at +0x6c but the current one, then the current one turned by -1 (while fading in, +0xc0 above
// 0, once more turned by 0.5 and scaled by 1.5 - fade with its alpha set to the fade), the two sprites at +0x90
// (func_0011CDE0 for the one not chosen at +0x50), the animated models at +0x98 and +0x9c at twice the speeds at
// +0x54 / +0x58, and the language's caption of the current model at (90, 88); passes 0, 7 and 8 set the depth to 1.
void Object_0011CC70::func_00011C80(int pass)
{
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
        if (model_ac) {
            model_ac->slot5(motion, time);
        }
        if (model_68) {
            func_001BA9C0();
            model_68->slot5(0, 0);
            func_001BAA50();
        }
        for (int i = 0; i < 3; i++) {
            if (i != current && models[i]) {
                models[i]->slot5(0, 0);
            }
        }
        func_001BA9C0();
        func_001BB670(-1.0f);
        if (fade > 0.0f && models[current]) {
            float scale = 0.5f - fade + 1.0f;
            func_001BA9C0();
            func_001BB670(0.5f);
            if (scale > 1.0f) {
                func_001BAAA0(models[current]->frame->world);
                func_001BAAA0(models[current]->frame->local);
                func_001BB230(scale, scale, 0.0f);
                func_001BAAE0(models[current]->frame->local);
                func_001BAAE0(models[current]->frame->world);
            }
            if (fade < 1.0f) {
                models[current]->alpha = fade;
            }
            models[current]->slot5(0, 0);
            if (fade < 1.0f) {
                models[current]->alpha = -1.0f;
            }
            func_001BAA50();
        }
        models[current]->slot5(0, 0);
        for (int j = 0; j < 2; j++) {
            if (sprites[j]) {
                if (j != chosen) {
                    func_0011CDE0(sprites[j], 1.0f);
                } else {
                    sprites[j]->slot5(0, 0);
                }
            }
        }
        if (model_98) {
            model_98->slot5(motion_a0, speed_54 + speed_54);
        }
        if (model_9c) {
            model_9c->slot5(motion_a0, speed_58 + speed_58);
        }
        func_001BAA50();
        data_001F93C8.func_00046A30();
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        func_0003D5D0(90.0f, 88.0f, 1.1f, 0xffffffff, 0.8f, 0.8f,
                      data_002256CC[data_001FC724.func_00043700()][current]);
    }
    case 7:
        depth = 1.0f;
        break;
    }
}
