/* sym: ??0Object_0004ABA0@@QAE@PAUNode@@HIHHH@Z = 0x0004A910 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ??1Object_0004ABA0@@UAE@XZ = 0x00051630 */
/* sym: ?func_00011C90@Object_0004ABA0@@UAEXXZ = 0x00051FC0 */
/* sym: ?func_00011C90_2@Object_0004ABA0@@UAEXXZ = 0x00052010 */
/* sym: ?func_00011C90_4@Object_0004ABA0@@UAEXXZ = 0x00052050 */
/* sym: ?func_00011C90_8@Object_0004ABA0@@UAEXXZ = 0x00052090 */

extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);

struct Game {
    void func_000127C0(int index, unsigned int value);
};

extern Game *data_0022FCE0;

struct Object_00039BE0 {
    void func_0003AE20(int type);
};

extern Object_00039BE0 data_001EFFB0;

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

// Object 9 (table 0x1CAAB0): stage/area manager node.
struct Object_0004ABA0 : Node {
    Object_0004ABA0(Node *owner, int id, unsigned int flags, int areaHigh, int areaLow, int kind);
    virtual ~Object_0004ABA0();
    virtual void func_00011C90();
    virtual void func_00011C90_2();
    virtual void func_00011C90_4();
    virtual void func_00011C90_8();

    int unknown_0044;
    int unknown_0048;
    int unknown_004c;
    int unknown_0050;
    int unknown_0054;
    int area;
    unsigned int state;
    char unknown_0060[0x14];
    int unknown_0074;
    int unknown_0078;
    int unknown_007c;
    int unknown_0080;
    int unknown_0084;
    int unknown_0088;
    int unknown_008c;
    int unknown_0090;
    int unknown_0094;
    char unknown_0098[0x180];
    int unknown_0218;
    int unknown_021c;
    int unknown_0220;
    int unknown_0224;
    int unknown_0228;
    int unknown_022c;
    int unknown_0230;
    int unknown_0234;
    int pending;
    int unknown_023c;
    void *listHead;
    void **listTail;
    int unknown_0248;
    int unknown_024c;
    int unknown_0250;
    int unknown_0254;
    int unknown_0258;
    int unknown_025c;
    int unknown_0260;
    int unknown_0264;
    int unknown_0268;
    int unknown_026c;
    int unknown_0270;
    int unknown_0274;
    int unknown_0278;
    int unknown_027c;
    int unknown_0280;
    int unknown_0284;
    int unknown_0288;
    int unknown_028c;
    int unknown_0290;
    int unknown_0294;
    int unknown_0298;
    char unknown_029c[0x14];
    int unknown_02b0;
    char unknown_02b4[0xd0c];
    unsigned int delay;
    char unknown_0fc4[0x1c];
    int unknown_0fe0;
    int unknown_0fe4;
    char unknown_0fe8[8];
    int unknown_0ff0;
    int unknown_0ff4[4];
    int unknown_1004[4];
    int unknown_1014;
    int unknown_1018;
    int unknown_101c;
    int unknown_1020;
    char unknown_1024[0x10];
    int unknown_1034;
    int unknown_1038;
    int unknown_103c;
    int unknown_1040;
    int unknown_1044;
    int unknown_1048;
    int stage;
    int unknown_1050;
    int unknown_1054[7];
};

// Initializes the stage/area manager node: stores area/kind identifiers, resets game state slots
// (4, 0x6d..0x8c, 0x8d..0xac, 0xcd..0xec, 0x2d..0x4c), zeroes internal state fields and list
// pointers, and clears bitset 0 of data_001EFFB0 via func_0003AE20.
Object_0004ABA0::Object_0004ABA0(Node *owner, int id, unsigned int flags, int areaHigh, int areaLow, int kind)
    : Node(owner, id, flags)
{
    unknown_0044 = kind;
    unknown_0048 = 0;
    unknown_004c = areaHigh & 0xffff;
    unknown_0050 = areaLow & 0xffff;
    area = (unknown_004c << 16) | unknown_0050;
    state = 0;
    unknown_1048 = 0;

    data_0022FCE0->func_000127C0(4, -1);

    for (unsigned int i = 0x6d; i <= 0x8c; i++) {
        data_0022FCE0->func_000127C0(i, 0);
    }
    for (unsigned int i = 0x8d; i <= 0xac; i++) {
        data_0022FCE0->func_000127C0(i, 0);
    }
    for (unsigned int i = 0xcd; i <= 0xec; i++) {
        data_0022FCE0->func_000127C0(i, 0);
    }

    for (int i = 0; i < 4; i++) {
        unknown_0ff4[i] = 0;
        unknown_1004[i] = 0;
    }

    listHead = 0;
    listTail = &listHead;

    unknown_0074 = 0;
    unknown_0078 = 0;
    unknown_007c = 0;
    unknown_0080 = 0;
    unknown_0084 = 0;
    unknown_0088 = 0;
    unknown_008c = 0;
    unknown_0090 = 0;
    unknown_0094 = 0;
    unknown_0218 = 0;
    unknown_021c = 0;
    unknown_0220 = 0;
    unknown_0224 = 0;
    unknown_0228 = 0;
    unknown_022c = 0;
    unknown_1044 = 0;
    unknown_0230 = 0;
    unknown_0234 = 0;
    pending = 0;
    unknown_0248 = 0;
    unknown_024c = 0;
    unknown_0250 = 0;
    unknown_0254 = 0;
    unknown_0258 = 0;
    unknown_025c = 0;
    unknown_0260 = 0;
    unknown_0264 = 0;
    unknown_0268 = 0;
    unknown_026c = 0;
    unknown_0270 = 0;
    unknown_0274 = 0;
    unknown_0278 = 0;
    unknown_027c = 0;
    unknown_0280 = 0;
    unknown_0284 = 0;
    unknown_0288 = 0;
    unknown_028c = 0;
    unknown_0290 = 0;
    unknown_0294 = 0;
    unknown_0298 = 0;
    unknown_02b0 = 0;
    unknown_0fe0 = 0;
    unknown_0fe4 = 0;
    memset(unknown_1054, 0, sizeof(unknown_1054));
    unknown_0ff0 = 0;

    for (unsigned int i = 0; i < 0x20; i++) {
        data_0022FCE0->func_000127C0(i + 0x2d, -1);
    }

    unknown_1014 = -1;
    unknown_1018 = -1;
    unknown_101c = 0;
    unknown_1020 = 0;
    unknown_1034 = 0;
    unknown_1038 = 0;
    delay = 0;
    data_001EFFB0.func_0003AE20(0);
    unknown_103c = 0;
}
