/* sym: ?func_00011C80@Object_00120420@@UAEXH@Z = 0x00127080 */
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
    virtual void __stdcall slot24(int value);
    virtual void __stdcall slot25(int value);
    virtual void __stdcall slot26();
    virtual void __stdcall slot27();
    virtual void __stdcall slot28();
    virtual void __stdcall slot29();
    virtual void __stdcall slot30();
    virtual void __stdcall slot31();
    virtual void __stdcall slot32();
    virtual void __stdcall slot33();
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
    virtual void __stdcall slot110(int stage, int type, unsigned int value);
    virtual void __stdcall slot111(int stage, int type, unsigned int *value);
};

struct Material_00127080 {
    char unknown_00[0x30];
    int stage;
};

struct Frame_00127080 {
    char unknown_00[0xc];
    Material_00127080 *material;
    char unknown_10[4];
    float position[3];
};

struct Motion_00127080 {
    short unknown_0;
    short frames;
};

struct Model_00133370 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(Motion_00127080 *motion, float frame);

    char unknown_04[4];
    Frame_00127080 *frame;
    char unknown_0c[4];
    int value_10;
    char unknown_14[0x10];
    unsigned int flags;
    char unknown_28[0x30];
    float scale;
};

struct Game {
    void *func_000128C0(int id);
};

struct Object_00043700 {
    int func_00043700();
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

struct Object_00120420 : Node {
    virtual void func_00011C80(int argument);

    char unknown_0044[0x17c];
    int step;
    unsigned short choice;
    char unknown_01c6[0x1a];
    int message;
    char unknown_01e4[0x24c0];
    Motion_00127080 *motion;
    char unknown_26a8[0x37c];
    Model_00133370 *models[12];
    char unknown_2a54[0x78e];
    unsigned char shown[12];

    void func_00134490();
};

void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void func_001BAA60(float x, float y, float z);
void func_001BB670(float angle);
void func_001BB230(float x, float y, float z);
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAAE0(float *vector);
unsigned int func_0014C690(float value);
void func_0003D610(float x, float y, float scale, unsigned int color, float width, float height, int text);

extern Game *data_0022FCE0;
extern Device_00251D6C *data_00251D6C;
extern Object_00043700 data_001FC724;
extern float data_0022771C;
extern float data_00258F98;
// File-static in retail: only this function refers to it.
static float data_00258F9C;
extern int *data_00227B18[];

// The four channels of a colour.
struct Channels_00127080 {
    unsigned int alpha;
    unsigned int red;
    unsigned int green;
    unsigned int blue;
};

// Slot 19 of the graffiti editor (table 0x1DA2C0), phase 9 only: at step 3 resets device slots 24/25 and the
// zoom at data_0022771C to 0.5; at steps 4 and 8 draws the twelve models shown by +0x31e2 at (-32, 24, 950): the
// one picked by +0x1c4 (9 to 11) zoomed by data_0022771C and tinted toward cyan by data_00258F98, model 7 playing
// the motion at +0x26a4; then the choice's text at (100, 290), or func_00134490 when +0x1e0 is set.
void Object_00120420::func_00011C80(int phase)
{
    unsigned int color;
    data_0022FCE0->func_000128C0(0x1de3);
    data_0022FCE0->func_000128C0(0x1de6);
    if (phase != 9)
        return;
    switch (step) {
    case 0:
    case 1:
    case 2:
        return;
    case 3:
        data_00251D6C->slot24(0);
        data_00251D6C->slot25(-1);
        data_0022771C = 0.5f;
        return;
    case 4:
    case 8:
        for (int i = 0; i < 12; i++) {
            if (!shown[i])
                continue;
            func_001BA9C0();
            if (choice == 0 && i == 9 || choice == 1 && i == 10 || choice == 2 && i == 11) {
                models[i]->flags &= ~1;
                models[i]->value_10 = 0;
                func_001BAA60(-32.0f, 24.0f, 949.0f);
                if (data_0022771C > 0.0f && models[i] != 0) {
                    float size = 0.5f - data_0022771C + 1.0f;
                    func_001BA9C0();
                    func_001BB670(0.5f);
                    if (size > 1.0f) {
                        func_001BAAA0(models[i]->frame->position);
                        func_001BB230(size, size, 0.0f);
                        func_001BAAE0(models[i]->frame->position);
                    }
                    if (data_0022771C < 1.0f)
                        models[i]->scale = data_0022771C;
                    models[i]->slot5(0, 0);
                    if (data_0022771C < 1.0f)
                        models[i]->scale = -1.0f;
                    func_001BAA50();
                }
                if (models[i] != 0) {
                    data_00251D6C->slot111(models[i]->frame->material->stage, 1, &color);
                    Channels_00127080 channels;
                    channels.alpha = color >> 24;
                    channels.red = (color >> 16) & 0xff;
                    channels.green = (color >> 8) & 0xff;
                    channels.blue = color & 0xff;
                    unsigned int tint = (channels.green + func_0014C690((int)(0xff - channels.green) * data_00258F98)) << 8 |
                                       (channels.red + func_0014C690((int)-channels.red * data_00258F98)) << 16 |
                                       (channels.blue + func_0014C690((int)(0xff - channels.blue) * data_00258F98)) |
                                       channels.alpha << 24;
                    data_00251D6C->slot110(models[i]->frame->material->stage, 1, tint);
                    models[i]->slot5(0, 0);
                    data_00251D6C->slot110(models[i]->frame->material->stage, 1, color);
                }
            } else if (i == 7) {
                models[7]->flags &= ~1;
                models[7]->flags |= 1;
                models[7]->value_10 = 0;
                Motion_00127080 *playing = motion;
                if (playing != 0) {
                    int frames = playing->frames;
                    if ((data_00258F9C += 1.0f) >= frames)
                        data_00258F9C = 0.0f;
                }
                func_001BAA60(-32.0f, 24.0f, 950.0f);
                models[7]->slot5(motion, data_00258F9C);
            } else {
                func_001BAA60(-32.0f, 24.0f, 950.0f);
                models[i]->slot5(0, 0);
            }
            func_001BAA50();
        }
        if (!message)
            func_0003D610(100.0f, 290.0f, 1.0f, 0xffffffff, 0.8f, 0.8f, data_00227B18[data_001FC724.func_00043700()][choice]);
        if (message)
            func_00134490();
        break;
    }
}
