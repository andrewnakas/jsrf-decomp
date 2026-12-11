/* sym: ??0Object_0010CF70@@QAE@PAUNode@@HIH@Z = 0x0010CF70 */
/* sym: ??0Object_001052D0@@QAE@PAUNode@@HIH@Z = 0x001052D0 */
/* sym: ??0Object_00104EE0@@QAE@PAUNode@@HI@Z = 0x00104E00 */
/* sym: ??0Object_0010D820@@QAE@PAUNode@@HIH@Z = 0x0010D820 */
/* sym: ??0Object_00100770@@QAE@PAUNode@@HIHH@Z = 0x001005F0 */
/* sym: ??0Object_0010A390@@QAE@PAUNode@@HIH@Z = 0x0010A390 */
/* sym: ??0Object_000FBFD0@@QAE@PAUNode@@HIHPAHIH@Z = 0x000FBFD0 */
/* sym: ??0Object_00102920@@QAE@PAUNode@@HIH@Z = 0x00102920 */
/* sym: ??0Object_00103040@@QAE@PAUNode@@HIH@Z = 0x00103040 */
/* sym: ??0Object_00109B60@@QAE@PAUNode@@HIH@Z = 0x00109900 */
/* const: 0x10000 */
/* const: 0x20000 */
/* const: 0x80000 */
struct Game {
    void *func_000128C0(int id);
    int func_000128E0(int first, int last);
};

extern Game *data_0022FCE0;

void func_00106D00(unsigned int id, int first, int second);

struct Object_000FC4A0 {
    int func_000FC4A0(int mode);
};

struct Object_000FC4D0 {
    void func_000FC4D0(unsigned int mask, int set);
};

struct Node {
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

struct Object_0010CF70 {
    Object_0010CF70(Node *parent, int id, unsigned int flags, int ownerId);
    char unknown_000[0x1dc];
};

struct Object_001052D0 {
    Object_001052D0(Node *parent, int id, unsigned int flags, int ownerId);
    char unknown_000[0x2b8];
};

struct Object_00104EE0 {
    Object_00104EE0(Node *parent, int id, unsigned int flags);
    char unknown_000[0x7c];
};

struct Object_0010D820 {
    Object_0010D820(Node *parent, int id, unsigned int flags, int ownerId);
    char unknown_000[0x104];
};

struct Object_00100770 {
    Object_00100770(Node *parent, int id, unsigned int flags, int ownerId, int kind);
    char unknown_000[0x94];
};

struct Object_0010A390 {
    Object_0010A390(Node *parent, int id, unsigned int flags, int ownerId);
    char unknown_000[0x17c];
};

struct Object_000FBFD0 {
    Object_000FBFD0(Node *parent, int id, unsigned int flags, int kind, int *ptr, unsigned int mask, int value);
    char unknown_000[0xac];
};

struct Object_00102920 {
    Object_00102920(Node *parent, int id, unsigned int flags, int ownerId);
    char unknown_000[0x130];
};

struct Object_00103040 {
    Object_00103040(Node *parent, int id, unsigned int flags, int ownerId);
    char unknown_000[0x1f4];
};

struct Object_00109B60 {
    Object_00109B60(Node *parent, int id, unsigned int flags, int ownerId);
    char unknown_000[0xb8];
};

struct Object_00107FE0 : Node {
    char unknown_0040[4];
    int ids[24];
    char unknown_00a4[0x1608];
    unsigned int mask;
    unsigned int flags_16b0;
    char unknown_16b4[0x4c];
    unsigned int state;

    __forceinline void setMode(int index, unsigned int mode)
    {
        Object_000FC4A0 *object = (Object_000FC4A0 *)data_0022FCE0->func_000128C0(ids[index]);
        if (object) {
            object->func_000FC4A0(mode);
            if (mode >= 6 && mode <= 7) {
                ids[index] = -1;
            }
        }
    }

    __forceinline void setFlags(int index, unsigned int maskValue, int set)
    {
        Object_000FC4D0 *target = (Object_000FC4D0 *)data_0022FCE0->func_000128C0(ids[index]);
        if (target) {
            target->func_000FC4D0(maskValue, set);
        }
    }

