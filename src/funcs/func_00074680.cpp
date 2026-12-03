/* sym: ?func_00011C90@Object_00074260@@UAEXXZ = 0x00074680 */
/* sym: ??0Object_000F7990@@QAE@PAUNode@@HIHMH@Z = 0x000F7990 */
/* sym: ??0Object_000FBFD0@@QAE@PAUNode@@HIHPAHIH@Z = 0x000FBFD0 */
/* sym: ??0Object_0010F620@@QAE@PAUNode@@HI@Z = 0x0010F500 */
/* sym: ??0Object_000F98B0@@QAE@PAUNode@@HIPAH1HPBDH@Z = 0x000F98B0 */
int func_0006F190();
void func_0006F5B0(int pad);
void func_000F78C0(int value);
void func_000F78E0(float value);
void func_000F7900(int value);

struct Game {
    int func_000127E0(int index);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Slot_001116E0 {
    int connected;
    char unknown_04[0x3c];
};

extern Slot_001116E0 data_00251E1C[];

struct Object_00043700 {
    int func_00043700();
};

extern Object_00043700 data_001FC724;
extern const char *data_0020CFAC[];

struct Object_00107FE0 {
    void func_001091D0();
};

struct Node {
    virtual ~Node();
    virtual void func_00011C90();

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

struct Object_000FBFD0 {
    Object_000FBFD0(Node *owner, int id, unsigned int flags, int a, int *b, unsigned int c, int d);
    char unknown_00[0xac];
};

struct Object_0010F620 {
    Object_0010F620(Node *owner, int id, unsigned int flags);
    char unknown_00[0x70];
};

struct Object_000F98B0 {
    Object_000F98B0(Node *owner, int id, unsigned int flags, int *a, int *b, int c, const char *d, int e);
    char unknown_00[0xd8];
};

struct Entry_000740A0 {
    int value;
    int mask;
};

// The screens made by func_00109690 (table 0x1CCC58, 0xe4 bytes).
struct Object_00074260 : Node {
    virtual ~Object_00074260();
    virtual void func_00011C90();

    void func_00074200();
    void func_00074260();
    void func_00074460();

    Entry_000740A0 entries[10];
    int unknown_94;
    unsigned int unknown_98;
    unsigned int mode;
    int unknown_a0;
    int unknown_a4;
    int unknown_a8;
    int unknown_ac;
    int ownerId;
    unsigned int state;
    int settings[10];
    int unknown_e0;
};

// Slot 1: drives the screen's 5-state child creation and input/timeout progression.
void Object_00074260::func_00011C90()
{
    if (!func_0006F190()) {
        return;
    }
    if (!data_00251E1C[unknown_a4].connected) {
        func_0006F5B0(unknown_a4);
        return;
    }
    Object_00107FE0 *owner = (Object_00107FE0 *)data_0022FCE0->func_000128C0(ownerId);
    if (owner) {
        owner->func_001091D0();
    }
    switch (unknown_94) {
    case 0: {
        unknown_98 = 0;
        if ((mode & 0x8000000) && data_0022FCE0->func_000127E0(0xc) == 1) {
            if (!data_0022FCE0->func_000128C0(0x1164)) {
                new Object_000F7990(this, 0x1164, 0x100, 0, 4.0f, 0);
            }
            func_000F78C0(2);
            func_000F78E0(1.0f);
            func_000F7900(0x3f000000);
        }
        int kind = 0;
        if (mode & 0x40000000) {
            kind = 6;
        } else if (mode & 0x20000000) {
            kind = 3;
        } else if (mode & 0x10000000) {
            kind = 8;
        } else if (mode & 0x80000000) {
            kind = 1;
        }
        if (kind) {
            new Object_000FBFD0(this, -1, 0x100, kind, &unknown_a0, 0x12000000, -1);
            unknown_94 = 1;
        } else if (mode & 0x2000000) {
            unknown_a0 = 0;
            new Object_000FBFD0(this, -1, 0x100, unknown_ac + 0x27, &unknown_a0, 0x12000000, -1);
            unknown_94 = 2;
        } else if (mode & 1) {
            new Object_0010F620(this, -1, 0x100);
            if (!(mode & 0x4000000)) {
                unknown_94 = 3;
            } else {
                unknown_94 = 5;
                func_00074200();
            }
        } else if (mode & 4) {
            unknown_94 = 4;
            unknown_a0 = 0;
            new Object_000F98B0(this, -1, 0x100, &unknown_a0, &unknown_e0, 0,
                                data_0020CFAC[data_001FC724.func_00043700()], 0);
        } else if (!(mode & 0x4000000)) {
            unknown_94 = 3;
        } else {
            unknown_94 = 5;
            func_00074200();
        }
    }
    case 1:
        if (unknown_a0 == 1) {
            if (mode & 0x2000000) {
                unknown_a0 = 0;
                new Object_000FBFD0(this, -1, 0x100, unknown_ac + 0x27, &unknown_a0, 0x12000000, -1);
                unknown_94 = 2;
            } else if (mode & 1) {
                new Object_0010F620(this, -1, 0x100);
                if (!(mode & 0x4000000)) {
                    unknown_94 = 3;
                } else {
                    unknown_94 = 5;
                    func_00074200();
                }
            } else if (mode & 4) {
                unknown_94 = 4;
                unknown_a0 = 0;
                new Object_000F98B0(this, -1, 0x100, &unknown_a0, &unknown_e0, 0,
                                    data_0020CFAC[data_001FC724.func_00043700()], 0);
            } else if (!(mode & 0x4000000)) {
                unknown_94 = 3;
            } else {
                unknown_94 = 5;
                func_00074200();
            }
        }
        break;
    case 2:
        if (unknown_a0 == 1) {
            if (mode & 1) {
                new Object_0010F620(this, -1, 0x100);
                if (!(mode & 0x4000000)) {
                    unknown_94 = 3;
                } else {
                    unknown_94 = 5;
                    func_00074200();
                }
            } else if (mode & 4) {
                unknown_94 = 4;
                unknown_a0 = 0;
                new Object_000F98B0(this, -1, 0x100, &unknown_a0, &unknown_e0, 0,
                                    data_0020CFAC[data_001FC724.func_00043700()], 0);
            } else if (!(mode & 0x4000000)) {
                unknown_94 = 3;
            } else {
                unknown_94 = 5;
                func_00074200();
            }
        }
        break;
    case 3:
        unknown_98++;
        func_00074460();
        if ((mode & 2) && unknown_98 >= 0x1a4) {
            unknown_e0 = 0;
            func_00074260();
        }
        break;
    case 4:
        if (unknown_a0 == 1) {
            func_00074260();
        }
        break;
    }
}
