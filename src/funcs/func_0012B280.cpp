/* sym: ?func_00011C80@Object_00127E60@@UAEXH@Z = 0x0012B280 */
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
    virtual void __stdcall slot33(float value);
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
};

struct Object_00120420 {
    char unknown_0000[0x1c8];
    int mode;
    int step;
    char unknown_01d0[0x4];
    int value_1d4;
    char unknown_01d8[0x8];
    int value_1e0;
    char unknown_01e4[0x28];
    int value_20c;
    char unknown_0210[0x248];
    Vector3 offset_458;
    Vector3 offset_464;
    char unknown_0470[0x2a89];
    unsigned char flag_2ef9;
    char unknown_2efa[0x36d];
    unsigned char flag_3267;

    void func_00125DF0(int value);
    void func_00126920(int which);
    void func_00134490();
};

// The class whose table is at 0x1DA350 (destructor 0x127E60).
struct Object_00127E60 : Node {
    virtual ~Object_00127E60();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);

    int value_44;
    char unknown_048[0x18];
    int value_60;
    int value_64;

    void func_0012B0A0();
    void func_0012B180();
    void func_001284F0(int index);
    void func_0012F600();
};

void func_0003D610(float x, float y, float scale, unsigned int color, float width, float height, int text);

extern Game *data_0022FCE0;
extern Device_00251D6C *data_00251D6C;
extern Object_00043700 data_001FC724;
extern int *data_00227B78[];
extern int *data_00227BA8[];
extern int *data_00227E18[];

// Slot 3: in pass 9, inside a device scene, draws by the stage at +0x44 (func_0012F600 in stages 1 and 5;
// func_0012B180 and func_0012B0A0 in 2 to 4, with func_001284F0 for object 0x1de2's step and, in stage 3 step 7,
// object 0x1de3's func_00125DF0 and a caption), then the two button hints the flags at +0x64 and +0x60 ask for
// (func_00126920 with their offsets) and, when +0x1e0 is set, func_00134490.
void Object_00127E60::func_00011C80(int pass)
{
    if (pass != 9) {
        return;
    }
    Object_00120420 *menu = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
    value_60 = 0;
    value_64 = 0;
    if (data_00251D6C->slot44() < 0) {
        return;
    }
    switch (value_44) {
    case 1:
    case 5:
        if (menu->value_1d4 == 6) {
            menu->flag_3267 = 1;
        }
        func_0012F600();
        break;
    case 4:
        func_0012B180();
        func_0012B0A0();
        break;
    case 2:
        value_64 = 1;
        value_60 = 1;
        func_0012B180();
        func_0012B0A0();
        func_001284F0(menu->step);
        break;
    case 3:
        value_64 = 1;
        if (menu->step == 7) {
            menu->flag_3267 = 1;
            Object_00120420 *list = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de3);
            data_00251D6C->slot33(-9.0f);
            list->func_00125DF0(0);
            data_00251D6C->slot33(0.0f);
        }
        if (menu->step == 8) {
            if (menu->value_1e0 == 0 && menu->value_20c == 1) {
                menu->flag_2ef9 = 1;
            }
            value_64 = 0;
        }
        if (menu->mode == 4) {
            value_64 = 0;
        }
        func_0012B180();
        func_0012B0A0();
        func_001284F0(menu->step);
        if (menu->step == 7 && menu->value_1e0 == 0) {
            func_0003D610(65.0f, 140.0f, 1.0f, 0xff000000, 0.8f, 0.8f, *data_00227E18[data_001FC724.func_00043700()]);
        }
        break;
    }
    if (value_64) {
        menu->offset_464.x = -25.0f;
        menu->offset_464.y = 15.0f;
        menu->offset_464.z = 100.0f;
        menu->func_00126920(1);
        func_0003D610(80.0f, 78.0f, 1.0f, 0xff000000, 0.8f, 0.8f, *data_00227BA8[data_001FC724.func_00043700()]);
    }
    if (value_60) {
        menu->offset_458.x = -16.0f;
        menu->offset_458.y = 15.0f;
        menu->offset_458.z = 100.0f;
        menu->func_00126920(0);
        func_0003D610(170.0f, 78.0f, 1.0f, 0xff000000, 0.8f, 0.8f, *data_00227B78[data_001FC724.func_00043700()]);
    }
    if (menu->value_1e0) {
        menu->func_00134490();
    }
    data_00251D6C->slot45();
}
