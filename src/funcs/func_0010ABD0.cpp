/* sym: ??0Object_0010AF00@@QAE@PAUNode@@HIH@Z = 0x0010ABD0 */
/* sym: ??1Object_0010AF00@@UAE@XZ = 0x0010AF00 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ?func_00011C90@Object_0010AF00@@UAEXXZ = 0x0010AF10 */
/* sym: ?func_00011C80@Object_0010AF00@@UAEXH@Z = 0x0010B430 */
/* sym: ?func_00011C90_2@Object_0010AF00@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_4@Object_0010AF00@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_6@Object_0010AF00@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_8@Object_0010AF00@@UAEXXZ = 0x000AECC0 */
extern "C" void *memset(void *destination, int value, unsigned int size);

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

struct Model_0010ABD0 {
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

struct Entry_0010ABD0 {
    char unknown_00[0x14];
    int kind;
    int team;
    char unknown_1c[0xc];
};

// A direct child of Node (table 0x1D20E0, destructor func_0010AF00).
struct Object_0010AF00 : Node {
    Object_0010AF00(Node *parent, int id, unsigned int mask, int ownerId);
    virtual ~Object_0010AF00();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_4();
    virtual void func_00011C90_6();
    virtual void func_00011C90_8();

    int unknown_040;
    Entry_0010ABD0 entries[4];
    Model_0010ABD0 *firstModel;
    Model_0010ABD0 *secondModel;
    Vector3 position;
    int value_0f8;
    int unknown_0fc;
    int ownerId;
    int unknown_104;
    int unknown_108;
    int value_10c;
    int value_110;
    unsigned int mode;
    int unknown_118;
    float value_11c;
    int value_120;
};

// Initialises the four multiplayer HUD entries (player kinds and teams by game mode 0x1ba) and loads models 0x8f and
// 0xef from bank 0xa.
Object_0010AF00::Object_0010AF00(Node *parent, int id, unsigned int mask, int ownerId)
    : Node(parent, id, mask)
{
    this->ownerId = ownerId;
    memset(entries, 0, sizeof entries);
    firstModel = 0;
    position.x = -32.0f;
    position.y = 24.0f;
    position.z = 1220.0f;
    value_10c = data_0022FCE0->func_000127E0(0x1b6);
    value_110 = data_0022FCE0->func_000127E0(0x1b8);
    mode = data_0022FCE0->func_000127E0(0x1ba);
    if (mode >= 5 && mode <= 6) {
        int human = 0;
        unsigned int cpu = 0;
        for (int i = 0; i < 4; i++) {
            if (data_0022FCE0->func_000127E0(i + 0xd) >= 0) {
                switch (human) {
                case 1:
                    entries[i].kind = 2;
                    break;
                case 2:
                    entries[i].kind = 3;
                    break;
                case 3:
                    entries[i].kind = 4;
                    break;
                default:
                    entries[i].kind = 1;
                    break;
                }
                human++;
            } else {
                if (mode == 5 && cpu > 0) {
                    entries[i].kind = 0;
                } else {
                    switch (cpu) {
                    case 0:
                        entries[i].kind = 5;
                        break;
                    case 1:
                        entries[i].kind = 6;
                        break;
                    }
                }
                cpu++;
            }
        }
    } else {
        for (int i = 0; i < 4; i++) {
            switch ((unsigned int)data_0022FCE0->func_000127E0(i + 0x1bc)) {
            case 0xffffffff:
                entries[i].kind = 0;
                break;
            case 0:
                entries[i].kind = 5;
                break;
            case 1:
                entries[i].kind = 1;
                break;
            case 2:
                entries[i].kind = 2;
                break;
            case 3:
                entries[i].kind = 3;
                break;
            case 4:
                entries[i].kind = 4;
                break;
            }
        }
    }
    switch (mode) {
    case 0:
    case 5:
        entries[0].team = 0;
        entries[1].team = 0;
        entries[2].team = 0;
        entries[3].team = 0;
        break;
    case 1:
    case 6:
        entries[0].team = 1;
        entries[1].team = 1;
        entries[3].team = 2;
        entries[2].team = 2;
        break;
    case 2:
        entries[0].team = 1;
        entries[1].team = 2;
        entries[2].team = 1;
        entries[3].team = 2;
        break;
    case 3:
        entries[0].team = 1;
        entries[1].team = 2;
        entries[3].team = 1;
        entries[2].team = 2;
        break;
    }
    firstModel = (Model_0010ABD0 *)func_00025700(0xa, 0, 1, 0x8f);
    if (firstModel) {
        firstModel->flags &= ~1;
        firstModel->flags |= 1;
        firstModel->flags &= ~8;
    }
    secondModel = (Model_0010ABD0 *)func_00025700(0xa, 0, 1, 0xef);
    if (secondModel) {
        secondModel->flags &= ~1;
        secondModel->flags |= 1;
    }
    value_0f8 = 0;
    value_11c = -1.0f;
    value_120 = -1;
}
