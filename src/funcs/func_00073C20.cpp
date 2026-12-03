/* sym: ?func_00011C90@Object_00073AD0@@UAEXXZ = 0x00073C20 */
/* const: 0x100000 */
/* const: 0x80000 */
/* const: 0x40000 */
/* const: 0x20000 */
/* const: 0x10000 */
int func_0006F190();
void func_0006F5B0(int pad);

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Slot_001116E0 {
    int connected;
    char unknown_04[0x3c];
};

extern Slot_001116E0 data_00251E1C[];

struct Object_00107FE0 {
    void func_001091D0();
};

struct Object_00072990 {
    int func_00072990();
};

struct Object_0010FD00 {
    int func_0010FD00();
};

struct Object_001101B0 {
    int func_001101B0();
};

struct Node {
    virtual ~Node();
    virtual void func_00011C90();

    char unknown_04[0x24];
    Node *child;
    char unknown_2c[0x18];

    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
};

struct Object_00073AD0 : Node {
    virtual ~Object_00073AD0();
    virtual void func_00011C90();

    int func_00072C00(int step);
    void func_000729B0();
    void func_00072BA0();

    int unknown_44;
    unsigned int mode;
    char unknown_4c[8];
    int unknown_54;
    char unknown_58[8];
    int score_60;
    int unknown_64;
    int score_68;
    int score_6c;
    int score_70;
    char unknown_74[0x1c];
    unsigned int state;
    unsigned int timer;
    char unknown_98[8];
    int port;
    int unknown_a4;
    int childId_a8;
    int childId_ac;
    unsigned int flags;
    int total;
    int ownerId;
};

// Slot 1 of Object_00073AD0: 19-state results-screen progression advancing through score tallies,
// rank/bonus children, wait timeout, and self-removal.
void Object_00073AD0::func_00011C90()
{
    if (!func_0006F190()) {
        return;
    }
    if (!data_00251E1C[port].connected) {
        func_0006F5B0(port);
        return;
    }
    Object_00107FE0 *owner = (Object_00107FE0 *)data_0022FCE0->func_000128C0(ownerId);
    if (owner) {
        owner->func_001091D0();
    }
    switch (state) {
    case 0:
        timer = 0;
        flags = 0;
        state = func_00072C00(0);
    case 1:
        timer++;
        if (!(mode & 0x80000000)) {
            if (timer > 0x3c) {
                timer = 0;
                flags |= 0x20000000;
                state = func_00072C00(state);
            }
        } else {
            flags |= 0x20000000;
            timer = 0;
            state = func_00072C00(state);
        }
        break;
    case 2:
        if (unknown_54 == 1) {
            state = func_00072C00(2);
        }
        break;
    case 3:
        if (unknown_54 == 1) {
            state = func_00072C00(3);
        }
        break;
    case 4:
        if (unknown_54 == 1) {
            state = func_00072C00(4);
        }
        break;
    case 5:
        state = func_00072C00(5);
        break;
    case 7:
        if (flags & 0x100000) {
            total += score_60;
            state = func_00072C00(7);
        }
        if (((Object_00072990 *)this)->func_00072990() == 1) {
            func_000729B0();
            state = 0xf;
        }
        break;
    case 6:
        if (flags & 0x80000) {
            total += score_70;
            state = func_00072C00(6);
        }
        if (((Object_00072990 *)this)->func_00072990() == 1) {
            func_000729B0();
            state = 0xf;
        }
        break;
    case 9:
        if (flags & 0x40000) {
            total += score_68;
            state = func_00072C00(9);
        }
        if (((Object_00072990 *)this)->func_00072990() == 1) {
            func_000729B0();
            state = 0xf;
        }
        break;
    case 8:
        if (flags & 0x20000) {
            total += score_6c;
            state = func_00072C00(8);
        }
        if (((Object_00072990 *)this)->func_00072990() == 1) {
            func_000729B0();
            state = 0xf;
        }
        break;
    case 10:
        if (flags & 0x10000) {
            state = func_00072C00(10);
        }
        if (((Object_00072990 *)this)->func_00072990() == 1) {
            func_000729B0();
            state = 0xf;
        }
        break;
    case 11:
    case 12: {
        Object_0010FD00 *childObj = (Object_0010FD00 *)data_0022FCE0->func_000128C0(childId_a8);
        if (childObj && childObj->func_0010FD00()) {
            if (!(mode & 0x8000)) {
                timer = 0;
                state = 0x10;
            } else {
                state = 0x11;
                func_00072BA0();
            }
        }
        if (((Object_00072990 *)this)->func_00072990() == 1) {
            func_000729B0();
            state = 0xf;
        }
        break;
    }
    case 13:
    case 14: {
        Object_001101B0 *childObj = (Object_001101B0 *)data_0022FCE0->func_000128C0(childId_ac);
        if (childObj && childObj->func_001101B0()) {
            if (!(mode & 0x8000)) {
                timer = 0;
                state = 0x10;
            } else {
                state = 0x11;
                func_00072BA0();
            }
        }
        if (((Object_00072990 *)this)->func_00072990() == 1) {
            func_000729B0();
            state = 0xf;
        }
        break;
    }
    case 15:
        if (mode & 0x40000) {
            if (flags & 0x10000) {
                if (!(mode & 0x8000)) {
                    timer = 0;
                    state = 0x10;
                } else {
                    state = 0x11;
                    func_00072BA0();
                }
            }
        } else if (!(mode & 0x8000)) {
            timer = 0;
            state = 0x10;
        } else {
            state = 0x11;
            func_00072BA0();
        }
        break;
    case 16:
        timer++;
        if ((mode & 0x2000) && timer > 0x12c && owner) {
            state = 0x12;
        } else if (!(mode & 0x100) && ((Object_00072990 *)this)->func_00072990() == 1 && owner) {
            state = 0x12;
        }
        break;
    case 18:
        func_00011BE0(this);
        func_00011C20(child);
        break;
    }
}
