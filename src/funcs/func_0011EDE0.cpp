/* sym: ?func_00011C80@Object_0011EDA0@@UAEXH@Z = 0x0011EDE0 */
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

struct Object_00043700 {
    int func_00043700();
};

// The models at +0x7c and +0x80: slot 5 draws one.
struct Model_0011EDE0 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);

};

// The class whose table is at 0x1D8F20.
struct Object_0011EDA0 : Node {
    virtual void func_00011C80(int argument);

    int unknown_44;
    int unknown_48;
    unsigned int row;
    int mode;
    int unknown_54;
    int kind;
    int points;
    int rank_60;
    int rank_64;
    char unknown_68[0x8];
    int hours;
    int minutes;
    int seconds;
    Model_0011EDE0 *model_7c;
    Model_0011EDE0 *model_80;
    Vector3 target;
    char unknown_90[0x34];
    Vector3 position;
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BADB0(Vector3 *position);
float func_0003D750(float scale, int text);
int func_00145CCB(char *buffer, const char *format, ...);
void func_0003D5D0(float x, float y, float scale, unsigned int color, float first, float second, int text);

extern Device_00251D6C *data_00251D6C;
extern Object_00043700 data_001FC724;
extern int data_00225A8C[];
extern const char **data_0021BC60[];
extern int *data_0021C624[];

// Slot 3: on passes 0 and 8 draws the models at +0x80 (at +0x84) and +0x7c from +0xc4, then row +0x4c of a
// ranking list (55.2 apart): its label right-aligned at 320, the name of kind +0x58 at 340 and, by mode +0x50, the
// time +0x70.. ("%02d:%02d:%02d") or the score +0x5c ("%07dpts") right-aligned at 480 and the rank text (+0x64 or
// +0x60) right-aligned at 576; passes 0, 7 and 8 set the depth to 1.
void Object_0011EDA0::func_00011C80(int pass)
{
    switch (pass) {
    case 0:
    case 8: {
        data_00251D6C->slot33(-25.0f);
        func_001BAA00();
        func_001BAAA0(&position.x);
        func_001BA9C0();
        func_001BADB0(&target);
        if (model_80) {
            model_80->slot5(0, 0);
        }
        func_001BAA50();
        func_001BA9C0();
        if (model_7c) {
            model_7c->slot5(0, 0);
        }
        func_001BAA50();
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        float width = func_0003D750(0.65f, data_00225A8C[row]);
        func_0003D5D0(320.0f - width, row * 55.2f + 128.5f, 1.1f, 0xffffffff, 0.65f, 0.65f, data_00225A8C[row]);
        func_0003D5D0(340.0f, row * 55.2f + 102.0f, 1.1f, 0xff000000, 0.65f, 0.65f,
                      (int)data_0021BC60[data_001FC724.func_00043700()][kind]);
        char text[0x100];
        if (mode != 1) {
            func_00145CCB(text, "%02d:%02d:%02d", hours, minutes, seconds);
            width = func_0003D750(0.65f, (int)text);
            func_0003D5D0(480.0f - width, row * 55.2f + 124.0f, 1.1f, 0xff000000, 0.65f, 0.65f, (int)text);
            width = func_0003D750(0.65f, data_0021C624[data_001FC724.func_00043700()][rank_64]);
            func_0003D5D0(576.0f - width, row * 55.2f + 124.0f, 1.1f, 0xff000000, 0.65f, 0.65f,
                          data_0021C624[data_001FC724.func_00043700()][rank_64]);
        } else {
            func_00145CCB(text, "%07dpts", points);
            width = func_0003D750(0.65f, (int)text);
            func_0003D5D0(480.0f - width, row * 55.2f + 124.0f, 1.1f, 0xff000000, 0.65f, 0.65f, (int)text);
            width = func_0003D750(0.65f, data_0021C624[data_001FC724.func_00043700()][rank_60]);
            func_0003D5D0(576.0f - width, row * 55.2f + 124.0f, 1.1f, 0xff000000, 0.65f, 0.65f,
                          data_0021C624[data_001FC724.func_00043700()][rank_60]);
        }
    }
    case 7:
        depth = 1.0f;
        break;
    }
}
