/* sym: ?func_00011C80@Object_0010F620@@UAEXH@Z = 0x0010F670 */
struct Vector3 {
    float x;
    float y;
    float z;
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
    Node *drawNext;
    Node **drawLink;
    Node ***drawTail;

    Node *func_00011BD0();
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

extern Device_00251D6C *data_00251D6C;

struct Object_00043700 {
    int func_00043700();
};

extern Object_00043700 data_001FC724;
extern int *data_00221738[];

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
unsigned int func_0014C690(float value);
float func_0003D750(float scale, int text);
void func_0003D5D0(float x, float y, float scale, unsigned int color, float first, float second, int text);

// A sprite's model; slot 5 draws it, func_00047F40 sets its colour.
struct Model_00133370 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);

    void func_00047F40(int value);
};

struct Root_0010F500 {
    char unknown_00[0xe0];
    int value_e0;
};

// The class whose constructor is func_0010F500.
struct Object_0010F620 : Node {
    Object_0010F620(Node *owner, int id, unsigned int flags);
    virtual ~Object_0010F620();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C80_2(int argument);

    int unknown_040;
    Model_00133370 *sprites[3];
    Vector3 position;
    unsigned int value_5c;
    int value_60;
    int value_64;
    int value_68;
    float fade;
};

// Slot 3: on 0 and 8, with device slot 33 at -25, draws the three sprites at the position; the one picked by the
// root's 0xe0 (0: the third, 1: the second) is tinted with the fade at 0x6c as alpha while it is drawn. Then the
// text of entry 0xe0 (entry 2 for 0x5c from 9 to 12 when 0xe0 is 0) of the language's table (data_00221738 by
// func_00043700) is drawn right-aligned at 580, 410 (func_0003D750 gives its width). On 7, depth 1.1.
void Object_0010F620::func_00011C80(int argument)
{
    Root_0010F500 *root = (Root_0010F500 *)func_00011BD0();
    switch (argument) {
    case 0:
    case 8: {
        unsigned int alpha = func_0014C690(fade * 255.0f);
        data_00251D6C->slot33(-25.0f);
        func_001BAA00();
        func_001BAAA0(&position.x);
        if (sprites[0]) {
            sprites[0]->slot5(0, 0);
        }
        if (sprites[2]) {
            if (root->value_e0 == 0) {
                sprites[2]->func_00047F40(alpha | 0xffffff00);
            }
            sprites[2]->slot5(0, 0);
            if (root->value_e0 == 0) {
                sprites[2]->func_00047F40(-1);
            }
        }
        if (sprites[1]) {
            if (root->value_e0 == 1) {
                sprites[1]->func_00047F40(alpha | 0xffffff00);
            }
            sprites[1]->slot5(0, 0);
            if (root->value_e0 == 1) {
                sprites[1]->func_00047F40(-1);
            }
        }
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        if (value_5c >= 9 && value_5c <= 12) {
            if (root->value_e0 == 0) {
                float width = func_0003D750(0.8f, data_00221738[data_001FC724.func_00043700()][2]);
                func_0003D5D0(580.0f - width, 410.0f, 1.1f, 0xffffffff, 0.8f, 0.8f,
                              data_00221738[data_001FC724.func_00043700()][2]);
            } else {
                float width = func_0003D750(0.8f, data_00221738[data_001FC724.func_00043700()][root->value_e0]);
                func_0003D5D0(580.0f - width, 410.0f, 1.1f, 0xffffffff, 0.8f, 0.8f,
                              data_00221738[data_001FC724.func_00043700()][root->value_e0]);
            }
        } else {
            float width = func_0003D750(0.8f, data_00221738[data_001FC724.func_00043700()][root->value_e0]);
            func_0003D5D0(580.0f - width, 410.0f, 1.1f, 0xffffffff, 0.8f, 0.8f,
                          data_00221738[data_001FC724.func_00043700()][root->value_e0]);
        }
        break;
    }
    case 7:
        depth = 1.1f;
        break;
    }
}
