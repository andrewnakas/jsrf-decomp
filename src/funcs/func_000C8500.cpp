struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_0006DB80 {
    void func_0006DEB0(int key, int value);
};

extern Object_0006DB80 data_00251F78;

struct Object_000C1440 {
    int func_000C1450(int current, int target, int step);
};

// The object at data_00257CE8 (func_00157F10 is the engine's); it also answers func_000C1450.
struct Object_00157F10 : Object_000C1440 {
    int func_000C1630();
};

extern Object_00157F10 *data_00257CE8;

struct Vector3 {
    float x;
    float y;
    float z;
};

static inline void Copy(Vector3 *to, const Vector3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

// The player (object 0x2c): three slots at 0xfec, 1 while taken.
struct Player_000C7240 {
    char unknown_000[0xfec];
    int slots[3];
};

// Seventeen words; the constructor zeroes the first three and sets the kind of all six.
struct Block_000C8680 {
    int kind;
    int unknown_04[16];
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

// The second base (table 0x1CE1B8), two slots.
struct Object_000C60C0 {
    virtual void func_000C6090();
    virtual void func_000C60C0();
};

// The class whose tables are at 0x1CE1C8 (Node, 77 slots) and 0x1CE1C0 (Object_000C60C0 at +0x44); constructor
// func_000C8680, destructor func_000C7240, deleting destructor 0xC87B0.
struct Object_000C7910 : Node, Object_000C60C0 {
    virtual ~Object_000C7910();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C80_4(int argument);
    virtual void func_000C60C0();
    virtual void func_000C7910();
    virtual void func_000D47F0();
    virtual void func_000C7A70();
    virtual void func_000C7AB0();
    virtual void func_000C7B30();
    virtual void func_000C87D0();
    virtual void func_000C7B90();
    virtual void func_000C7BB0();
    virtual void func_000C7C70();
    virtual void func_000C8870();
    virtual void func_000C88E0();
    virtual void func_000C7CD0();
    virtual void func_000C7CF0();
    virtual void func_000C7D40();
    virtual void func_000C8980();
    virtual void func_000C89F0();
    virtual void func_000C7DB0();
    virtual void func_000C7DD0();
    virtual void func_000C7E20();
    virtual void func_000C8A90();
    virtual void func_000C7DB0_1();
    virtual void func_000C8B30();
    virtual void func_000C7CD0_1();
    virtual void func_000C7E90();
    virtual void func_000C8140();
    virtual void func_000C81C0();
    virtual void func_000C8240();
    virtual void func_000C8BD0();
    virtual void func_000C8C10();
    virtual void func_000C8300();
    virtual void func_000C8F30();
    virtual void func_000CAD70();
    virtual void func_000CAED0();
    virtual void func_000CB130();
    virtual void func_000CB1A0();
    virtual void func_000CB200();
    virtual void func_000CB250();
    virtual void func_000CB2A0();
    virtual void func_000CB360();
    virtual void func_000CB3B0();
    virtual void func_000CB410();
    virtual void func_000CB470();
    virtual void func_000CB4D0();
    virtual void func_000CB530();
    virtual void func_000CB590();
    virtual void func_000CB5F0();
    virtual void func_000CB650();
    virtual void func_000CB6B0();
    virtual void func_000CB720();
    virtual void func_000CB790();
    virtual void func_000CB800();
    virtual void func_000CB870();
    virtual void func_000CB950();
    virtual void func_000CB9C0();
    virtual void func_000CBA30();
    virtual void func_000CBAA0();
    virtual void func_000CBB30();
    virtual void func_000CBB70();
    virtual void func_000CBBD0();
    virtual void func_000CBC20();
    virtual void func_000CBC80();

    Vector3 position;
    char unknown_054[0xc];
    int value_60;
    int value_64;
    char unknown_068[0x28];
    unsigned int flags;
    char unknown_094[4];
    int sound;
    char unknown_09c[0x20];
    int state;
    char unknown_0c0[0x78];
    int value_138;
    int slot_13c;
    int value_140;
    char unknown_144[0x44];
    void *model_188;
    char unknown_18c[0x10];
    void *blocks_19c[3];
    char unknown_1a8[0x14];
    int value_1bc;
    char unknown_1c0[0x28];
    Vector3 point;
    float height;
    Block_000C8680 blocks[6];
    int value_390;
    int value_394;
    void *mesh_398;
    void *items;
    char unknown_3a0[0x18];
    int effect_3b8;
    int value_3bc;
    int value_3c0;

    int func_000C8500();
};

// Takes a free slot of the player's three (object 0x2c) when func_000C1630 allows: marks it, keeps its index at
// 0x13c, sets flag 0x4000000 (clearing 0x3208046), state 0x17, 0x1bc = 0x14, 0x140 = 10, clears 0x60, 0x64 and
// 0x138, hands the sound at 0x98 to data_00251F78 (func_0006DEB0), sets kind 0x41b on the second block and puts the
// point at 0x1e8 at the position raised by the height at 0x1f4. True when it took one.
int Object_000C7910::func_000C8500()
{
    Player_000C7240 *player = (Player_000C7240 *)data_0022FCE0->func_000128C0(0x2c);
    if (player && data_00257CE8->func_000C1630()) {
        for (unsigned int i = 0; i < 3; i++) {
            if (!player->slots[i]) {
                player->slots[i] = 1;
                flags = (flags & ~0x3208046) | 0x4000000;
                state = 0x17;
                value_1bc = 0x14;
                value_138 = 0;
                slot_13c = i;
                value_140 = 10;
                value_64 = 0;
                value_60 = 0;
                data_00251F78.func_0006DEB0(sound, 0);
                blocks[1].kind |= 0x41b;
                point.x = position.x;
                point.y = position.y;
                point.z = position.z;
                // FAKEMATCH: the two volatile reads keep retail's order and reload: retail loads height first and
                // adds point.y back from the copy just stored (fld [esi+0x1f4] at 0xC85B5, fadd [esi+0x1ec] at
                // 0xC85D2); the plain sum adds the forwarded position.y instead, and either read alone moves the load.
                point.y = *(volatile float *)&point.y + *(volatile float *)&height;
                return 1;
            }
        }
    }
    return 0;
}
