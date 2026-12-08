/* sym: ??0Object_00073AD0@@QAE@PAUNode@@HIHI@Z = 0x00073500 */
/* const: 0x40000 */
/* sym: ??1Object_00073AD0@@UAE@XZ = 0x00073AD0 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ?func_00011C90@Object_00073AD0@@UAEXXZ = 0x00073C20 */
/* sym: ?func_00011C90_2@Object_00073AD0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_1@Object_00073AD0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C90_4@Object_00073AD0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_2@Object_00073AD0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ??0Object_000F7990@@QAE@PAUNode@@HIHMH@Z = 0x000F7990 */
/* sym: ??0Object_00110830@@QAE@PAUNode@@HIHHHPAH@Z = 0x00110710 */
/* sym: ??0Object_0010E8F0@@QAE@PAUNode@@HIIHHHH@Z = 0x0010E8F0 */
struct Target_0010F4B0;
void func_0010F4B0(Target_0010F4B0 *target, int value);
void func_00118870(int value);
int func_000F7BE0(unsigned int stage);

struct InfoData_00073500 {
    int kind;
};

struct Info_0004D460 {
    char unknown_000[0x114];
    InfoData_00073500 *data;
};

void func_0004EA50(Info_0004D460 *info);

struct Game {
    int func_000127E0(int index);
    void *func_000128C0(int id);
    int func_000128E0(int first, int second);
};

extern Game *data_0022FCE0;

extern unsigned int data_0021C638[][13];
extern unsigned int data_0021C770[][13];
extern unsigned int data_0021C8A8[][6];
extern unsigned int data_0021C938[][7];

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

struct Object_000F7990 {
    Object_000F7990(Node *owner, int id, unsigned int flags, int a, float b, int c);
    char unknown_000[0x130];
};

struct Object_00110830 {
    Object_00110830(Node *owner, int id, unsigned int flags, int a, int b, int c, int *d);
    char unknown_000[0x164];
};

struct Object_0010E8F0 {
    Object_0010E8F0(Node *owner, int id, unsigned int flags, unsigned int a, int b, int c, int d, int e);
    char unknown_000[0x174];
};

struct Object_0004ABA0 {
    char unknown_0000[0x104c];
    unsigned int stage;
};

struct PlayerData_00073500 {
    char unknown_000[0xf98];
    int val_f98;
    int unknown_f9c;
    int val_fa0;
    int unknown_fa4;
    unsigned int val_fa8;
    char unknown_fac[8];
    int val_fb4;
    int unknown_fb8;
    int val_fbc;
    int unknown_fc0;
    int val_fc4;
    char unknown_fc8[8];
    unsigned int val_fd0;
};

struct Holder_00073500 {
    char unknown_00[0x24];
    PlayerData_00073500 *player;
};

struct Owner_00073500 {
    char unknown_0000[0x16b8];
    int holderId;
    int val_16bc;
    int val_16c0;
};

// The node class whose table is at 0x1CCB68 (destructor 0x73AD0).
struct Object_00073AD0 : Node {
    Object_00073AD0(Node *parent, int id, unsigned int mask, int ownerId, unsigned int modeArg);
    virtual ~Object_00073AD0();
    virtual void func_00011C90();
    virtual void func_00011C90_2();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C80_2(int argument);

    int func_000732D0(int kind, int extra);
    int func_000733F0();
    void func_00073440();

    unsigned int state;
    unsigned int mode;
    unsigned int initialMode;
    int unknown_50;
    int unknown_54;
    int unknown_58;
    unsigned int unknown_5c;
    int unknown_60;
    int unknown_64;
    int unknown_68;
    int unknown_6c;
    unsigned int unknown_70;
    unsigned int unknown_74;
    unsigned int unknown_78;
    int unknown_7c;
    int unknown_80;
    unsigned int stage;
    int unknown_88;
    int kind;
    int unknown_90;
    int unknown_94;
    int unknown_98;
    int unknown_9c;
    int unknown_a0;
    int unknown_a4;
    int children[2];
    int unknown_b0;
    unsigned int unknown_b4;
    int owner;
};

