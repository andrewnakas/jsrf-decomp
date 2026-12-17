/* sym: ??0Object_00067980@@QAE@PAUNode@@HIHPAUInfo_00047080@@@Z = 0x00067B60 */
/* sym: ??1Object_00067980@@UAE@XZ = 0x00067980 */
/* sym: ??0Object_00012170@@QAE@PAUNode@@HI@Z = 0x00012170 */
/* sym: ??1Object_00012170@@UAE@XZ = 0x000121D0 */
/* sym: ?func_00011C90@Object_00067980@@UAEXXZ = 0x00067E90 */
/* sym: ?func_00011C80@Object_00067980@@UAEXH@Z = 0x00067310 */
/* sym: ?func_00011C90_4@Object_00067980@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_2@Object_00067980@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C90_8@Object_00067980@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_4@Object_00067980@@UAEXH@Z = 0x000B3DE0 */

extern "C" void *memcpy(void *to, const void *from, unsigned int size);
extern "C" void *memset(void *to, int value, unsigned int size);

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void func_000127C0(int index, unsigned int value);
};

extern Game *data_0022FCE0;

struct Slot_00047080 {
    int unknown_00[2];
    int unknown_08;
    int unknown_0c;
    char unknown_10[0x40];
};

struct Info_00047080 {
    Slot_00047080 slots[9];
};

struct Object_00047110 {
    int func_00047080(Info_00047080 *info);
};

extern Object_00047110 data_001F97A8;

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
    void func_00046700(const Light_00046920 *light);
    void func_00046740(Light_00046920 *light);
    void func_00046940(int enable);
};

extern Object_00046670 data_001F93C8;

struct PageGroup_000676A0 {
    int unknown_00;
    int count;
    int index;
    int unknown_0c;
};

struct Settings_000676A0 {
    PageGroup_000676A0 groups[3];
};

struct Item_00067730 {
    int unknown_00;
    int nextPage;
    int enabled;
    char unknown_0c[0x14];
};

extern Item_00067730 data_001FB948[9];
extern int data_001FBA68[];

struct Pair_00067B60 {
    int unknown_00;
    int unknown_04;
};

struct Slot_00067860 {
    int used;
    char unknown_04[0xc];
};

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

struct Object_00012170 : Node {
    Object_00012170(Node *owner, int id, unsigned int flags);
    virtual ~Object_00012170();

    char unknown_44[0x50];
    int unknown_94;
};

struct Object_00067980 : Object_00012170 {
    Object_00067980(Node *owner, int id, unsigned int flags, int mode, Info_00047080 *source);
    virtual ~Object_00067980();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C80_2(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C80_4(int argument);

    void func_000673D0(int kind, int enable);
    void func_000676A0();
    void func_00067730(int mode);
    void func_00067860(int mode);
    int func_00067A40(int mode);

    int state;
    int unknown_9c;
    int unknown_a0;
    int unknown_a4;
    int page;
    char unknown_0ac[0x288];
    int unknown_334;
    int unknown_338;
    Settings_000676A0 *settings;
    Item_00067730 *buffers[3];
    Info_00047080 info;
    Pair_00067B60 pairs[10];
    int childIds[3];
    void *list;
    char unknown_67c[0xc];
    Slot_00067860 slots[3];
    int unknown_6b8;
};

// Constructor of save/load menu node Object_00067980 (0x12af): copies or queries storage slot info, allocates the
// settings and item tables, initializes the active save slot page and child dialog, and configures the menu light.
Object_00067980::Object_00067980(Node *owner, int id, unsigned int flags, int mode, Info_00047080 *source)
    : Object_00012170(owner, id, flags)
{
    data_0022FCE0->func_000127C0(0x1b1, 0);
    unknown_a4 = mode;
    if (source) {
        info = *source;
    } else {
        data_001F97A8.func_00047080(&info);
    }

    unknown_334 = 1;
    unknown_338 = -1;
    list = 0;
    slots[0].used = 0;
    slots[1].used = 0;
    slots[2].used = 0;
    state = 0;
    unknown_a0 = 0;
    for (int i = 0; i < 3; i++) {
        buffers[i] = 0;
    }

    settings = new Settings_000676A0;
    func_000676A0();

    buffers[0] = new Item_00067730[settings->groups[0].count];
    if (buffers[0]) {
        memcpy(buffers[0], data_001FB948, sizeof(data_001FB948));
        switch (unknown_a4) {
        case 0:
            if (info.slots[8].unknown_08 == 1 || info.slots[8].unknown_0c > 0) {
                buffers[0][0].enabled = 1;
            }
            break;
        case 1:
            if (info.slots[8].unknown_0c > 0) {
                buffers[0][0].enabled = 1;
            }
            break;
        }
    }

    buffers[1] = new Item_00067730[settings->groups[1].count];
    settings->groups[0].index = 0;
    page = 1;
    settings->groups[1].index = 0;
    if (info.slots[data_001FBA68[0]].unknown_0c > 0) {
        unknown_6b8 = 0;
        func_00067A40(0);
    } else {
        unknown_6b8 = 1;
        func_00067860(1);
    }
    func_00067730(unknown_6b8);
    if (unknown_a4 == 1) {
        while (!buffers[1][settings->groups[page].index].enabled) {
            settings->groups[page].index++;
        }
    }

    for (int i = 0; i < 10; i++) {
        pairs[i].unknown_00 = 0;
        pairs[i].unknown_04 = 0xf;
    }
    pairs[4].unknown_00 = -1;
    pairs[5].unknown_00 = -1;
    for (int i = 0; i < 3; i++) {
        childIds[i] = 0;
    }
    func_000673D0(page, 1);

    Light_00046920 light;
    memset(&light, 0, sizeof(Light_00046920));
    light.direction.x = 0.0f;
    light.direction.y = 0.0f;
    light.direction.z = 1.0f;
    light.value_50 = 0;
    light.color_04 = 0xffffff;
    light.color_08 = 0;
    data_001F93C8.func_00046700(&light);
    data_001F93C8.func_00046740(&light);
    data_001F93C8.func_00046940(0);
    sortKey = 0x14;
}
