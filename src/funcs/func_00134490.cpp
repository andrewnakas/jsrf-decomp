// The model at +0x2e5c.
struct Model_00133370 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);

    char unknown_04[0xc];
    int value_10;
    char unknown_14[0x10];
    unsigned int flags;
    char unknown_28[0x30];
    float scale;

    void func_00047F40(int value);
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

struct Object_00120420 {
    char unknown_0000[0x1c0];
    int step;
    char unknown_01c4[0x2c98];
    Model_00133370 *model;

    void func_00134490();
};

void func_001BAA00();
void __fastcall func_001BAA50();
void func_001BB670(float angle);
void func_0003D610(float x, float y, float scale, unsigned int color, float width, float height, int text);

extern Device_00251D6C *data_00251D6C;
extern Object_00043700 data_001FC724;
extern int data_00251F20;
extern int *data_0022C6CC[];
extern char data_001CC834[];

// Draws the model at +0x2e5c (white, scale 1, flag 1 of +0x24 cleared) with device slot 33 at -10 and a view angle of
// 949 at steps 4 and 8 (100 otherwise), then the language's text for player data_00251F20 from data_0022C6CC at
// (65, 140) or, for languages 1 and 3 to 5, under "Please reconnect the controller".
void Object_00120420::func_00134490()
{
    func_001BAA00();
    data_00251D6C->slot33(-10.0f);
    if (step == 4 || step == 8) {
        func_001BB670(949.0f);
    } else {
        func_001BB670(100.0f);
    }
    model->func_00047F40(-1);
    model->scale = 1.0f;
    model->value_10 = 0;
    model->flags &= ~1;
    model->slot5(0, 0);
    data_00251D6C->slot33(0.0f);
    func_001BAA50();
    int player = data_00251F20;
    switch (data_001FC724.func_00043700()) {
    case 0:
        func_0003D610(65.0f, 140.0f, 1.0f, 0xff000000, 0.8f, 0.8f, data_0022C6CC[data_001FC724.func_00043700()][player]);
        break;
    case 1:
        func_0003D610(65.0f, 140.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001CC834);
        func_0003D610(65.0f, 162.0f, 1.0f, 0xff000000, 0.8f, 0.8f, data_0022C6CC[data_001FC724.func_00043700()][player]);
        break;
    case 2:
        func_0003D610(65.0f, 140.0f, 1.0f, 0xff000000, 0.8f, 0.8f, data_0022C6CC[data_001FC724.func_00043700()][player]);
        break;
    case 3:
        func_0003D610(65.0f, 162.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001CC834);
        func_0003D610(65.0f, 162.0f, 1.0f, 0xff000000, 0.8f, 0.8f, data_0022C6CC[data_001FC724.func_00043700()][player]);
        break;
    case 4:
        func_0003D610(65.0f, 162.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001CC834);
        func_0003D610(65.0f, 162.0f, 1.0f, 0xff000000, 0.8f, 0.8f, data_0022C6CC[data_001FC724.func_00043700()][player]);
        break;
    case 5:
        func_0003D610(65.0f, 162.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001CC834);
        func_0003D610(65.0f, 162.0f, 1.0f, 0xff000000, 0.8f, 0.8f, data_0022C6CC[data_001FC724.func_00043700()][player]);
        break;
    }
}