// Initializes result/rank fields from the owner's player data, evaluates rank tables for kinds 9..12 or checks
// func_000732D0 for kinds 4..5, and spawns the child UI nodes.
Object_00073AD0::Object_00073AD0(Node *parent, int id, unsigned int mask, int ownerId, unsigned int modeArg)
    : Node(parent, id, mask)
{
    Info_0004D460 info;
    owner = ownerId;
    mode = modeArg;
    initialMode = modeArg;
    func_0004EA50(&info);
    kind = info.data ? info.data->kind : 0;
    unknown_88 = func_000733F0();
    int extra = 0;
    Owner_00073500 *obj = (Owner_00073500 *)data_0022FCE0->func_000128C0(owner);
    Holder_00073500 *holder = 0;
    PlayerData_00073500 *player = 0;
    if (obj && (holder = (Holder_00073500 *)data_0022FCE0->func_000128C0(obj->holderId)) != 0 &&
        (player = holder->player) != 0) {
        unknown_5c = player->val_fd0;
        unknown_70 = player->val_fa8;
        unknown_60 = player->val_f98;
        unknown_6c = player->val_fa0;
        unknown_68 = (player->val_fb4 != -1) ? 0x12c : 0;
        unknown_a0 = obj->val_16bc;
        unknown_a4 = obj->val_16c0;
        unknown_7c = player->val_fc4;
        extra = player->val_fbc;
    } else {
        unknown_5c = 0;
        unknown_70 = 0xa28;
        unknown_60 = 0x4d8;
        unknown_6c = 0x514;
        unknown_68 = 0x12c;
        unknown_a0 = 0;
        unknown_a4 = -1;
    }
    unknown_64 = unknown_5c * 10;
    state = 0;
    unknown_90 = 0;
    unknown_94 = 0;
    unknown_b4 = unknown_70;
    unknown_74 = 0;
    unknown_78 = 0;
    switch (kind) {
    case 9: {
        for (int i = 0; i < 6; i++) {
            if (unknown_5c <= data_0021C638[i][unknown_88]) {
                unknown_78 = i + 1;
            }
        }
        if (unknown_78 > 5) {
            unknown_78 = 5;
        }
        func_00073440();
        break;
    }
    case 10: {
        for (int i = 0; i < 6; i++) {
            if (unknown_70 >= data_0021C770[i][unknown_88]) {
                unknown_74 = i;
            }
        }
        func_00073440();
        break;
    }
    case 11: {
        for (int i = 0; i < 6; i++) {
            if (unknown_5c <= data_0021C8A8[i][unknown_88]) {
                unknown_78 = i + 1;
            }
        }
        if (unknown_78 > 5) {
            unknown_78 = 5;
        }
        func_00073440();
        break;
    }
    case 12: {
        for (int i = 0; i < 6; i++) {
            if (unknown_5c <= data_0021C938[i][unknown_88]) {
                unknown_78 = i + 1;
            }
        }
        if (unknown_78 > 5) {
            unknown_78 = 5;
        }
        func_00073440();
        break;
    }
    case 4:
    case 5:
        if (!(mode & 0x600)) {
            if (func_000732D0(kind, extra)) {
                mode &= ~0x340140c0;
                mode |= 0x20;
            }
        }
        break;
    }
    if (unknown_5c == 0 && (initialMode & 0x8000)) {
        mode &= ~0x01000000;
    }
    if ((mode & 0x40000000) && data_0022FCE0->func_000127E0(0xc) == 1 && !data_0022FCE0->func_000128C0(0x1164)) {
        new Object_000F7990(this, 0x1164, 0x100, 0, 4.0f, 0);
    }
    if (mode & 0x40000) {
        new Object_00110830(this, -1, 0x100, 2, unknown_b4, 1, &unknown_54);
    }
    unknown_9c = data_0022FCE0->func_000128E0(0x1208, 0x1288);
    if (!(mode & 0x1000)) {
        int flag = 0;
        if (mode & 0x800) {
            flag = 0x80000000;
        }
        new Object_0010E8F0(this, unknown_9c, 0x300, unknown_5c, 4, unknown_5c / 100, owner, flag);
    } else {
        new Object_0010E8F0(this, unknown_9c, 0x300, unknown_5c, 6, unknown_5c / 100, owner, 0);
    }
    func_0010F4B0((Target_0010F4B0 *)data_0022FCE0->func_000128C0(unknown_9c), 1);
    func_00118870(1);
    for (int i = 0; i < 2; i++) {
        children[i] = 0;
    }
    unknown_80 = 0;
    Object_0004ABA0 *obj9 = (Object_0004ABA0 *)data_0022FCE0->func_000128C0(9);
    if (obj9) {
        unknown_80 = func_000F7BE0(obj9->stage);
    }
}
