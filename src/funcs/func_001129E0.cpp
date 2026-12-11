/* sym: ?func_00011C80_2@Object_001128B0@@UAEXH@Z = 0x001129E0 */
struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void func_001BAA60(float x, float y, float z);
unsigned int func_0014C690(float value);
void func_0003D5D0(float x, float y, float scale, unsigned int color, float first, float second, int text);
float func_0003D750(float scale, int text);
int func_00145CCB(char *buffer, const char *format, ...);
int func_000F7BE0(unsigned int stage);

struct Object_00043700 {
    int func_00043700();
};

extern Object_00043700 data_001FC724;
extern int *data_002219E0[];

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
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Texture_001129E0 {
    char unknown_00[0x10];
    unsigned int stage;
};

struct Material_001129E0 {
    char unknown_00[0xc];
    Texture_001129E0 *texture;
};

// A model: its material at 0x8.
struct Model_00133370 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void *animation, float frame);

    int unknown_04;
    Material_001129E0 *material;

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
    virtual void func_00011C90_6();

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
    char unknown_138[0xc];
    int value_144;
    int value_148;
    char unknown_14c[0x64];
    int value_1b0;
    int value_1b4;
    int unknown_1b8;
    int value_1bc;
    int value_1c0;

    int func_00077B70(int index);
};

// The class whose table is at 0x1D2A00 (destructor 0x1128B0, slot 7 0x1128C0).
struct Object_001128B0 : Node {
    virtual ~Object_001128B0();
    virtual void func_00011C90_2();
    virtual void func_00011C90_4();
    virtual void func_00011C80_2(int argument);
    virtual void func_00011C90_6();

    Model_00133370 *base;
    Model_00133370 *frame;
    Model_00133370 *fourthButton;
    Model_00133370 *firstButton;
    Model_00133370 *unknown_54;
    Model_00133370 *secondButton;
    Model_00133370 *thirdButton;
    Model_00133370 *unknown_60;
    Model_00133370 *cover;
    Model_00133370 *record;
    Model_00133370 *back;
    Model_00133370 *firstModel;
    void *first;
    float firstFrame;
    Model_00133370 *panel;
    Model_00133370 *leftModel;
    Model_00133370 *rightModel;
    void *second;
    float secondFrame;
    Model_00133370 *thirdModel;
    void *third;
    float thirdFrame;
    Vector3 position;
    char unknown_0a8[0x108];
    int value;
    float timer;
};

