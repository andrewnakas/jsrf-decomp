/* sym: ?func_00011C80@Object_0011DC20@@UAEXH@Z = 0x0011DD10 */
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

struct Object_00067380 {
    int func_000673A0(int list, int index);
};

struct Object_00067960 {
    int *func_00067960();
};

// A record of the list func_00067960 gives (0x10 bytes): set, a count and a time in frames.
struct Record_0011DD10 {
    int set;
    int count;
    unsigned int time;
    int unknown_0c;
};

// A model with a colour (func_00047F40); slot 5 draws it, +0x58 is its alpha (-1 for none).
struct Model_00133370 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);

    char unknown_04[0x54];
    float alpha;

    void func_00047F40(int value);
};

struct Animated_0011DD10 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void *motion, float time);
};

// The class whose table is at 0x1D8CD0.
struct Object_0011DC20 : Node {
    virtual void func_00011C80(int argument);

    int unknown_44;
    int current;
    int unknown_4c;
    int unknown_50;
    int kind;
    Model_00133370 *model_58;
    Model_00133370 *models[3];
    Animated_0011DD10 *model_68;
    void *motion_6c;
    float time_70;
    char unknown_74[0xc];
    Animated_0011DD10 *model_80;
    void *motion;
    float time;
    Vector3 position;
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void func_001BB670(float angle);
int func_00145CCB(char *buffer, const char *format, ...);
void func_0003D5D0(float x, float y, float scale, unsigned int color, float first, float second, int text);

extern Game *data_0022FCE0;
extern Device_00251D6C *data_00251D6C;
extern Object_00046670 data_001F93C8;
extern Light_00046920 *data_001F963C;
extern Object_00043700 data_001FC724;
extern int *data_001FBB68[];

// Slot 3 (nothing without object 0x12af): on passes 0 and 8 draws, under a white light from +z at +0x8c, the
// animated models at +0x80 and +0x68, the model at +0x58 turned by -1 and the three at +0x5c (the current one plain,
// the others greyed and, when list 1 of object 0x12af lacks them, at half alpha); beside each its record of
// func_00067960 (title, "%s %d" count and "%s %02d:%02d" time) or the empty text, 76 apart; then the caption at (86,
// 90); passes 0, 7 and 8 set the depth to 1.
void Object_0011DC20::func_00011C80(int pass)
{
    Object_00067380 *list = (Object_00067380 *)data_0022FCE0->func_000128C0(0x12af);
    if (!list) {
        return;
    }
    switch (pass) {
    case 0:
    case 8: {
        Record_0011DD10 *records = (Record_0011DD10 *)((Object_00067960 *)list)->func_00067960();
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
        if (model_80) {
            model_80->slot5(motion, time);
        }
        if (model_68) {
            model_68->slot5(motion_6c, time_70);
        }
        if (model_58) {
            func_001BA9C0();
            func_001BB670(-1.0f);
            model_58->slot5(0, 0);
            func_001BAA50();
        }
        for (int i = 0; i < 3; i++) {
            if (models[i]) {
                if (current == i) {
                    models[i]->slot5(0, 0);
                } else if (list->func_000673A0(1, i)) {
                    models[i]->func_00047F40(0xff646464);
                    models[i]->slot5(0, 0);
                    models[i]->func_00047F40(0xffb2b2b2);
                } else {
                    models[i]->func_00047F40(0xff646464);
                    models[i]->alpha = 0.5f;
                    models[i]->slot5(0, 0);
                    models[i]->alpha = -1.0f;
                    models[i]->func_00047F40(0xffb2b2b2);
                }
            }
            if (records && records[i].set) {
                char text[32];
                float y = i * 76.0f;
                func_0003D5D0(290.0f, y + 132.0f, 1.1f, 0xff000000, 0.7f, 0.7f,
                              data_001FBB68[data_001FC724.func_00043700()][i + 1]);
                func_00145CCB(text, "%s %d", data_001FBB68[data_001FC724.func_00043700()][8], records[i].count);
                func_0003D5D0(290.0f, y + 150.0f, 1.1f, 0xff000000, 0.75f, 0.75f, (int)text);
                unsigned int seconds = records[i].time / 60;
                unsigned int minutes = seconds / 60;
                if (minutes > 99) {
                    minutes = 99;
                }
                func_00145CCB(text, "%s %02d:%02d", data_001FBB68[data_001FC724.func_00043700()][9], minutes,
                              seconds % 60);
                func_0003D5D0(290.0f, y + 168.0f, 1.1f, 0xff000000, 0.75f, 0.75f, (int)text);
            } else if (!kind) {
                func_0003D5D0(290.0f, i * 76.0f + 132.0f, 1.1f, 0xff000000, 0.8f, 0.8f,
                              data_001FBB68[data_001FC724.func_00043700()][0]);
            } else {
                func_0003D5D0(290.0f, i * 76.0f + 132.0f, 1.1f, 0xff000000, 0.8f, 0.8f,
                              data_001FBB68[data_001FC724.func_00043700()][0]);
            }
        }
        data_001F93C8.func_00046A30();
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        func_0003D5D0(86.0f, 90.0f, 1.1f, 0xffffffff, 0.8f, 0.8f, data_001FBB68[data_001FC724.func_00043700()][4]);
    }
    case 7:
        depth = 1.0f;
        break;
    }
}
