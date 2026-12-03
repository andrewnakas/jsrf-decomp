/* sym: ?func_00011C80_4@Object_00079B50@@UAEXH@Z = 0x00079BE0 */

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Viewport_00079BE0 {
    int x;
    int y;
    int width;
    int height;
};

struct Device_00251D6C {
    virtual void __stdcall slot00();
    virtual void __stdcall slot01();
    virtual void __stdcall slot02();
    virtual void __stdcall slot03();
    virtual void __stdcall slot04();
    virtual void __stdcall slot05();
    virtual void __stdcall slot06();
    virtual void __stdcall slot07();
    virtual void __stdcall slot08();
    virtual void __stdcall slot09();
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
    virtual void __stdcall slot30(Viewport_00079BE0 *viewport);
    virtual void __stdcall slot31(int fov, float nearPlane, float farPlane);
    virtual void __stdcall slot32();
    virtual void __stdcall slot33(float bias);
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

struct Game {
    void func_00012750();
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

struct Object_00043700 {
    int func_00043700();
};

struct Model_00133370 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void *motion, float time);

    void func_00047F40(int value);
};

extern Device_00251D6C *data_00251D6C;
extern Game *data_0022FCE0;
extern int data_001FA1D0;
extern Light_00046920 *data_001F963C;
extern Object_00046670 data_001F93C8;
extern Object_00043700 data_001FC724;
extern int *data_0020D2A4[];

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
float func_0003D750(float scale, int text);
void func_0003D610(float x, float y, float scale, unsigned int color, float width, float height, int text);

static __forceinline void SetRenderState73(int value)
{
    if (data_001FA1D0 != value) {
        data_001FA1D0 = value;
        data_00251D6C->slot73(value);
    }
}

struct Object_00079B50 {
    virtual ~Object_00079B50();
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

    char unknown_04[0x94];
    int value;
    Model_00133370 *models[4];
    void *motions[4];
    int alpha_bc;
    int alpha_c0;
    float time_c4;
    Vector3 position;
    int textIndex_d4;
    int textIndex_d8;
    int unknown_dc;
    int color[3];
};

// Draws the prompt dialog's 3D models under a 640x480 viewport and custom light, then renders the two prompt text
// labels (from data_0020D2A4 by language) with animated alpha.
void Object_00079B50::func_00011C80_4(int argument)
{
    Viewport_00079BE0 viewport;
    viewport.x = 0;
    viewport.y = 0;
    viewport.width = 640;
    viewport.height = 480;
    data_00251D6C->slot33(0.0f);
    data_00251D6C->slot30(&viewport);
    data_00251D6C->slot31(0x222, 1.0f, 4000.0f);
    data_0022FCE0->func_00012750();
    int saved = data_001FA1D0;
    SetRenderState73(1);
    data_00251D6C->slot33(-24.9f);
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

    if (models[0]) {
        models[0]->slot5(motions[0], time_c4);
    }
    if (models[1]) {
        models[1]->func_00047F40(color[0] | 0xffffff00);
        models[1]->slot5(motions[1], time_c4);
    }
    if (models[2]) {
        models[2]->func_00047F40(color[2] | 0xffffff00);
        models[2]->slot5(motions[2], time_c4);
    }
    if (models[3]) {
        models[3]->func_00047F40(color[1] | 0xffffff00);
        models[3]->slot5(motions[3], time_c4);
    }

    if (alpha_c0 != 0) {
        Vector3 pos;
        pos.y = 274.0f;
        if (textIndex_d8 == 1 && value == 1) {
            pos.x = 345.0f - func_0003D750(0.8f, data_0020D2A4[data_001FC724.func_00043700()][3]);
            func_0003D610(pos.x, pos.y, 1.1f, (alpha_c0 << 24) | 0xffffff, 0.8f, 0.8f,
                data_0020D2A4[data_001FC724.func_00043700()][3]);
        } else {
            pos.x = 345.0f - func_0003D750(0.8f, data_0020D2A4[data_001FC724.func_00043700()][textIndex_d8]);
            func_0003D610(pos.x, pos.y, 1.1f, (alpha_c0 << 24) | 0xffffff, 0.8f, 0.8f,
                data_0020D2A4[data_001FC724.func_00043700()][textIndex_d8]);
        }
    }

    Vector3 pos;
    pos.y = 274.0f;
    if (textIndex_d4 == 1 && value == 1) {
        pos.x = 345.0f - func_0003D750(0.8f, data_0020D2A4[data_001FC724.func_00043700()][3]);
        func_0003D610(pos.x, pos.y, 1.1f, (alpha_bc << 24) | 0xffffff, 0.8f, 0.8f,
            data_0020D2A4[data_001FC724.func_00043700()][3]);
    } else {
        pos.x = 345.0f - func_0003D750(0.8f, data_0020D2A4[data_001FC724.func_00043700()][textIndex_d4]);
        func_0003D610(pos.x, pos.y, 1.1f, (alpha_bc << 24) | 0xffffff, 0.8f, 0.8f,
            data_0020D2A4[data_001FC724.func_00043700()][textIndex_d4]);
    }

    data_001F93C8.func_00046A30();
    func_001BAA50();
    data_00251D6C->slot33(0.0f);
    SetRenderState73(saved);
}
