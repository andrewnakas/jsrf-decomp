/* sym: ??0Object_0010BA40@@QAE@PAUNode@@HIH@Z = 0x0010B740 */
/* sym: ??1Object_0010BA40@@UAE@XZ = 0x0010BA40 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ?func_00011C90@Object_0010BA40@@UAEXXZ = 0x0010BA50 */
/* sym: ?func_00011C80@Object_0010BA40@@UAEXH@Z = 0x0010BF90 */
/* sym: ?func_00011C90_2@Object_0010BA40@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_4@Object_0010BA40@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_6@Object_0010BA40@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_8@Object_0010BA40@@UAEXXZ = 0x000AECC0 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    int func_000127E0(int index);
};

extern Game *data_0022FCE0;

void *func_00025700(unsigned int index, int first, int second, int third);

struct Model_0010B740 {
    char unknown_00[0x24];
    unsigned int flags;
};

struct Node {
    Node(Node *parent, int id, unsigned int mask);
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
};

// A direct child of Node (table 0x1D2120, destructor func_0010BA40).
struct Object_0010BA40 : Node {
    Object_0010BA40(Node *parent, int id, unsigned int mask, int ownerId);
    virtual ~Object_0010BA40();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_4();
    virtual void func_00011C90_6();
    virtual void func_00011C90_8();

    int unknown_040;
    int arr_44[4];
    int arr_54[4];
    int arr_64[4];
    int arr_74[4];
    int arr_84[4];
    int arr_94[4];
    Model_0010B740 *model;
    int unknown_0a8;
    Vector3 position;
    int unknown_0b8;
    int kinds[4];
    int teams[4];
    int arr_dc[4];
    int arr_ec[4];
    int unknown_0fc;
    int ownerId;
    int unknown_104;
    int value_108;
    int value_10c;
    int value_110;
    unsigned int mode;
};

// Initialises the multiplayer HUD arrays (teams and player kinds by game mode 0x1ba) and loads model 0x8f from bank
// 0xa with flag 1 set and flag 8 cleared.
Object_0010BA40::Object_0010BA40(Node *parent, int id, unsigned int mask, int ownerId)
    : Node(parent, id, mask)
{
    this->ownerId = ownerId;
    for (int i = 0; i < 4; i++) {
        arr_44[i] = 0;
        arr_54[i] = 0;
        arr_64[i] = 0;
        arr_74[i] = 0;
        arr_84[i] = 0;
        arr_94[i] = 0;
        arr_dc[i] = 0;
        kinds[i] = 0;
        teams[i] = 0;
        arr_ec[i] = 0;
    }
    model = 0;
    position.x = -32.0f;
    position.y = 24.0f;
    position.z = 1220.0f;
    value_10c = data_0022FCE0->func_000127E0(0x1b6);
    value_110 = data_0022FCE0->func_000127E0(0x1b8);
    mode = data_0022FCE0->func_000127E0(0x1ba);
    switch (mode) {
    case 0:
    case 5:
        teams[0] = 0;
        teams[1] = 0;
        teams[2] = 0;
        teams[3] = 0;
        break;
    case 1:
        teams[0] = 1;
        teams[1] = 1;
        teams[3] = 2;
        teams[2] = 2;
        break;
    case 2:
        teams[0] = 1;
        teams[1] = 2;
        teams[2] = 1;
        teams[3] = 2;
        break;
    case 3:
        teams[0] = 1;
        teams[1] = 2;
        teams[3] = 1;
        teams[2] = 2;
        break;
    }
    switch (mode) {
    case 5:
    case 6: {
        int human = 0;
        unsigned int cpu = 0;
        for (int i = 0; i < 4; i++) {
            if (data_0022FCE0->func_000127E0(i + 0xd) >= 0) {
                switch (human) {
                case 1:
                    kinds[i] = 2;
                    break;
                case 2:
                    kinds[i] = 3;
                    break;
                case 3:
                    kinds[i] = 4;
                    break;
                default:
                    kinds[i] = 1;
                    break;
                }
                human++;
            } else {
                if (mode == 5 && cpu > 0) {
                    kinds[i] = 0;
                } else {
                    kinds[i] = 5;
                }
                cpu++;
            }
        }
        break;
    }
    default:
        for (int i = 0; i < 4; i++) {
            switch ((unsigned int)data_0022FCE0->func_000127E0(i + 0x1bc)) {
            case 0xffffffff:
                kinds[i] = 0;
                break;
            case 0:
                kinds[i] = 5;
                break;
            case 1:
                kinds[i] = 1;
                break;
            case 2:
                kinds[i] = 2;
                break;
            case 3:
                kinds[i] = 3;
                break;
            case 4:
                kinds[i] = 4;
                break;
            }
        }
        break;
    }
    model = (Model_0010B740 *)func_00025700(0xa, 0, 1, 0x8f);
    if (model) {
        model->flags &= ~1;
        model->flags |= 1;
        model->flags &= ~8;
    }
    value_108 = 0;
}
