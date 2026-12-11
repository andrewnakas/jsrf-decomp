/* sym: ?func_00011C80@Object_0006EC00@@UAEXH@Z = 0x0006EC80 */
struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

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

struct Game {
    void func_00012750();
    void func_00012770();
};

extern Game *data_0022FCE0;

struct Rect_0006EC80 {
    int x0;
    int y0;
    int x1;
    int y1;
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
    virtual void __stdcall slot30(Rect_0006EC80 *rect);
    virtual void __stdcall slot31(unsigned int mode, float nearZ, float farZ);
    virtual void __stdcall slot32();
    virtual void __stdcall slot33(float offset);
};

extern Device_00251D6C *data_00251D6C;

// A motion: its frame count at +0x2.
struct Motion_0005F060 {
    short unknown_00;
    short frames;
};

struct Model_0006EC80 {
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void Draw(Motion_0005F060 *motion, float time);
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void func_001BAA60(float x, float y, float z);
void __fastcall func_001BAAA0(float *vector);
float func_0003D750(float scale, int text);
void func_0003D610(float x, float y, float scale, unsigned int color, float width, float height, int text);

// The class whose table is at 0x1CC660 (constructor 0x6F200, destructor 0x6EC00).
struct Object_0006EC00 : Node {
    virtual void func_00011C80(int argument);

    char unknown_044[0x54];
    unsigned int show;
    int unknown_9c;
    int text;
    Model_0006EC80 *model;
    Model_0006EC80 *left;
    Model_0006EC80 *right;
    Motion_0005F060 *motion;
    float time;
    int life;
    float offset[3];
};

// Slot 3: clears the screen; on pass 7 sets the depth to 1, on pass 19 draws the model at +0xa4 (the text is white
// without one), the two side models at +0xa8/+0xac with the shared motion when shown, and the text at +0xa0 (centred
// lower down with flag 0x2000000).
void Object_0006EC00::func_00011C80(int argument)
{
    Rect_0006EC80 rect;
    rect.x0 = 0;
    rect.y0 = 0;
    rect.x1 = 640;
    rect.y1 = 480;
    data_00251D6C->slot33(0.0f);
    data_00251D6C->slot30(&rect);
    data_00251D6C->slot31(0x222, 1.0f, 4000.0f);
    data_0022FCE0->func_00012750();
    unsigned int color = 0xff000000;
    switch (argument) {
    case 7:
        depth = 1.0f;
        break;
    case 19: {
        data_00251D6C->slot33(-28.5f);
        func_001BAA00();
        func_001BAAA0(offset);
        if (model) {
            model->Draw(0, 0.0f);
        } else {
            color = 0xffffffff;
        }
        if (show & 0x1000000) {
            func_001BA9C0();
            func_001BAA60(45.0f, -33.5f, -19.0f);
            if (left) {
                left->Draw(motion, time);
            }
            func_001BAA50();
        }
        if (show & 0x800000) {
            func_001BA9C0();
            func_001BAA60(48.0f, -33.5f, -19.0f);
            if (right) {
                right->Draw(motion, time);
            }
            func_001BAA50();
        }
        float pos[2];
        pos[0] = 128.0f;
        pos[1] = 140.0f;
        if (show & 0x2000000) {
            pos[0] = 320.0f - func_0003D750(1.0f, text) * 0.5f;
            pos[1] = 227.0f;
        }
        func_0003D610(pos[0], pos[1], 1.0f, color, 1.0f, 1.0f, text);
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        if (show & 0x400000) {
            data_0022FCE0->func_00012770();
        }
        break;
    }
    }
}
