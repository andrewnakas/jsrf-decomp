/* sym: ?func_00011C90@Object_001379E0@@UAEXXZ = 0x0013A340 */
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

struct Game {
    void *func_000128C0(int id);
};

struct Object_00137910 {
    void func_00137910(int value);
    int func_00137920();
};

// The class whose table is at 0x1DEA60: overrides slots 1 and 3 of Node.
struct Object_001379E0 : Node {
    virtual ~Object_001379E0();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);

    int mode;
    char unknown_048[4];
    int value_4c;
    char unknown_050[8];
    unsigned int value_58;
    char unknown_05c[8];
    int kind;
    char unknown_068[0x240];
    unsigned int count;
    char unknown_2ac[4];
    int state;

    void func_001379F0();
    void func_00138070();
    void func_001380C0();
    int func_00139430();
    void func_001394F0();
    void func_001395F0();
    void func_00139B50();
    void func_00139C00();
    void func_00139CF0();
    void func_00139F40();
    int func_0013A140();
};

void func_00024600(int color);
void func_00024620(unsigned int color, float rate);
int func_00024650();

extern Game *data_0022FCE0;

// Slot 1: steps the state at +0x2b0 with object 0x1deb (func_00137920, func_00137910) and the screen fades
// (func_00024600/func_00024620, func_00024650 for done); in state 7 runs the input handler for the mode at +0x44
// (func_00139B50, func_00139C00, func_00139CF0, func_00139F40 unless func_0013A140 is 1 in mode 4), in state 10 goes
// to 7 once +0x2a8 allows it for the kind at +0x64.
void Object_001379E0::func_00011C90()
{
    Object_00137910 *game = (Object_00137910 *)data_0022FCE0->func_000128C0(0x1deb);
    switch (state) {
    case 0:
        func_00138070();
        state = 5;
        func_00024600(0xff000000);
        func_00024620(0, 0.05f);
        break;
    case 5:
        if (func_00024650()) {
            func_00024620(0, 1.0f / 60.0f);
            state = 7;
        }
        break;
    case 6:
        if (func_00024650()) {
            game->func_00137910(5);
            func_001380C0();
        }
        break;
    case 2:
        state = 1;
        game->func_00137910(2);
        func_001395F0();
        func_001380C0();
        break;
    case 3:
        func_00024620(0xff000000, 0.05f);
        state = 6;
        break;
    case 1:
        if (game->func_00137920() == 1) {
            state = 4;
        }
        break;
    case 4:
        func_00138070();
        state = 7;
        break;
    case 10:
        func_001394F0();
        if (func_00139430() == 0) {
            switch (kind) {
            case 0:
                if (count > 0) {
                    state = 7;
                }
                break;
            case 1:
                if (value_4c == 0) {
                    if (value_58 + 2 <= count) {
                        state = 7;
                    }
                } else if (count != 0) {
                    state = 7;
                }
                break;
            }
        }
        break;
    case 7:
        func_001394F0();
        if (func_00139430() == 0) {
            func_001379F0();
            switch (mode) {
            case 0:
                func_00139B50();
                break;
            case 1:
                func_00139C00();
                break;
            case 2:
                func_00139CF0();
                break;
            case 4:
                if (func_0013A140() == 1) {
                    break;
                }
            case 3:
                func_00139F40();
                break;
            }
        }
        break;
    }
}