    void func_00108870(unsigned int bits, int set);
};

#define UNLINK_CHILD(slot) \
    if (data_0022FCE0->func_000128C0(slot)) { \
        Node *node = (Node *)data_0022FCE0->func_000128C0(slot); \
        if (node) { \
            node->func_00011BE0(node); \
            node->func_00011C20(node->child); \
        } \
    } \
    slot = -1;

// Creates (set != 0) or tears down (set == 0) the HUD child nodes selected by `bits`, keeping each node's allocated
// id (0x1208-0x1288) in +0x44..+0x80 and updating the visibility/fade flags at +0x16b0 and +0x1700.
void Object_00107FE0::func_00108870(unsigned int bits, int set)
{
    if (set) {
        if (bits & 0x2000000) {
            if (ids[0] == -1) {
                ids[0] = data_0022FCE0->func_000128E0(0x1208, 0x1288);
                new Object_0010CF70(this, ids[0], 0x100, id);
            }
        }
        if (bits & 0x80000000) {
            if (ids[1] == -1) {
                ids[1] = data_0022FCE0->func_000128E0(0x1208, 0x1288);
                new Object_001052D0(this, ids[1], 0x100, id);
            }
        }
        if (bits & 0x200) {
            if (ids[2] == -1) {
                ids[2] = data_0022FCE0->func_000128E0(0x1208, 0x1288);
                new Object_00104EE0(this, ids[2], 0x100);
            }
        }
        if (bits & 0x4000000) {
            if (ids[4] == -1) {
                ids[4] = data_0022FCE0->func_000128E0(0x1208, 0x1288);
                new Object_0010D820(this, ids[4], 0x100, id);
            }
        }
        if (bits & 0x1000000) {
            if (ids[5] == -1) {
                ids[5] = data_0022FCE0->func_000128E0(0x1208, 0x1288);
                new Object_00100770(this, ids[5], 0x100, id, 0);
            }
            flags_16b0 |= 0x80000000;
        }
        if (bits & 0x40000000) {
            if (ids[6] == -1) {
                ids[6] = data_0022FCE0->func_000128E0(0x1208, 0x1288);
                new Object_0010A390(this, ids[6], 0x100, id);
            }
        }
        if (bits & 0x80000) {
            if (ids[7] == -1) {
                ids[7] = data_0022FCE0->func_000128E0(0x1208, 0x1288);
                new Object_000FBFD0(this, ids[7], 0x100, 8, 0, 0x58000000, -1);
            }
        }
        if ((bits & 0x20000) && (mask & 0x20000)) {
            if (ids[8] == -1) {
                ids[8] = data_0022FCE0->func_000128E0(0x1208, 0x1288);
                new Object_000FBFD0(this, ids[8], 0x100, 9, 0, 0x58000000, -1);
            }
        }
        if (bits & 0x800000) {
            if (ids[10] == -1) {
                ids[10] = data_0022FCE0->func_000128E0(0x1208, 0x1288);
                new Object_00102920(this, ids[10], 0x100, id);
            }
        }
        if (bits & 0x10000) {
            if (ids[11] == -1) {
                ids[11] = data_0022FCE0->func_000128E0(0x1208, 0x1288);
                new Object_00103040(this, ids[11], 0x100, id);
            }
        }
        if (bits & 0x2000) {
            if (ids[13] == -1) {
                ids[13] = data_0022FCE0->func_000128E0(0x1208, 0x1288);
                new Object_00100770(this, ids[13], 0x100, id, 1);
            }
            flags_16b0 |= 0x40000000;
        }
        if (bits & 0x1000) {
            if (ids[14] == -1) {
                ids[14] = data_0022FCE0->func_000128E0(0x1208, 0x1288);
                new Object_00100770(this, ids[14], 0x100, id, 2);
            }
            flags_16b0 |= 0x20000000;
        }
        if (bits & 0x800) {
            func_00106D00(id, 0, 1);
        }
        if (bits & 0x8000000) {
            if (ids[3] == -1) {
                ids[3] = data_0022FCE0->func_000128E0(0x1208, 0x1288);
                new Object_00109B60(this, ids[3], 0x100, id);
            }
        }
    } else {
        if (bits & 0x2000000) {
            if (ids[0] != -1) {
                UNLINK_CHILD(ids[0]);
            }
        }
        if (bits & 0x80000000) {
            if (ids[1] != -1) {
                UNLINK_CHILD(ids[1]);
            }
        }
        if (bits & 0x200) {
            if (ids[2] != -1) {
                UNLINK_CHILD(ids[2]);
            }
        }
        if (bits & 0x8000000) {
            if (ids[3] != -1) {
                UNLINK_CHILD(ids[3]);
            }
        }
        if (bits & 0x4000000) {
            if (ids[4] != -1) {
                UNLINK_CHILD(ids[4]);
            }
        }
        if (bits & 0x1000000) {
            flags_16b0 &= ~0x80000000;
        }
        if (bits & 0x40000000) {
            if (ids[6] != -1) {
                UNLINK_CHILD(ids[10]);
            }
        }
        if (bits & 0x80000) {
            if (ids[7] != -1) {
                setMode(7, 6);
                ids[7] = -1;
            }
            state &= ~0x20000000;
            if (ids[8] != -1) {
                setFlags(8, 0x20000000, 0);
                setFlags(8, 0x10000000, 1);
            }
        }
        if (bits & 0x20000) {
            if (ids[8] != -1) {
                setMode(8, 6);
                ids[8] = -1;
            }
        }
        if (bits & 0x800000) {
            if (ids[10] != -1) {
                UNLINK_CHILD(ids[10]);
            }
        }
        if (bits & 0x10000) {
            if (ids[11] != -1) {
                UNLINK_CHILD(ids[11]);
            }
        }
        if (bits & 0x2000) {
            flags_16b0 &= ~0x40000000;
        }
        if (bits & 0x1000) {
            flags_16b0 &= ~0x20000000;
        }
        if (bits & 0x80) {
            if (ids[9] != -1) {
                UNLINK_CHILD(ids[9]);
            }
            state &= ~0x20000000;
            if (ids[8] != -1) {
                setFlags(8, 0x20000000, 0);
                setFlags(8, 0x10000000, 1);
            }
        }
        if (bits & 0x800) {
            if (ids[15] != -1) {
                UNLINK_CHILD(ids[15]);
            }
        }
    }
}
