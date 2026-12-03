/* sym: ??0Object_00073AD0@@QAE@PAUNode@@HIHI@Z = 0x00073500 */
/* const: 0x18800 */
/* const: 0x62040 */
struct Game {
    void *func_000128C0(int id);
    int func_000128E0(int first, int last);
};

extern Game *data_0022FCE0;

struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    char unknown_14[0x2c];
};

// The child created by func_00109300 (0xbc bytes, destructor func_00073AD0).
struct Object_00073AD0 : Node {
    Object_00073AD0(Node *owner, int id, unsigned int flags, int ownerId, unsigned int mode);

    char unknown_040[0x7c];
};

struct Object_000732A0 {
    void func_000732A0();
};

struct Object_00074260 {
    void func_000743C0();
};

// Object 0x1163.
struct Object_000FEDB0 : Node {
    char unknown_040[0xec];
    int childId_12c;

    void func_000FEEF0(int keep);
    void func_000FEF40(int value, int id);
    void func_000FF390(unsigned int mask, int value, int flag);
};

// The objects with ids 0x115e to 0x1162 (table 0x1D2020).
struct Object_00107FE0 : Node {
    char unknown_0040[0x4c];
    int childId_8c;
    int screenId;
    char unknown_0094[0x162c];
    int value_16c0;
    char unknown_16c4[0x2c];
    int screen;
    int overlay;
    char unknown_16f8[8];
    unsigned int state;

    void func_00107B90();
    void func_001091D0();
    void func_00109300(int value);
};

// Opens overlay 1..21 on the HUD controller: closes any current overlay (func_000732A0) and screen (func_000743C0),
// resets via func_001091D0 and object 0x1163 (func_000FEEF0), maps value to a mode bitmask (attaching overlays 16/17
// directly to object 0x1163 after resetting all 0x115e..0x1161 controllers), notifies 0x1163 when bit 15 is set, and
// constructs Object_00073AD0 with a free id in 0x11e6..0x11f6.
void Object_00107FE0::func_00109300(int value)
{
    Node *parent = this;
    Object_000FEDB0 *menu = (Object_000FEDB0 *)data_0022FCE0->func_000128C0(0x1163);
    if (childId_8c != -1) {
        if (screen == value) {
            return;
        }
        Object_000732A0 *child = (Object_000732A0 *)data_0022FCE0->func_000128C0(childId_8c);
        if (child) {
            child->func_000732A0();
        }
    }
    if (screenId != -1) {
        Object_00074260 *current = (Object_00074260 *)data_0022FCE0->func_000128C0(screenId);
        if (current) {
            current->func_000743C0();
        }
        if ((unsigned int)value >= 0x10 && (unsigned int)value <= 0x11) {
            state |= 0x10000000;
            screenId = -1;
        }
    }
    func_001091D0();
    menu->func_000FEEF0(0);
    state &= ~0x80000000;
    int newId = data_0022FCE0->func_000128E0(0x11e6, 0x11f6);
    unsigned int mode;
    switch (value) {
    case 1:
        mode = 0xc002000;
        childId_8c = newId;
        break;
    case 2:
        mode = 0x217c2000;
        childId_8c = newId;
        break;
    case 5:
        mode = 0x137c2000;
        childId_8c = newId;
        break;
    case 3:
    case 4:
    case 6:
        mode = 0x117c2000;
        childId_8c = newId;
        break;
    case 8:
        mode = 0x62040;
        childId_8c = newId;
        break;
    case 7:
    case 9:
        mode = 0x21803000;
        childId_8c = newId;
        break;
    case 10:
        mode = 0x11003000;
        childId_8c = newId;
        break;
    case 11:
        mode = 0x20002000;
        childId_8c = newId;
        break;
    case 12:
        mode = 0x4002000;
        childId_8c = newId;
        break;
    case 13:
        mode = 0x3018800;
        childId_8c = newId;
        break;
    case 14:
        mode = 0x13008800;
        childId_8c = newId;
        break;
    case 20:
        mode = 0x10008800;
        childId_8c = newId;
        break;
    case 21:
        mode = 0x18800;
        childId_8c = newId;
        break;
    case 15:
        mode = 0x10002000;
        childId_8c = newId;
        break;
    case 16: {
        for (int i = 0x115e; i < 0x1162; i++) {
            Object_00107FE0 *other = (Object_00107FE0 *)data_0022FCE0->func_000128C0(i);
            if (other) {
                other->func_001091D0();
                other->func_00107B90();
            }
        }
        menu->func_000FF390(0xfff80001, 0, 0);
        menu->childId_12c = newId;
        mode = 0x540;
        parent = menu;
        break;
    }
    case 17: {
        for (int i = 0x115e; i < 0x1162; i++) {
            Object_00107FE0 *other = (Object_00107FE0 *)data_0022FCE0->func_000128C0(i);
            if (other) {
                other->func_001091D0();
                other->func_00107B90();
            }
        }
        menu->func_000FF390(0xfff80001, 0, 0);
        menu->childId_12c = newId;
        mode = 0x380;
        parent = menu;
        break;
    }
    case 18:
        mode = 0x8006000;
        childId_8c = newId;
        break;
    case 19:
        mode = 0x2020;
        childId_8c = newId;
        break;
    default:
        mode = 0;
        break;
    }
    overlay = value;
    if (mode & 0x8000) {
        Object_000FEDB0 *target = (Object_000FEDB0 *)data_0022FCE0->func_000128C0(0x1163);
        target->func_000FEF40(childId_8c, value_16c0);
    }
    new Object_00073AD0(parent, newId, 0x100, id, mode);
}
