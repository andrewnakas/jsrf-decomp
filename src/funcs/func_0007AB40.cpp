/* sym: ?func_00011C90_8@Object_00079B50@@UAEXXZ = 0x0007AB40 */
int func_0006F190();
int func_0014CCD0(float degrees);
float __fastcall func_0014C640(int angle);
unsigned int __fastcall func_0014CC80(unsigned int value, unsigned int minVal, unsigned int maxVal);
unsigned int __fastcall func_0014CBD0(unsigned int from, unsigned int to, float t);

struct Node {
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);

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

struct Object_00012170 : Node {
    char unknown_44[0x50];
    int unknown_94;
};

struct Object_00079B50 : Object_00012170 {
    virtual void func_00011C90_8();

    int mode;
    char unknown_9c[0x20];
    unsigned int alpha_bc;
    unsigned int alpha_c0;
    float timer_c4;
    char unknown_c8[0xc];
    int selected;
    int nextSelected;
    float blend;
    unsigned int color[3];
    int phase;
    unsigned int state;

    int func_00079FB0();
    void func_0007A170();
    void func_0007A4E0();
};

// Slot 13 of table 0x1CCDE8: steps the controller-prompt / pause dialog state machine (states 0..8: open animation,
// alpha fade-in, input handling and highlight pulse, selection cross-fade, fade-out, wait for func_0006F190, unlink).
void Object_00079B50::func_00011C90_8()
{
    switch (state) {
    case 0:
        selected = 1;
    case 1:
        timer_c4 += 1.0f;
        if (!(timer_c4 < 30.0f)) {
            timer_c4 = 29.0f;
            state = 2;
            alpha_bc = 0;
        }
        break;
    case 2:
        alpha_bc -= (int)((float)(0xff - alpha_bc) * -0.5f);
        if (alpha_bc >= 0xfa) {
            state = 3;
        }
        break;
    case 3:
        if (!func_00079FB0()) {
            if (mode == 0) {
                func_0007A170();
            } else {
                func_0007A4E0();
            }
            phase += func_0014CCD0(90.0f) / 20;
            color[selected] = 0x3f - (int)((func_0014C640(phase) + 1.0f) * -96.0f);
            color[selected] = func_0014CC80(color[selected], 0, 0xff);
        }
        break;
    case 4:
        blend += 0.1f;
        alpha_bc = func_0014CBD0(0xff, 0, blend);
        alpha_c0 = func_0014CBD0(0, 0xff, blend);
        if (blend >= 1.0f) {
            state = 3;
            selected = nextSelected;
            nextSelected = 0;
            blend = 0.0f;
            alpha_c0 = 0;
            alpha_bc = 0xff;
        }
        break;
    case 5:
        alpha_bc -= (int)((float)alpha_bc * 0.5f);
        if (alpha_bc < 10) {
            alpha_bc = 0;
            state = 6;
        }
        break;
    case 6:
        timer_c4 -= 1.0f;
        if (timer_c4 <= 0.0f) {
            timer_c4 = 0.0f;
            state = 8;
        }
        break;
    case 7:
        if (func_0006F190()) {
            state = 3;
        }
        break;
    case 8:
        func_00011BE0(this);
        func_00011C20(child);
        break;
    }
}
