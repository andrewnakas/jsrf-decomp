/* sym: ??0Object_0010C2B0@@QAE@PAUNode@@HIH@Z = 0x0010C2B0 */
/* sym: ??1Object_0010C2B0@@UAE@XZ = 0x0010C5B0 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ?func_00011C90@Object_0010C2B0@@UAEXXZ = 0x0010C610 */
/* sym: ?func_00011C80@Object_0010C2B0@@UAEXH@Z = 0x0010CA60 */
/* sym: ?func_00011C90_2@Object_0010C2B0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_4@Object_0010C2B0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_6@Object_0010C2B0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_8@Object_0010C2B0@@UAEXXZ = 0x000AECC0 */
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

struct Object_0006E130 {
    int func_0006E130(int texture);
};

extern Object_0006E130 data_00252790;

struct Interface_0010C2B0 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
};

struct Interface_00251D74 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5();
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8();
    virtual long __stdcall slot9(int first, int second, Interface_0010C2B0 **result);
};

extern Interface_00251D74 *data_00251D74;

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

struct Entry_0010C2B0 {
    char unknown_00[0xf8];
    int kind;
    int team;
    int unknown_100;
};

// A direct child of Node (table 0x1D22E0, destructor func_0010C5B0).
struct Object_0010C2B0 : Node {
    Object_0010C2B0(Node *parent, int id, unsigned int mask, int ownerId);
    virtual ~Object_0010C2B0();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_4();
    virtual void func_00011C90_6();
    virtual void func_00011C90_8();

    int unknown_040;
    Interface_0010C2B0 *resource;
    int unknown_048;
    Entry_0010C2B0 entries[4];
    int texture;
    int unknown_460;
    int value_464;
    int value_468;
    int value_46c;
    int value_470;
    int value_474;
    unsigned int mode;
    int unknown_47c;
    Vector3 position;
    int ownerId;
};

// Initialises the four multiplayer HUD entries (teams and player kinds by game mode 0x1ba), allocates resource 8
// from data_00251D74, and takes texture (0xa, 0, 0, 0).
Object_0010C2B0::Object_0010C2B0(Node *parent, int id, unsigned int mask, int ownerId)
    : Node(parent, id, mask)
{
    this->ownerId = ownerId;
    resource = 0;
    value_468 = 0;
    value_464 = 0;
    position.x = -32.0f;
    position.y = 24.0f;
    position.z = 1220.0f;
    memset(entries, 0, sizeof entries);
    value_470 = data_0022FCE0->func_000127E0(0x1b6);
    value_474 = data_0022FCE0->func_000127E0(0x1b8);
    mode = data_0022FCE0->func_000127E0(0x1ba);
    switch (mode) {
    case 0:
    case 5:
        entries[0].team = 0;
        entries[1].team = 0;
        entries[2].team = 0;
        entries[3].team = 0;
        break;
    case 1:
        entries[0].team = 1;
        entries[1].team = 1;
        entries[2].team = 2;
        entries[3].team = 2;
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
        entries[2].team = 2;
        entries[3].team = 1;
        break;
    case 4:
        entries[0].team = 1;
        entries[1].team = 2;
        entries[2].team = 2;
        entries[3].team = 2;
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
                    entries[i].kind = 5;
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
        break;
    }
    data_00251D74->slot9(8, 0, &resource);
    texture = data_00252790.func_0006E130((int)func_00025700(0xa, 0, 0, 0));
    value_46c = 0;
}
