/* sym: ??0Object_00074D60@@QAE@PAUNode@@HI@Z = 0x00075A30 */
/* sym: ??1Object_00074D60@@UAE@XZ = 0x00074D60 */
/* sym: ??0Object_00012170@@QAE@PAUNode@@HI@Z = 0x00012170 */
/* sym: ??1Object_00012170@@UAE@XZ = 0x000121D0 */
/* sym: ?func_00011C90@Object_00074D60@@UAEXXZ = 0x00074DE0 */
/* sym: ?func_00011C90_4@Object_00074D60@@UAEXXZ = 0x00075D00 */
/* sym: ?func_00011C80_2@Object_00074D60@@UAEXH@Z = 0x00077730 */
/* sym: ?func_00011C90_8@Object_00074D60@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_4@Object_00074D60@@UAEXH@Z = 0x000B3DE0 */
extern "C" void *memset(void *to, int value, unsigned int size);
extern "C" void *memcpy(void *to, const void *from, unsigned int size);

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void func_000127C0(int index, unsigned int value);
    int func_000127E0(int index);
};

extern Game *data_0022FCE0;

void *func_00025700(unsigned int index, int first, int second, int third);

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
    void func_00046920(Light_00046920 *light);
    void func_00046940(int enable);
};

extern Object_00046670 data_001F93C8;

struct PageRow_00075A30 {
    int unknown_00;
    int count;
    int selected;
    int unknown_0c;
};

extern PageRow_00075A30 data_0020CFC0[];
extern int data_0020D0D0[0x18];

struct Entry_00075490 {
    int index;
    int unknown_04;
    int unlocked;
    int state;
};

struct SlotState_00075A30 {
    int a;
    int b;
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

struct Object_00074D60 : Object_00012170 {
    Object_00074D60(Node *owner, int id, unsigned int flags);
    virtual ~Object_00074D60();
    virtual void func_00011C90();
    virtual void func_00011C90_4();
    virtual void func_00011C80_2(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C80_4(int argument);

    int unknown_98;
    int mode_9c;
    int page;
    int unknown_a4;
    char unknown_a8[8];
    PageRow_00075A30 *pages;
    void *buffers[17];
    void *resource_f8;
    SlotState_00075A30 slots[10];
    int extra_14c[11];
    int count_178;

    void func_00075490();
    void func_00075560();
    void func_00075640();
    void func_000756E0();
    void func_00074F10(int page, int show);
};

// Initialises the pause/options menu node: clears game value 0x1a2, allocates and fills its page entry tables,
// restores the initial page and selection from game values 0x1a3/0x1a4, opens the page, and sets the default light.
Object_00074D60::Object_00074D60(Node *owner, int id, unsigned int flags) : Object_00012170(owner, id, flags)
{
    unknown_a4 = 1;
    unknown_98 = 0;
    data_0022FCE0->func_000127C0(0x1a2, 0);
    mode_9c = data_0022FCE0->func_000127E0(0x1a9);
    if (data_0022FCE0->func_000127E0(0x1a9) == 0) {
        resource_f8 = func_00025700(0xf, 0, 3, 6);
    } else {
        resource_f8 = func_00025700(0x12, 0, 4, 0);
    }
    pages = data_0020CFC0;
    memset(buffers, 0, sizeof(buffers));
    buffers[0] = new int[0x18];
    memcpy(buffers[0], data_0020D0D0, 0x60);
    buffers[3] = new Entry_00075490[13];
    func_00075490();
    buffers[13] = new Entry_00075490[3];
    func_00075560();
    count_178 = 30;
    pages[5].count = 30;
    buffers[5] = new Entry_00075490[count_178];
    func_00075640();
    buffers[6] = new Entry_00075490[4];
    buffers[8] = new Entry_00075490[13];
    buffers[9] = new Entry_00075490[13];
    buffers[10] = new Entry_00075490[6];
    buffers[11] = new Entry_00075490[7];
    func_000756E0();
    page = data_0022FCE0->func_000127E0(0x1a3);
    pages[page].selected = data_0022FCE0->func_000127E0(0x1a4);
    for (int i = 0; i < 10; i++) {
        slots[i].a = 0;
        slots[i].b = 15;
    }
    slots[4].a = -1;
    slots[5].a = -1;
    for (int i = 0; i < 11; i++) {
        extra_14c[i] = 0;
    }
    func_00074F10(page, 1);

    Light_00046920 light;
    data_001F93C8.func_00046920(&light);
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
