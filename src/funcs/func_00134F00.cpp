/* sym: ?func_00011C90@Object_00134880@@UAEXXZ = 0x00134F00 */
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

struct Object_000667D0 {
    void func_000666F0(int first, int second);
};

// Member slot of the 0x1DE828 class (0x38 bytes): its state, and the port's id at +0x10.
struct Slot_00134970 {
    int state;
    char unknown_04[0xc];
    int id;
    char unknown_14[0x24];
};

struct Count_00134F00 {
    int values[4];
};

// The class whose table is at 0x1DE828: overrides slots 1 and 3 of Node.
struct Object_00134880 : Node {
    virtual ~Object_00134880();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);

    char unknown_044[0x20];
    unsigned int state;
    char unknown_068[0x4e4];
    Slot_00134970 slots[4];
    char unknown_62c[0xc0];
    Count_00134F00 counts[4];

    int func_00134890();
    void func_00134970();
    void func_00134AB0();
    void func_00134D70();
    int func_00134E00();
    void func_00135B40(int index);
    int func_00136410();
    void func_00136690();
    void func_001367D0();
    void func_00137250();
};

int func_000256A0(unsigned int index, int argument);
int func_000256C0(unsigned int index, int argument);

extern Game *data_0022FCE0;
extern Object_000667D0 *data_00251F24;

// Slot 1: steps the state at +0x64 (0 to 11), checking object 0x1deb (func_00137920 for 3; func_00137910 hands it
// 2 or 4 when leaving): 4 clears the slots and their counts, 5 waits for every slot to reach state 5 or 6 (then 7,
// func_00134D70) or goes to 9 when func_00134890 finds nothing, 7 to 11 run the closing steps.
void Object_00134880::func_00011C90()
{
    Object_00137910 *game = (Object_00137910 *)data_0022FCE0->func_000128C0(0x1deb);
    switch (state) {
    case 0:
        state = 1;
        break;
    case 1:
        if (game->func_00137920() == 3) {
            state = 2;
        }
        break;
    case 2:
        func_00134AB0();
        state = 5;
        break;
    case 3:
        break;
    case 4:
        state = 5;
        func_00134970();
        for (int i = 0; i < 4; i++) {
            slots[i].state = 0;
            counts[i].values[0] = 0;
            counts[i].values[1] = 0;
            counts[i].values[2] = 0;
            counts[i].values[3] = 0;
        }
        break;
    case 9:
        if (func_00134890() == 1) {
            state = 5;
        }
        break;
    case 5:
        if (func_00134890() == 0) {
            state = 9;
        } else if (func_00134E00() != 1) {
            func_00137250();
            for (int j = 0; j < 4; j++) {
                func_00135B40(j);
            }
            int ready = 0;
            for (int k = 0; k < 4; k++) {
                if (slots[k].state == 6 || slots[k].state == 5) {
                    ready++;
                }
            }
            if (ready == 4) {
                state = 7;
                func_00134D70();
            }
        }
        break;
    case 6:
        func_00136690();
        func_001367D0();
        state = 1;
        game->func_00137910(2);
        break;
    case 7:
        state = 8;
        data_00251F24->func_000666F0(0, 1);
        break;
    case 8:
        state = 10;
        func_00136410();
        break;
    case 10:
        if (func_000256A0(0x19, 7) == 1) {
            state = 11;
        }
        break;
    case 11:
        if (func_000256C0(0x19, 1) != 0) {
            func_00136690();
            func_001367D0();
            game->func_00137910(4);
        }
        break;
    }
}
