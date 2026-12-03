/* sym: ?func_00011C80@Object_00134880@@UAEXH@Z = 0x00134B30 */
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
    int func_00137920();
};

struct Object_00043700 {
    int func_00043700();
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
    virtual long __stdcall slot44();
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
};

// Member slot of the 0x1DE828 class (0x38 bytes); the port's id at +0x10.
struct Slot_00134970 {
    char unknown_00[0x10];
    int id;
    char unknown_14[0x24];
};

// The class whose table is at 0x1DE828: overrides slots 1 and 3 of Node.
struct Object_00134880 : Node {
    virtual ~Object_00134880();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);

    char unknown_044[0x18];
    int port;
    char unknown_060[0x4];
    unsigned int state;
    char unknown_068[0x4e4];
    Slot_00134970 slots[4];

    void func_001357A0(int index);
    void func_00136830(int index);
    void func_00136990(int index);
    void func_00136C30();
    void func_00136D30();
    void func_00136E90(int index);
};

void func_0003D610(float x, float y, float scale, unsigned int color, float width, float height, int text);

extern Game *data_0022FCE0;
extern Device_00251D6C *data_00251D6C;
extern Object_00043700 data_001FC724;
extern char data_001CC7C4[];
extern char data_001CC7E0[];
extern char data_001CC7FC[];
extern char data_001CC818[];
extern char data_001CC834[];
extern char data_001DE728[];
extern char data_001DE868[];
extern char data_001DE89C[];
extern char data_001DE8D0[];
extern char data_001DE904[];

// Slot 3: in pass 9, while object 0x1deb is in state 3, draws inside a device scene (cleared first): in states 5 and
// 7 to 9 each slot's parts (func_00136990/func_00136830 for slots with an id, func_00136C30, then func_00136E90 and
// func_001357A0, or func_00136990 for empty ones); in state 9 also func_00136D30 and, for a port 0 to 3 (+0x5c),
// the message asking to reconnect that port's controller in the language's text.
void Object_00134880::func_00011C80(int pass)
{
    if (((Object_00137910 *)data_0022FCE0->func_000128C0(0x1deb))->func_00137920() != 3 || pass != 9) {
        return;
    }
    data_00251D6C->slot24(0);
    data_00251D6C->slot25(-1);
    if (data_00251D6C->slot44() < 0) {
        return;
    }
    switch (state) {
    case 5:
    case 7:
    case 8:
    case 9: {
        int i;
        for (i = 0; i < 4; i++) {
            if (slots[i].id >= 0) {
                func_00136990(i);
                func_00136830(i);
            }
        }
        func_00136C30();
        for (i = 0; i < 4; i++) {
            if (slots[i].id >= 0) {
                func_00136E90(i);
                func_001357A0(i);
            } else {
                func_00136990(i);
            }
        }
        break;
    }
    }
    if (state == 9) {
        func_00136D30();
        switch (data_001FC724.func_00043700()) {
        case 0:
            switch (port) {
            case 0:
                func_0003D610(170.0f, 170.0f, 1.0f, 0xff000000, 0.7f, 0.8f, (int)data_001DE904);
                break;
            case 1:
                func_0003D610(170.0f, 170.0f, 1.0f, 0xff000000, 0.7f, 0.8f, (int)data_001DE8D0);
                break;
            case 2:
                func_0003D610(170.0f, 170.0f, 1.0f, 0xff000000, 0.7f, 0.8f, (int)data_001DE89C);
                break;
            case 3:
                func_0003D610(170.0f, 170.0f, 1.0f, 0xff000000, 0.7f, 0.8f, (int)data_001DE868);
                break;
            }
            break;
        case 1:
            switch (port) {
            case 0:
                func_0003D610(170.0f, 194.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001CC818);
                break;
            case 1:
                func_0003D610(170.0f, 194.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001CC7FC);
                break;
            case 2:
                func_0003D610(170.0f, 194.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001CC7E0);
                break;
            case 3:
                func_0003D610(170.0f, 194.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001CC7C4);
                break;
            }
            if (port >= 0 && port <= 3) {
                func_0003D610(170.0f, 170.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001CC834);
            }
            break;
        case 2:
            if (port >= 0 && port <= 3) {
                func_0003D610(170.0f, 170.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DE728);
            }
            break;
        }
    }
    data_00251D6C->slot45();
}
