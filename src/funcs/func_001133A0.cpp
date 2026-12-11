/* sym: ?func_00011C80_2@Object_00113280@@UAEXH@Z = 0x001133A0 */
struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAC50(int *angles, int order);
void __fastcall func_001BAF70(Vector3 *eye, Vector3 *target, int roll);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void func_001BB230(float x, float y, float z);
void func_001BB630(float distance);
void func_001BB650(float distance);
unsigned int func_0014C690(float value);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void func_001BAA60(float x, float y, float z);
void func_0003D5D0(float x, float y, float scale, unsigned int color, float first, float second, int text);
float func_0003D750(float scale, int text);

struct Object_00043700 {
    int func_00043700();
};

extern Object_00043700 data_001FC724;
extern int *data_00221A30[];
int func_000F7BE0(unsigned int stage);

struct Object_00014A80 {
    int func_00014C60(int value);
};

extern Object_00014A80 data_001EB938;

// The screen rectangle device slot 30 takes.
struct Rect_001133A0 {
    int x;
    int y;
    int width;
    int height;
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
    virtual void __stdcall slot30(Rect_001133A0 *rect);
    virtual void __stdcall slot31(int angle, float aspect, float range);
    virtual void __stdcall slot32();
    virtual void __stdcall slot33(float value);
    virtual void __stdcall slot34();
    virtual void __stdcall slot35();
    virtual void __stdcall slot36(float *screen, Vector3 *point);
};

extern Device_00251D6C *data_00251D6C;

struct Light_00046920 {
    int unknown_00;
    unsigned int color_04;
    unsigned int color_08;
    int unknown_0c;
    Vector3 direction;
    char unknown_1c[0x34];
    int value_50;
    char unknown_54[0x1c];
};

struct Object_00046670 {
    void func_000466D0();
    void func_00046740(Light_00046920 *light);
    void func_00046940(int enable);
    void func_00046A30();
};

extern Object_00046670 data_001F93C8;
extern Light_00046920 *data_001F963C;

struct Game {
    void func_00012750();
    int func_000127E0(int index);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Frame_001133A0 {
    char unknown_00[0x80];
    float matrix[16];
};

// A model: its frame at 0x8.
struct Model_00133370 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void *animation, float frame);

    char unknown_04[0x54];
    float value_58;

    void func_00047F40(int value);
};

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



struct Object_00077BF0 {
    int func_00077B90(int list, int key);
};

// Object 0x1167.
struct Object_00077B70 {
    char unknown_000[0x134];
    unsigned int stage;
    char unknown_138[0x10];
    int value_148;

    int func_00077B70(int index);
};

// The class whose slot 7 is 0x113290.
struct Object_00113280 : Node {
    virtual ~Object_00113280();
    virtual void func_00011C90_4();
    virtual void func_00011C80_2(int argument);

    Model_00133370 *base;
    Model_00133370 *frame;
    Model_00133370 *firstButton;
    Model_00133370 *secondButton;
    char unknown_054[4];
    Model_00133370 *cover;
    Model_00133370 *firstModel;
    void *first;
    float firstFrame;
    Model_00133370 *back;
    Model_00133370 *thirdModel;
    void *third;
    float thirdFrame;
    Model_00133370 *secondModel;
    void *second;
    float secondFrame;
    Vector3 position;
    char unknown_090[0x108];
    int value;
    float timer;
};

// Slot 9 (the animations and frames at 0x60, 0x70 and 0x7c are those slot 7, 0x113290, steps): on passes 0 and 8 draws
// at the point at 0x84 the models at 0x68, then (depth bias -25) 0x44, 0x48, 0x5c (posed by 0x60/0x64), the two buttons
// at 0x4c and 0x50 (grey 0xff505050 while func_00077B90 of object 0x1167 has no key 3 or 4, else the one picked by
// +0x198 fading with the timer at 0x19c), 0x58 and 0x6c (at (9, -19), half size, posed by 0x70/0x74 with its +0x58 at
// -1 for the draw); unless object 0x1167 has +0x148 set or its stage kind is 2 or 7, the model at 0x78 (posed by
// 0x7c/0x80) and text 2 of the language at (48, 322). Then the text of func_00077B70(0) right-aligned at 580, 410. Pass
// 7 sets the depth to 1.
void Object_00113280::func_00011C80_2(int argument)
{
    Object_00077B70 *course = (Object_00077B70 *)data_0022FCE0->func_000128C0(0x1167);
    switch (argument) {
    case 0:
    case 8: {
        unsigned int alpha = func_0014C690(timer * 255.0f);
        func_001BAA00();
        func_001BAAA0(&position.x);
        if (back) {
            back->slot5(0, 0);
        }
        data_00251D6C->slot33(-25.0f);
        if (base) {
            base->slot5(0, 0);
        }
        if (frame) {
            frame->slot5(0, 0);
        }
        if (firstModel) {
            firstModel->slot5(first, firstFrame);
        }
        if (firstButton) {
            if (!((Object_00077BF0 *)course)->func_00077B90(0, 3)) {
                firstButton->func_00047F40(0xff505050);
            } else if (value == 0) {
                firstButton->func_00047F40(alpha | 0xffffff00);
            }
            firstButton->slot5(0, 0);
            if (!((Object_00077BF0 *)course)->func_00077B90(0, 3) || value == 0) {
                firstButton->func_00047F40(-1);
            }
        }
        if (secondButton) {
            if (!((Object_00077BF0 *)course)->func_00077B90(0, 4)) {
                secondButton->func_00047F40(0xff505050);
            } else if (value == 1) {
                secondButton->func_00047F40(alpha | 0xffffff00);
            }
            secondButton->slot5(0, 0);
            if (!((Object_00077BF0 *)course)->func_00077B90(0, 4) || value == 1) {
                secondButton->func_00047F40(-1);
            }
        }
        if (cover) {
            cover->slot5(0, 0);
        }
        if (thirdModel) {
            func_001BA9C0();
            func_001BAA60(9.0f, -19.0f, 0.0f);
            func_001BB230(0.5f, 0.5f, 1.0f);
            float saved = thirdModel->value_58;
            thirdModel->value_58 = -1.0f;
            thirdModel->slot5(third, thirdFrame);
            thirdModel->value_58 = saved;
            func_001BAA50();
        }
        if (course->value_148 == 0 && func_000F7BE0(course->stage) != 2 && func_000F7BE0(course->stage) != 7) {
            if (secondModel) {
                func_001BA9C0();
                func_001BAA60(6.465473f, -31.199984f, 0.0f);
                secondModel->slot5(second, secondFrame);
                func_001BAA50();
            }
            func_0003D5D0(48.0f, 322.0f, 1.1f, 0xffffffff, 0.6f, 0.6f,
                          data_00221A30[data_001FC724.func_00043700()][2]);
        }
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        float width = func_0003D750(0.8f, data_00221A30[data_001FC724.func_00043700()][course->func_00077B70(0)]);
        func_0003D5D0(580.0f - width, 410.0f, 1.1f, 0xffffffff, 0.8f, 0.8f,
                      data_00221A30[data_001FC724.func_00043700()][course->func_00077B70(0)]);
        break;
    }
    case 7:
        depth = 1.0f;
        break;
    }
}
