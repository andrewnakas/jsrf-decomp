/* sym: ??0Object_00071040@@QAE@PAUNode@@HIH@Z = 0x00070E30 */
/* sym: ??1Object_00071040@@UAE@XZ = 0x00071040 */
/* sym: ??0Object_00012170@@QAE@PAUNode@@HI@Z = 0x00012170 */
/* sym: ??1Object_00012170@@UAE@XZ = 0x000121D0 */
/* sym: ?func_00011C90@Object_00071040@@UAEXXZ = 0x00071CB0 */
/* sym: ?func_00011C80@Object_00071040@@UAEXH@Z = 0x00071100 */
extern "C" void *memset(void *destination, int value, unsigned int size);
extern "C" void *memcpy(void *destination, const void *source, unsigned int size);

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
    void func_00046700(const Light_00046920 *light);
    void func_00046740(Light_00046920 *light);
    void func_00046940(int enable);
};

extern Object_00046670 data_001F93C8;

void *func_00025700(unsigned int index, int first, int second, int third);

struct Entry_00070420 {
    unsigned int kind;
    unsigned int id;
    int ready;
    char unknown_0c[0x1c];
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

struct Object_00071040 : Object_00012170 {
    Object_00071040(Node *owner, int id, unsigned int flags, int value);
    virtual ~Object_00071040();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);

    int state;
    int unknown_09c;
    int array_0a0[4];
    int array_0b0[4];
    int array_0c0[4];
    int array_0d0[4];
    char unknown_0e0[0x8];
    Entry_00070420 entries[3][8];
    void *resource_4a8;
    void *resource_4ac;
    void *resource_4b0;
    char unknown_4b4[0x14];
    int unknown_4c8;
    char unknown_4cc[0x8];
    float unknown_4d4;
    int unknown_4d8;
    unsigned char colors[4];
    int unknown_4e0;
    int array_4e4[4];
    int readyCount;
    char unknown_4f8[0x28];

    void func_00070420();
};

Object_00071040::Object_00071040(Node *owner, int id, unsigned int flags, int value)
    : Object_00012170(owner, id, flags)
{
    Light_00046920 light;
    memset(&light, 0, sizeof(light));
    state = 0;
    sortKey = 0x14;
    light.direction.x = 0.0f;
    light.direction.y = 0.0f;
    light.direction.z = 1.0f;
    light.value_50 = 0;
    light.color_04 = 0xffffff;
    light.color_08 = 0;
    data_001F93C8.func_00046700(&light);
    data_001F93C8.func_00046740(&light);
    data_001F93C8.func_00046940(0);

    for (int i = 0; i < 4; i++) {
        array_0a0[i] = 0;
        array_4e4[i] = 0;
        array_0b0[i] = -1;
        array_0c0[i] = -1;
        array_0d0[i] = -1;
    }

    memcpy(entries, func_00025700(0x12, 1, 4, 0), sizeof(entries));
    resource_4a8 = func_00025700(0x12, 1, 4, 1);
    resource_4ac = func_00025700(0x12, 1, 4, 2);
    resource_4b0 = func_00025700(0x12, 1, 4, 3);
    func_00070420();

    readyCount = 0;
    for (int j = 0; j < 3; j++) {
        for (int k = 0; k < 8; k++) {
            if (entries[j][k].ready) {
                readyCount++;
            }
        }
    }

    unknown_4c8 = 0;
    unknown_4d8 = 0;
    colors[0] = colors[1] = colors[2] = colors[3] = 0x64;
    unknown_4d4 = 1.0f;
}
