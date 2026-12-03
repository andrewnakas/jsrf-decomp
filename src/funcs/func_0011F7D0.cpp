/* sym: ?func_00011C80@Object_0011F530@@UAEXH@Z = 0x0011F7D0 */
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
    int func_00074E70(int list, int index);
};

// The models: slot 5 draws one.
struct Model_0011F7D0 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);

};

struct Animated_0011F7D0 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void *motion, float time);
};

// The class whose table is at 0x1D8F88.
struct Object_0011F530 : Node {
    virtual void func_00011C80(int argument);

    int unknown_44;
    int current;
    int unknown_4c;
    int unknown_50;
    int previous;
    int unknown_58;
    Vector3 position;
    Model_0011F7D0 *model_68;
    Animated_0011F7D0 *model_6c;
    void *motion_70;
    char unknown_74[0x8];
    float time_7c;
    Animated_0011F7D0 *model_80;
    void *motion;
    float time;

    void func_0011F6F0(const char *text, char *out);
};

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
float func_0003D750(float scale, int text);
int func_00145CCB(char *buffer, const char *format, ...);
void func_0003D5D0(float x, float y, float scale, unsigned int color, float first, float second, int text);

extern Game *data_0022FCE0;
extern Device_00251D6C *data_00251D6C;
extern Object_00046670 data_001F93C8;
extern Light_00046920 *data_001F963C;
extern const char *data_002254B0[];
extern const char *data_00225528[];

// Slot 3: on passes 0 and 8 draws, under a white light from +z at +0x5c, the animated model at +0x80, the model at
// +0x68 and the animated one at +0x6c, then the number of the current entry (list 5 of object 0x128a, plus 1)
// right-aligned at 200, its two texts from data_002254B0 / data_00225528 at 58, and those of entry +0x54 through
// func_0011F6F0 at the top; passes 0, 7 and 8 set the depth to 1.
void Object_0011F530::func_00011C80(int pass)
{
    Object_00074E50 *settings = (Object_00074E50 *)data_0022FCE0->func_000128C0(0x128a);
    switch (pass) {
    case 0:
    case 8: {
        Light_00046920 light = *data_001F963C;
        light.value_50 = 0;
        light.color_04 = 0xffffff;
        light.color_08 = 0x644600;
        light.direction.x = 0.0f;
        light.direction.y = 0.0f;
        light.direction.z = 1.0f;
        data_001F93C8.func_000466D0();
        data_001F93C8.func_00046740(&light);
        data_001F93C8.func_00046940(0);
        data_00251D6C->slot33(-25.0f);
        func_001BAA00();
        func_001BAAA0(&position.x);
        if (model_80) {
            model_80->slot5(motion, time);
        }
        if (model_68) {
            model_68->slot5(0, 0);
        }
        if (model_6c) {
            model_6c->slot5(motion_70, time_7c);
        }
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        data_001F93C8.func_00046A30();
        char number[128];
        char second[64];
        char first[64];
        func_00145CCB(number, "%d", settings->func_00074E70(5, current) + 1);
        float width = func_0003D750(1.0f, (int)number);
        func_0003D5D0(200.0f - width, 138.0f, 1.1f, 0xffffffff, 1.0f, 1.0f, (int)number);
        func_0003D5D0(58.0f, 178.0f, 1.1f, 0xffffffff, 0.6f, 0.6f, (int)data_002254B0[current]);
        func_0003D5D0(58.0f, 264.0f, 1.1f, 0xffffffff, 0.6f, 0.6f, (int)data_00225528[current]);
        func_0011F6F0(data_002254B0[previous], first);
        func_0003D5D0(64.0f, 64.0f, 1.1f, 0xffffffff, 0.9f, 0.9f, (int)first);
        func_0011F6F0(data_00225528[previous], second);
        func_0003D5D0(90.0f, 93.0f, 1.1f, 0xffffffff, 0.9f, 0.9f, (int)second);
    }
    case 7:
        depth = 1.0f;
        break;
    }
}
