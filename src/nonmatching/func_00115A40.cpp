/* fuzzy: 97.9 */
/* sym: ?func_00011C80_2@Object_00115900@@UAEXH@Z = 0x00115A40 */
struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAAE0(float *vector);
unsigned int func_0014C690(float value);
float func_0003D750(float scale, int text);
void func_0003D5D0(float x, float y, float scale, unsigned int color, float first, float second, int text);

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

struct Object_00043700 {
    int func_00043700();
};

extern Object_00043700 data_001FC724;

// The text tables by language, the text of each entry kind and the title text by language.
extern const char **data_0021BC60[];
extern unsigned int data_0021C450[];
extern const char *data_002221F8[];

// The places of the 24 marks.
extern Vector3 data_00221A48[24];

// The object 0x1167: its entry lists.
struct Object_00077BF0 {
    int func_00077B70(int index);
    int func_00077BF0(int list, int index);
    int func_00077C10(int list, int index);
};

struct Object_000128C0 {
    void *func_000128C0(int id);
};

extern Object_000128C0 *data_0022FCE0;

// A joint of a model: its scale at 0x14.
struct Joint_00115A40 {
    char unknown_00[0x14];
    Vector3 scale;
};

struct Object_00047470 {
    virtual ~Object_00047470();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void func_00047690(void *motion, float time);

    char unknown_04[4];
    Joint_00115A40 *joints;

    void func_00047F40(unsigned int color);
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

// The class whose table is at 0x1D2BB0 (destructor 0x115900).
struct Object_00115900 : Node {
    virtual ~Object_00115900();
    virtual void func_00011C80_2(int argument);

    char unknown_044[8];
    Object_00047470 *frame;
    Object_00047470 *board;
    Object_00047470 *marks[24];
    Vector3 position;
    char unknown_0c0[0x10];
    Object_00047470 *figure;
    void *motion;
    float time;
    Object_00047470 *backdrop;
    float phase;
};

// Slot 9: on passes 0 and 8 draws at the point at 0xb4 under a white light from +z: the models at 0xdc, 0xd0 (its
// motion and time), 0x4c and 0x50, then each of the 24 marks at 0x54 placed at data_00221A48 and scaled by its first
// joint (when it is not the mark 0x77B70 of object 0x1167 selects in list 1: grey when the list has it, lit as usual
// when it lacks it; the selected mark is red pulsing with the phase at 0xe0) with its kind's name centred under it;
// then the title at the right. Pass 7 sets the depth to 1.
// Retail 0x115be3..0x115c12 / 0x115cce..0x115ce4 compute `x * -125 + 255` with fmul/fadd; this compiler folds the
// same source to `255 - x * 125` (fmul/fsubr), the same value bit for bit since the negation is exact.
void Object_00115900::func_00011C80_2(int argument)
{
    Object_00077BF0 *entries = (Object_00077BF0 *)data_0022FCE0->func_000128C0(0x1167);
    switch (argument)
    {
    case 0:
    case 8: {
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
        if (backdrop)
        {
            backdrop->func_00047690(0, 0.0f);
        }
        data_00251D6C->slot33(-25.0f);
        if (figure)
        {
            figure->func_00047690(motion, time);
        }
        if (frame)
        {
            frame->func_00047690(0, 0.0f);
        }
        if (board)
        {
            board->func_00047690(0, 0.0f);
        }
        for (int i = 0; i < 24; i++)
        {
            if (marks[i])
            {
                func_001BA9C0();
                func_001BAAE0(&marks[i]->joints->scale.x);
                func_001BAAA0(&data_00221A48[i].x);
                if (entries->func_00077B70(1) != i)
                {
                    if (!entries->func_00077C10(1, i))
                    {
                        marks[i]->func_00047690(0, 0.0f);
                    }
                    else
                    {
                        marks[i]->func_00047F40(0xff404040);
                        marks[i]->func_00047690(0, 0.0f);
                        marks[i]->func_00047F40(0xff94ffdb);
                    }
                }
                else
                {
                    unsigned int color = 0xff000000 | func_0014C690(phase * (130.0f - 255.0f) + 255.0f) << 16 |
                                         func_0014C690(phase * (70.0f - 140.0f) + 140.0f) << 8 |
                                         func_0014C690(phase * (0.0f - 0.0f) + 0.0f);
                    marks[i]->func_00047F40(color);
                    marks[i]->func_00047690(0, 0.0f);
                    marks[i]->func_00047F40(0xff94ffdb);
                }
                func_001BAA50();
                float half = func_0003D750(0.6f, (int)data_0021BC60[data_001FC724.func_00043700()]
                                                     [data_0021C450[entries->func_00077BF0(1, i)]]) * 0.5f;
                func_0003D5D0(data_00221A48[i].x * 10.0f - half, data_00221A48[i].y * -10.0f + 18.0f, 1.1f,
                              0xffffffff, 0.6f, 0.6f,
                              (int)data_0021BC60[data_001FC724.func_00043700()]
                                                [data_0021C450[entries->func_00077BF0(1, i)]]);
            }
        }
        data_001F93C8.func_00046A30();
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        float width = func_0003D750(0.7f, (int)data_002221F8[data_001FC724.func_00043700()]);
        func_0003D5D0(576.0f - width, 410.0f, 1.1f, 0xffffffff, 0.7f, 0.7f,
                      (int)data_002221F8[data_001FC724.func_00043700()]);
        break;
    }
    case 7:
        depth = 1.0f;
        break;
    }
}
