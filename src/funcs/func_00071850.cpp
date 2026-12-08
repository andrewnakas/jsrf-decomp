/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ??0Object_00070BD0@@QAE@PAUNode@@HIHHHHPBUVector3@@PBH1PBUBlock_00070BD0@@MI@Z = 0x000709A0 */
/* sym: ??1Object_00070BD0@@UAE@XZ = 0x00070BD0 */
/* sym: ?func_00011C90@Object_00070BD0@@UAEXXZ = 0x00070BE0 */
/* sym: ?func_00011C80@Object_00070BD0@@UAEXH@Z = 0x00070C90 */
/* sym: ?func_00011C90_2@Object_00070BD0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_1@Object_00070BD0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C90_4@Object_00070BD0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_2@Object_00070BD0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C90_6@Object_00070BD0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_3@Object_00070BD0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C90_8@Object_00070BD0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_4@Object_00070BD0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ??0Object_001197F0@@QAE@PAUNode@@HIHHH@Z = 0x001196A0 */
/* sym: ??0Object_0011A020@@QAE@PAUNode@@HIHH@Z = 0x00119F70 */
struct Game {
    int func_000127E0(int index);
    int func_000128E0(int first, int last);
};

extern Game *data_0022FCE0;
extern int data_0020CE10[4];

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
    virtual long __stdcall slot9(int count, int flags, void **out);
};

extern Interface_00251D74 *data_00251D74;

struct Vector3 {
    float x;
    float y;
    float z;
};

extern Vector3 data_00220A58;

void *func_00025700(unsigned int index, int first, int second, int third);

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

struct Block_00070BD0 {
    float values[6];
};

struct Model_00070C90 {
    char unknown_00[0x24];
    unsigned int flags;
};

struct Object_00070BD0 : Node {
    virtual ~Object_00070BD0();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C80_2(int argument);
    virtual void func_00011C90_6();
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C80_4(int argument);

    Object_00070BD0(Node *owner, int id, unsigned int flags, int type, int bank, int model, int motion,
                    const Vector3 *position, const int *angles, const Vector3 *scale, const Block_00070BD0 *block,
                    float unknown_84, unsigned int unknown_44);

    __forceinline Object_00070BD0(Node *owner, int id, unsigned int flags, int type, int bank, int model, int motion)
        : Node(owner, id, flags)
    {
        unknown_44 = 0;
        unknown_88 = type;
        unknown_8c = bank;
        unknown_90 = model;
        unknown_94 = motion;
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        angles[0] = 0;
        angles[1] = 0;
        angles[2] = 0;
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        hasB0 = 0;
        unknown_84 = 0.0f;
        this->model = 0;
        this->motion = 0;
        unknown_a4 = 0;
        time = 0.0f;
        unknown_48 = 0;
        unknown_4c.x = data_00220A58.x;
        unknown_4c.y = data_00220A58.y;
        unknown_4c.z = data_00220A58.z;
        phase = 0;
        unknown_ac = 0;
        this->model = (Model_00070C90 *)func_00025700(0x12, bank, 2, model);
        if (unknown_44 & 0x80000000) {
            this->model->flags &= ~1;
            this->model->flags |= 1;
        }
    }

    unsigned int unknown_44;
    int unknown_48;
    Vector3 unknown_4c;
    int unknown_58;
    int unknown_5c;
    Vector3 position;
    int angles[3];
    Vector3 scale;
    float unknown_84;
    int unknown_88;
    int unknown_8c;
    int unknown_90;
    int unknown_94;
    Model_00070C90 *model;
    void *motion;
    float time;
    int unknown_a4;
    int phase;
    int unknown_ac;
    Block_00070BD0 unknown_b0;
    int hasB0;
};

struct Object_001197F0 : Node {
    Object_001197F0(Node *owner, int id, unsigned int flags, int player, int slot, int active);
    char unknown_44[0x54];
};

