/* sym: ??0Object_001377C0@@QAE@PAUNode@@HI@Z = 0x00137570 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Object_001377C0@@UAE@XZ = 0x001377C0 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ??0Object_00137390@@QAE@PAUNode@@HI@Z = 0x001374F0 */
/* sym: ??0Object_001379E0@@QAE@PAUNode@@HI@Z = 0x00139970 */
/* sym: ??0Object_00071040@@QAE@PAUNode@@HIH@Z = 0x00070E30 */
/* sym: ??0Object_00134880@@QAE@PAUNode@@HI@Z = 0x001346F0 */
/* sym: ?func_00011C90@Object_001377C0@@UAEXXZ = 0x00137950 */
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

struct Light_00046920 {
    int unknown_00;
    unsigned int color_04;
    unsigned int color_08;
    int unknown_0c;
    Vector3 direction;
    char unknown_1c[0x24];
    unsigned int color_40;
    int unknown_44;
    unsigned int color_48;
    int unknown_4c;
    int value_50;
    char unknown_54[0x1c];
};

struct Object_00046670 {
    void func_00046740(Light_00046920 *light);
    void func_00046920(Light_00046920 *light);
    void func_00046940(int enable);
};

struct Game {
    void func_000127C0(int index, unsigned int value);
};

struct Object_00039BE0 {
    void func_0003A7F0(int row, int column, int value, int page);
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
    virtual void __stdcall slot74(int source, int destination);
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78();
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual void __stdcall slot81();
    virtual void __stdcall slot82(int stage, int value);
};

// The children the constructor adds.
struct Object_00137390 {
    Object_00137390(Node *owner, int id, unsigned int flags);

    char unknown_00[0xb0];
};

struct Object_001379E0 {
    Object_001379E0(Node *owner, int id, unsigned int flags);

    char unknown_000[0x3e0];
};

struct Object_00071040 {
    Object_00071040(Node *owner, int id, unsigned int flags, int value);

    char unknown_000[0x520];
};

struct Object_00134880 {
    Object_00134880(Node *owner, int id, unsigned int flags);

    char unknown_000[0x73c];
};

// The class whose table is at 0x1DEA20: overrides slot 1 of Node.
struct Object_001377C0 : Node {
    Object_001377C0(Node *owner, int id, unsigned int flags);
    virtual ~Object_001377C0();
    virtual void func_00011C90();

    int value_44;
    int value_48;
    int value_4c;
};

extern Game *data_0022FCE0;
extern Object_00046670 data_001F93C8;
extern Device_00251D6C *data_00251D6C;
extern int data_00251D44;
extern Object_00039BE0 data_001EFFB0;
extern int data_0022CE90[4][5];

// Sets flag 0x200, sets value 0x1bb of the game to 1, adds an Object_00137390 (id 0x1dec, flags 1), an
// Object_001379E0 (0x1de9), an Object_00071040 (0x128a, value 1) and an Object_00134880 (0x1de7, all flags 0x200),
// points the light along z in white and turns it off, sets alpha blending on the device, clears +0x44 to +0x4c and
// hands the 4 by 5 table at data_0022CE90 to func_0003A7F0 (page 1).
Object_001377C0::Object_001377C0(Node *owner, int id, unsigned int flags) : Node(owner, id, flags)
{
    this->flags |= 0x200;
    data_0022FCE0->func_000127C0(0x1bb, 1);
    new Object_00137390(this, 0x1dec, 1);
    new Object_001379E0(this, 0x1de9, 0x200);
    new Object_00071040(this, 0x128a, 0x200, 1);
    new Object_00134880(this, 0x1de7, 0x200);
    Light_00046920 light;
    data_001F93C8.func_00046920(&light);
    light.color_48 = 0xffffff;
    light.color_40 = 0xffffff;
    light.direction.x = 0.0f;
    light.direction.y = 0.0f;
    light.direction.z = 1.0f;
    light.value_50 = 0;
    light.color_04 = 0xffffff;
    light.color_08 = 0;
    data_001F93C8.func_00046740(&light);
    data_001F93C8.func_00046940(0);
    if (data_00251D44 != 2) {
        data_00251D44 = 2;
        data_00251D6C->slot82(0, 2);
    }
    data_00251D6C->slot74(0x302, 0x303);
    value_44 = 0;
    value_48 = 0;
    value_4c = 0;
    for (unsigned int i = 0; i < 4; i++) {
        for (unsigned int j = 0; j < 5; j++) {
            data_001EFFB0.func_0003A7F0(i, j, data_0022CE90[i][j], 1);
        }
    }
}
