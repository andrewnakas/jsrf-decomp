/* sym: ??0Object_000ACFB0@@QAE@PAUNode@@HIPAUParams_000AD4B0@@H@Z = 0x000AD4B0 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ??1Object_000ACFB0@@UAE@XZ = 0x000ACFB0 */
/* sym: ?func_00011C90@Object_000ACFB0@@UAEXXZ = 0x000AD7C0 */
/* sym: ?func_00011C90_1@Object_000ACFB0@@UAEXXZ = 0x000ADD20 */
/* sym: ?func_00011C80@Object_000ACFB0@@UAEXH@Z = 0x000AD040 */
/* sym: ?func_00011C90_2@Object_000ACFB0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_3@Object_000ACFB0@@UAEXXZ = 0x000AEE80 */
/* sym: ?func_00011C80_1@Object_000ACFB0@@UAEXH@Z = 0x000AE660 */
/* sym: ?func_00011C80_3@Object_000ACFB0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C80_4@Object_000ACFB0@@UAEXH@Z = 0x000B3DE0 */
extern "C" void *memset(void *destination, int value, unsigned int size);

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

    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
};

struct Object_00016200 {
    int func_0001D950(void *source, int id);
};

extern Object_00016200 data_0022FCE8;

void *func_00025700(unsigned int index, int first, int second, int third);
float func_0014C7F0(float value);

struct Frame_000AD040 {
    char unknown_00[0x1c];
    float z;
};

Frame_000AD040 *func_000BA4C0(Frame_000AD040 *root, int index);

struct Model_000AD4B0 {
    char unknown_00[8];
    Frame_000AD040 *root;
    int unknown_0c;
    int value_10;
};

struct Params_000AD4B0 {
    unsigned int flags;
    unsigned int assetId;
    int unknown_08[3];
    int value_14;
};

struct PartA_000AD4B0 {
    char unknown_00[0xc];
    float value_0c;
    char unknown_10[0xc];
    int value_1c;
    int value_20;
};

struct PartB_000AD4B0 {
    char unknown_00[0x6c];
    int value_6c;
    int value_70;
};

struct Object_000ACFB0;

struct Object_000B45A0 : Node {
    char unknown_040[0x94];
    unsigned int flags_d4;

    void func_000B46E0(Object_000ACFB0 *object);
};

// The vehicle/mover node (table 0x1CD6E8, 0x21c bytes, destructor func_000ACFB0).
struct Object_000ACFB0 : Node {
    Object_000ACFB0(Node *owner, int id, unsigned int flags, Params_000AD4B0 *entry, int value);
    virtual ~Object_000ACFB0();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C80_4(int argument);

    int unknown_040;
    int value_044;
    int value_048;
    int value_04c;
    char unknown_050[0xa0];
    int value_0f0;
    int value_0f4;
    int unknown_0f8;
    unsigned int bank;
    int value_100;
    void *colData;
    int colHandle;
    int arr_10c[2];
    char buf_114[0x24];
    PartA_000AD4B0 *partA;
    int value_13c;
    char buf_140[0x10];
    void *extraData;
    char buf_154[0x24];
    PartB_000AD4B0 *partB;
    int value_17c;
    char buf_180[0x10];
    Params_000AD4B0 params;
    Model_000AD4B0 *model;
    void *shadowModel;
    unsigned int flags_1b0;
    int value_1b4;
    int value_1b8;
    int value_1bc;
    float length;
    int value_1c4;
    char unknown_1c8[0x54];

    void func_000AD2D0();
};

// Constructs Object_000ACFB0 from Params_000AD4B0: copies params, propagates owner's top bit at +0xd4, clears state,
// loads model (bank 7, slot 2), measures its length from frames 1 and 3 (func_000BA4C0), loads optional shadow/collision/
// extra data, allocates tracking structs at 0x138 and 0x178, and registers with owner via func_000B46E0.
Object_000ACFB0::Object_000ACFB0(Node *owner, int id, unsigned int flags, Params_000AD4B0 *entry, int value)
    : Node(owner, id, flags)
{
    if (!entry) {
        func_00011BE0(this);
        func_00011C20(child);
        return;
    }
    params = *entry;
    if (((Object_000B45A0 *)owner)->flags_d4 & 0x80000000) {
        params.flags |= 0x80000000;
    } else {
        params.flags &= ~0x80000000;
    }
    memset(&flags_1b0, 0, 0x30);
    flags_1b0 = 0x4000000;
    value_1b4 = 0;
    value_1bc = value;
    value_1b8 = 0;
    length = 0.0f;
    value_1c4 = 0;
    model = 0;
    shadowModel = 0;
    value_048 = 0;
    partA = 0;
    value_044 = -1;
    value_04c = -1;
    value_100 = -1;
    value_0f4 = 0;
    value_0f0 = 0;
    func_000AD2D0();

    bank = params.assetId >> 10;
    model = (Model_000AD4B0 *)func_00025700(7, bank, 2, params.assetId);
    if (model) {
        model->value_10 = 5;
        Frame_000AD040 *first = func_000BA4C0(model->root, 1);
        Frame_000AD040 *third = func_000BA4C0(model->root, 3);
        length = func_0014C7F0(third->z - first->z);
    }
    if (!model) {
        func_00011BE0(this);
        func_00011C20(child);
        return;
    }
    if (params.flags & 0x20000000) {
        shadowModel = func_00025700(7, bank, 3, params.assetId);
    }
    memset(arr_10c, 0, sizeof(arr_10c));
    colData = func_00025700(7, bank, 5, params.assetId);
    if (colData) {
        colHandle = data_0022FCE8.func_0001D950(colData, -1);
        arr_10c[0] = colHandle;
    }
    memset(buf_114, 0, 0x24);
    memset(&partA, 0, 0x18);
    partA = (PartA_000AD4B0 *)operator new(0x24);
    memset(partA, 0, 0x24);
    partA->value_1c = 3;
    partA->value_20 = 0;
    partA->value_0c = length * 2.5f;
    value_13c = 1;
    memset(buf_154, 0, 0x24);
    memset(&partB, 0, 0x18);
    extraData = func_00025700(7, bank, 8, params.assetId);
    if (extraData) {
        partB = (PartB_000AD4B0 *)operator new(0x74);
        memset(partB, 0, 0x74);
        partB->value_6c = 4;
        partB->value_70 = 0;
        value_17c = 1;
    } else {
        partB = 0;
    }
    ((Object_000B45A0 *)owner)->func_000B46E0(this);
}