struct Object_0011A020 : Node {
    Object_0011A020(Node *owner, int id, unsigned int flags, int player, int childId);
    char unknown_44[0x24];
};

struct Slot_00071850 {
    unsigned int id;
    int unknown_04;
    int enabled;
    int owner;
    char unknown_10[0x10];
    int unknown_20;
    int unknown_24;
};

struct Object_00070850 : Node {
    char unknown_044[0x58];
    int count_9c;
    int arr_a0[4];
    int firsts[4];
    int seconds[4];
    int ownerSlots[4];
    char unknown_0e0[4];
    int activeOwner;
    Slot_00071850 slots[24];
    Vector3 *positions;
    char unknown_4ac[8];
    void *resources[5];
    int resourcesLoaded;
    char unknown_4cc[0x18];
    int childIds[4];
    char unknown_4f4[0xc];
    int active[4];
    int flags_510[4];

    int func_00071680(int id, int owner);
    void func_00071850();
};

// Initializes character-select slots, active players, 3D portrait/background Object_00070BD0 nodes, per-player
// Object_001197F0 / Object_0011A020 child nodes, and 5 UI sprite resources.
void Object_00070850::func_00071850()
{
    count_9c = data_0022FCE0->func_000127E0(0x1b8);
    for (int i = 0; i < 4; i++) {
        ownerSlots[i] = -1;
        arr_a0[i] = 0;
        firsts[i] = -1;
        seconds[i] = -1;
    }
    for (int i = 0; i < 24; i++) {
        slots[i].owner = -1;
        slots[i].unknown_20 = 0;
    }
    for (unsigned int i = 0; i < 4; i++) {
        unsigned int val = data_0022FCE0->func_000127E0(data_0020CE10[i]);
        active[i] = (val > 0 && val < 5) ? 1 : 0;
        flags_510[i] = 0;
    }
    if (!flags_510[0] && !flags_510[1] && !flags_510[2] && !flags_510[3]) {
        activeOwner = -1;
    } else {
        activeOwner = 0;
        while (!active[activeOwner]) {
            activeOwner++;
        }
    }
    int slotIdx = 0;
    for (unsigned int i = 0; i < 4; i++) {
        if (ownerSlots[i] == -1 && active[i]) {
            ownerSlots[i] = func_00071680(slotIdx, i);
            slotIdx++;
        }
    }
    Vector3 scale;
    scale.x = 0.4666f;
    scale.y = 0.4666f;
    scale.z = 0.4666f;
    for (unsigned int i = 0; i < 24; i++) {
        if (slots[i].enabled) {
            Block_00070BD0 block;
            block.values[0] = 1.0f;
            block.values[1] = 0.0f;
            block.values[2] = (float)(slots[i].id % 11) * (45.0f / 512.0f);
            block.values[3] = 0.0f;
            block.values[4] = 1.0f;
            block.values[5] = (float)(slots[i].id / 11) * (45.0f / 512.0f);
            new Object_00070BD0(this, -1, 0x100, 3, 1, 2, -1, &positions[i], 0, &scale, &block, 0.0f, 0);
        }
    }
    for (unsigned int i = 0; i < 4; i++) {
        childIds[i] = data_0022FCE0->func_000128E0(0x128b, 0x12ab);
        if (active[i]) {
            new Object_001197F0(this, childIds[i], 0x100, i, ownerSlots[i], 1);
        } else {
            new Object_001197F0(this, childIds[i], 0x100, i, ownerSlots[i], 0);
        }
    }
    new Object_00070BD0(this, -1, 0x100, 3, 1, 0, -1);
    for (unsigned int i = 0; i < 4; i++) {
        new Object_0011A020(this, -1, 0x100, i, childIds[i]);
    }
    if (!resourcesLoaded) {
        for (int i = 0; i < 5; i++) {
            data_00251D74->slot9(1, 0, &resources[i]);
        }
        resourcesLoaded = 1;
    }
}