// Slot 9 (the animations at 0x74, 0x88 and 0x94 are those slot 7, 0x1128C0, steps): on passes 0 and 8 draws at the
// point at 0x9c, with a plain white light, the panel at 0x7c (reading its texture's states 1 and 4), then (depth bias
// -25) the models at 0x44, 0x48 and 0x70, the four buttons at 0x50, 0x58, 0x5c and 0x4c (grey 0xff505050 while
// func_00077B90 of object 0x1167 has no key 0-3, else the one picked by +0x1b0 fading with the timer at 0x1b4), 0x64
// and 0x6c and the object's +0x1b0 at (540, 84); unless the object has +0x148 set, 0x68 and its +0x1b4 and
// "+0x1bc(+0x1c0%)" and, unless its stage kind is 2 or 7, the model at 0x90 and text 5 of the language at (48, 322);
// when its +0x144 is set, the models at 0x80 and 0x84 and text 4 at (48, 150). Then the text of func_00077B70(0)
// right-aligned at 576, 410. Pass 7 sets the depth to 1.
void Object_001128B0::func_00011C80_2(int argument)
{
    Object_00077B70 *course = (Object_00077B70 *)data_0022FCE0->func_000128C0(0x1167);
    switch (argument) {
    case 0:
    case 8: {
        unsigned int alpha = func_0014C690(timer * 255.0f);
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
        if (panel) {
            unsigned int colourOp;
            unsigned int alphaOp;
            data_00251D6C->slot111(panel->material->texture->stage, 1, &colourOp);
            data_00251D6C->slot111(panel->material->texture->stage, 4, &alphaOp);
            panel->slot5(0, 0);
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
            if (!((Object_00077BF0 *)course)->func_00077B90(0, 0)) {
                firstButton->func_00047F40(0xff505050);
            } else if (value == 0) {
                firstButton->func_00047F40(alpha | 0xffffff00);
            }
            firstButton->slot5(0, 0);
            if (!((Object_00077BF0 *)course)->func_00077B90(0, 0) || value == 0) {
                firstButton->func_00047F40(-1);
            }
        }
        if (secondButton) {
            if (!((Object_00077BF0 *)course)->func_00077B90(0, 1)) {
                secondButton->func_00047F40(0xff505050);
            } else if (value == 1) {
                secondButton->func_00047F40(alpha | 0xffffff00);
            }
            secondButton->slot5(0, 0);
            if (!((Object_00077BF0 *)course)->func_00077B90(0, 1) || value == 1) {
                secondButton->func_00047F40(-1);
            }
        }
        if (thirdButton) {
            if (!((Object_00077BF0 *)course)->func_00077B90(0, 2)) {
                thirdButton->func_00047F40(0xff505050);
            } else if (value == 2) {
                thirdButton->func_00047F40(alpha | 0xffffff00);
            }
            thirdButton->slot5(0, 0);
            if (!((Object_00077BF0 *)course)->func_00077B90(0, 2) || value == 2) {
                thirdButton->func_00047F40(-1);
            }
        }
        if (fourthButton) {
            if (!((Object_00077BF0 *)course)->func_00077B90(0, 3)) {
                fourthButton->func_00047F40(0xff505050);
            } else if (value == 3) {
                fourthButton->func_00047F40(alpha | 0xffffff00);
            }
            fourthButton->slot5(0, 0);
            if (!((Object_00077BF0 *)course)->func_00077B90(0, 3) || value == 3) {
                fourthButton->func_00047F40(-1);
            }
        }
        if (cover) {
            cover->slot5(0, 0);
        }
        if (back) {
            back->slot5(0, 0);
        }
        char text[16];
        func_00145CCB(text, "%d", course->value_1b0);
        func_0003D5D0(540.0f, 84.0f, 1.1f, 0xffffffff, 0.8f, 0.8f, (int)text);
        if (course->value_148 == 0) {
            if (record) {
                record->slot5(0, 0);
            }
            func_00145CCB(text, "%d", course->value_1b4);
            func_0003D5D0(116.0f, 352.0f, 1.1f, 0xffffffff, 0.8f, 0.8f, (int)text);
            func_00145CCB(text, "%d(%d%%)", course->value_1bc, course->value_1c0);
            func_0003D5D0(116.0f, 376.0f, 1.1f, 0xffffffff, 0.8f, 0.8f, (int)text);
            if (func_000F7BE0(course->stage) != 2 && func_000F7BE0(course->stage) != 7) {
                if (thirdModel) {
                    func_001BA9C0();
                    func_001BAA60(6.465473f, -31.199984f, 0.0f);
                    thirdModel->slot5(third, thirdFrame);
                    func_001BAA50();
                }
                func_0003D5D0(48.0f, 322.0f, 1.1f, 0xffffffff, 0.6f, 0.6f,
                              data_002219E0[data_001FC724.func_00043700()][5]);
            }
        }
        if (course->value_144) {
            if (leftModel) {
                func_001BA9C0();
                func_001BAA60(7.732626f, -13.7f, 0.0f);
                leftModel->slot5(second, secondFrame);
                func_001BAA50();
            }
            if (rightModel) {
                func_001BA9C0();
                func_001BAA60(5.759878f, -13.7f, 0.0f);
                rightModel->slot5(second, secondFrame);
                func_001BAA50();
            }
            func_0003D5D0(48.0f, 150.0f, 1.1f, 0xffffffff, 0.6f, 0.6f,
                          data_002219E0[data_001FC724.func_00043700()][4]);
        }
        data_001F93C8.func_00046A30();
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        float width = func_0003D750(0.8f, data_002219E0[data_001FC724.func_00043700()][course->func_00077B70(0)]);
        func_0003D5D0(576.0f - width, 410.0f, 1.1f, 0xffffffff, 0.8f, 0.8f,
                      data_002219E0[data_001FC724.func_00043700()][course->func_00077B70(0)]);
        break;
    }
    case 7:
        depth = 1.0f;
        break;
    }
}
