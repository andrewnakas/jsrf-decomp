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

struct Game {
    void *func_000128C0(int id);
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
    virtual void __stdcall slot24();
    virtual void __stdcall slot25();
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
    virtual void __stdcall slot81(int stage, int texture);
    virtual void __stdcall slot82();
    virtual void __stdcall slot83();
    virtual void __stdcall slot84();
    virtual void __stdcall slot85(int stage, int value);
};

struct Object_00133350 {
    void func_00133350();
};

struct Object_00120420 : Node {
    char unknown_0044[0x194];
    float value_1d8;
    char unknown_01dc[0x4];
    int value_1e0;
    unsigned int value_1e4;
    char unknown_01e8[0x2c];
    int value_214;
    char unknown_0218[0x4];
    int value_21c;
    char unknown_0220[0x244];
    Vector3 offset_464;
    char unknown_0470[0x49e];
    unsigned char flags_90e[4];
    char unknown_0912[0x826];
    int value_1138;
    char unknown_113c[0x1d7e];
    unsigned char flag_2eba;
    unsigned char flag_2ebb;
    unsigned char flag_2ebc;
    char unknown_2ebd;
    unsigned char flag_2ebe;
    unsigned char flag_2ebf;
    unsigned char flag_2ec0;
    char unknown_2ec1[0x334];
    unsigned char flag_31f5;
    unsigned char flag_31f6;
    char unknown_31f7[0x66];
    unsigned char flag_325d;
    char unknown_325e;
    unsigned char flag_325f;
    unsigned char flag_3260;
    char unknown_3261[2];
    unsigned char flag_3263;
    unsigned char flag_3264;
    char unknown_3265[2];
    unsigned char flag_3267;
    char unknown_3268;
    unsigned char flag_3269;
    char unknown_326a[0xa];
    unsigned char flag_3274;
    unsigned char flag_3275;

    void func_00121480(int index);
    void func_00121640(int index);
    void func_001216A0(int index, float alpha);
    void func_00124910();
    void func_00125DF0(int value);
    void func_00133370();
    void func_00133450();
    void func_00134320(int value);
};

// The class whose table is at 0x1DA350 (destructor 0x127E60).
struct Object_00127E60 {
    char unknown_00[0x84];
    int value_84;

    void func_00128820();
};

void func_0003D610(float x, float y, float scale, unsigned int color, float width, float height, int text);

extern Game *data_0022FCE0;
extern Device_00251D6C *data_00251D6C;
extern Object_00043700 data_001FC724;
extern int data_00251D54;
extern int *data_00227BA8[];
extern int *data_00227C50[];

// Mode 4 of the graffiti screen: lights the flags of object 0x1de2's buttons, draws object 0x1de3's list
// (func_00124910, func_00125DF0), the hint unless at steps 6 to 9 (+0x214) or with +0x1e0 set, and then by the step
// the prompt from data_00227C50 at (48, 378) and the pieces (func_00121480 with func_001216A0 or func_00121640 for
// the piece at +0x84) with device slot 85 off for both stages.
void Object_00127E60::func_00128820()
{
    Object_00120420 *menu = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
    Object_00120420 *list = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de3);
    list->func_00124910();
    menu->flag_325f = 1;
    menu->flag_3274 = 1;
    menu->flag_3275 = 1;
    if (menu->value_1e4 >= 8) {
        menu->flag_3260 = 1;
        menu->flag_31f5 = 1;
        menu->flag_325d = 1;
        menu->flag_31f6 = 1;
        menu->flag_3263 = 1;
        menu->flag_3264 = 1;
    }
    if (menu->value_214 == 6 || menu->value_214 > 6 && menu->value_214 <= 9) {
        menu->flag_3267 = 1;
    } else {
        menu->flag_3269 = 1;
    }
    menu->offset_464.x = -24.0f;
    menu->offset_464.y = 5.4f;
    menu->offset_464.z = 100.0f;
    list->func_00125DF0(0);
    if (menu->value_214 != 7 && menu->value_214 != 8 && menu->value_214 != 9 && menu->value_214 != 6 &&
        menu->value_1e0 == 0) {
        func_0003D610(90.0f, 173.0f, 1.0f, 0xffffffff, 0.8f, 0.8f, *data_00227BA8[data_001FC724.func_00043700()]);
    }
    menu->Node::func_00011C90();
    menu->func_00133450();
    switch (menu->value_214) {
    case 0:
    case 3:
        func_0003D610(48.0f, 378.0f, 1.0f, 0xffffffff, 0.8f, 0.8f, data_00227C50[data_001FC724.func_00043700()][0]);
        break;
    case 9:
        if (menu->value_1e0 == 0) {
            menu->func_00134320(4);
            func_0003D610(48.0f, 378.0f, 1.0f, 0xffffffff, 0.8f, 0.8f, data_00227C50[data_001FC724.func_00043700()][0]);
        }
        break;
    case 7:
        if (menu->value_1e0 == 0) {
            menu->func_00134320(1);
            func_0003D610(48.0f, 378.0f, 1.0f, 0xffffffff, 0.8f, 0.8f, data_00227C50[data_001FC724.func_00043700()][1]);
        }
        break;
    case 8:
        if (menu->value_1e0 == 0) {
            menu->func_00134320(0);
            if (menu->flags_90e[menu->value_21c]) {
                func_0003D610(48.0f, 378.0f, 1.0f, 0xffffffff, 0.8f, 0.8f, data_00227C50[data_001FC724.func_00043700()][1]);
            } else {
                func_0003D610(48.0f, 378.0f, 1.0f, 0xffffffff, 0.8f, 0.8f, data_00227C50[data_001FC724.func_00043700()][2]);
            }
        }
        break;
    case 10:
    case 11:
        if (menu->value_1e0 == 0) {
            data_00251D6C->slot85(0, 0);
            data_00251D6C->slot85(1, 0);
            menu->func_00121480(value_84);
            menu->func_001216A0(value_84, menu->value_1d8);
            if (data_00251D54 != -1) {
                data_00251D54 = -1;
                data_00251D6C->slot81(0, -1);
            }
            data_00251D6C->slot85(0, 1);
            data_00251D6C->slot85(1, 1);
        }
        break;
    case 6:
        if (menu->value_1e0 == 0) {
            menu->func_00134320(2);
        }
    case 1:
        ((Object_00133350 *)menu)->func_00133350();
        menu->flag_2ebc = 1;
        menu->flag_2ec0 = 1;
        if (menu->value_1138 == 0) {
            menu->flag_2ebf = 1;
            menu->flag_2eba = 1;
        } else {
            menu->flag_2ebe = 1;
            menu->flag_2ebb = 1;
        }
        menu->func_00133370();
        if (menu->flags_90e[menu->value_21c]) {
            func_0003D610(48.0f, 378.0f, 1.0f, 0xffffffff, 0.8f, 0.8f, data_00227C50[data_001FC724.func_00043700()][1]);
            if (menu->value_1e0 == 0 && menu->value_214 != 6) {
                data_00251D6C->slot85(0, 0);
                data_00251D6C->slot85(1, 0);
                menu->func_00121480(value_84);
                menu->func_00121640(value_84);
                if (data_00251D54 != -1) {
                    data_00251D54 = -1;
                    data_00251D6C->slot81(0, -1);
                }
                data_00251D6C->slot85(0, 1);
                data_00251D6C->slot85(1, 1);
            }
        } else {
            func_0003D610(48.0f, 378.0f, 1.0f, 0xffffffff, 0.8f, 0.8f, data_00227C50[data_001FC724.func_00043700()][2]);
        }
        break;
    }
}
