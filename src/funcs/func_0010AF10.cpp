/* sym: ?func_00011C90@Object_0010AF00@@UAEXXZ = 0x0010AF10 */
extern "C" void *memset(void *destination, int value, unsigned int size);

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    int func_000127E0(int index);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

void *func_00025700(unsigned int index, int first, int second, int third);

struct Object_00065730 {
    int func_00066FF0();
};

extern Object_00065730 data_001FB8E8;

struct Object_000149B0 {
    char unknown_00[8];
    int unknown_08;

    int func_000149E0();
};

struct Object_00014A80 : Object_000149B0 {
    int func_00014C30(int *first, int *second);
};

extern Object_00014A80 data_001EB938;

extern int data_0021C4B0[];
extern int data_0021C510[];

struct Model_0010ABD0 {
    char unknown_00[0x24];
    unsigned int flags;
};

struct Obj9Sub_0010AF10 {
    char unknown_00[0x1c];
    int flag;
};

struct Obj9_0010AF10 {
    char unknown_0000[0x1040];
    Obj9Sub_0010AF10 *sub;
};

struct Wrapper_0010AF10 {
    char unknown_000[0x8d4];
    int playerId;
};

struct Stat_0010AF10 {
    char unknown_00[0x44];
    int value;
};

struct Player_0010AF10 {
    char unknown_0000[0xc9c];
    int slot;
    char unknown_0ca0[0x31c];
    int charId;
    char unknown_0fc0[0x5c];
    Stat_0010AF10 *stat;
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
    Node *drawNext;
    Node **drawLink;
    Node ***drawTail;
};

struct Entry_0010ABD0 {
    Model_0010ABD0 *iconModel;
    Model_0010ABD0 *charModel;
    void *sprite1;
    void *sprite2;
    unsigned int color;
    int kind;
    int team;
    int charIndex;
    int playerSlot;
    float progress;
};

// A direct child of Node (table 0x1D20E0, destructor func_0010AF00).
struct Object_0010AF00 : Node {
    virtual ~Object_0010AF00();
    virtual void func_00011C90();

    int unknown_040;
    Entry_0010ABD0 entries[4];
    Model_0010ABD0 *firstModel;
    Model_0010ABD0 *secondModel;
    Vector3 position;
    int value_0f8;
    int unknown_0fc;
    int ownerId;
    float unknown_104;
    int unknown_108;
    int value_10c;
    int value_110;
    unsigned int mode;
    int unknown_118;
    float value_11c;
    int value_120;
    int value_124;
};

// Slot 1: state machine (0: bind players and sprites, 1: load icon/character models and colors, 2: update progress).
void Object_0010AF00::func_00011C90()
{
    int flag = 0;
    switch (value_0f8) {
    case 0: {
        Obj9_0010AF10 *obj9 = (Obj9_0010AF10 *)data_0022FCE0->func_000128C0(9);
        if (obj9) {
            flag = obj9->sub->flag;
        }
        if (flag) {
            switch (mode) {
            case 5:
                unknown_118 = 2;
                break;
            case 6:
                unknown_118 = 4;
                break;
            default:
                unknown_118 = data_0022FCE0->func_000127E0(0xc);
                break;
            }
        } else {
            unknown_118 = 4;
        }
        int found = 0;
        for (int i = 0; i < 4; i++) {
            Wrapper_0010AF10 *wrapper = (Wrapper_0010AF10 *)data_0022FCE0->func_000128C0(i + 0xc);
            if (wrapper) {
                Player_0010AF10 *player = (Player_0010AF10 *)data_0022FCE0->func_000128C0(wrapper->playerId);
                if (player) {
                    entries[i].charIndex = data_0021C510[player->charId];
                    entries[i].playerSlot = player->slot;
                    found++;
                }
            }
        }
        if (found == unknown_118 && found != 0 && unknown_118 != 0) {
            value_0f8 = 1;
            if (flag && unknown_118 > 2 && !(mode >= 5 && mode <= 6)) {
                unknown_0fc = 1;
            } else {
                unknown_0fc = 0;
            }
            unknown_104 = 0.0f;
            if (unknown_0fc == 0) {
                unknown_104 = -18.7013f;
                entries[0].sprite1 = func_00025700(0xa, 0, 2, 0x22);
                entries[0].sprite2 = func_00025700(0xa, 0, 2, 0x1a);
                entries[1].sprite1 = func_00025700(0xa, 0, 2, 0x23);
                entries[1].sprite2 = func_00025700(0xa, 0, 2, 0x1b);
                entries[2].sprite1 = func_00025700(0xa, 0, 2, 0x24);
                entries[2].sprite2 = func_00025700(0xa, 0, 2, 0x1c);
                entries[3].sprite1 = func_00025700(0xa, 0, 2, 0x25);
                entries[3].sprite2 = func_00025700(0xa, 0, 2, 0x1d);
            } else if (unknown_0fc == 1) {
                entries[0].sprite1 = func_00025700(0xa, 0, 2, 0x1e);
                entries[0].sprite2 = func_00025700(0xa, 0, 2, 0x16);
                entries[1].sprite1 = func_00025700(0xa, 0, 2, 0x1f);
                entries[1].sprite2 = func_00025700(0xa, 0, 2, 0x17);
                entries[2].sprite1 = func_00025700(0xa, 0, 2, 0x20);
                entries[2].sprite2 = func_00025700(0xa, 0, 2, 0x18);
                entries[3].sprite1 = func_00025700(0xa, 0, 2, 0x21);
                entries[3].sprite2 = func_00025700(0xa, 0, 2, 0x19);
            }
            for (int i = 0; i < 4; i++) {
                if (entries[i].kind != 0) {
                    for (int j = 0; j < i; j++) {
                        if (entries[j].kind == 0) {
                            entries[j] = entries[i];
                            memset(&entries[i], 0, sizeof(Entry_0010ABD0));
                            break;
                        }
                    }
                }
            }
        }
        break;
    }
    case 1:
        value_0f8 = 2;
        for (int i = 0; i < 4; i++) {
            switch (entries[i].kind) {
            case 1:
                entries[i].iconModel = (Model_0010ABD0 *)func_00025700(0xa, 0, 1, 0x88);
                entries[i].color = 0xfffa9c37;
                break;
            case 2:
                entries[i].iconModel = (Model_0010ABD0 *)func_00025700(0xa, 0, 1, 0x89);
                entries[i].color = 0xffb4d400;
                break;
            case 3:
                entries[i].iconModel = (Model_0010ABD0 *)func_00025700(0xa, 0, 1, 0x8a);
                entries[i].color = 0xff007db8;
                break;
            case 4:
                entries[i].iconModel = (Model_0010ABD0 *)func_00025700(0xa, 0, 1, 0x8b);
                entries[i].color = 0xff00ab4a;
                break;
            case 5:
                entries[i].iconModel = (Model_0010ABD0 *)func_00025700(0xa, 0, 1, 0x8c);
                entries[i].color = 0xffff6400;
                break;
            case 6:
                entries[i].iconModel = (Model_0010ABD0 *)func_00025700(0xa, 0, 1, 0x8d);
                entries[i].color = 0xff00ffff;
                break;
            }
            if (entries[i].iconModel) {
                entries[i].iconModel->flags &= ~1;
                entries[i].iconModel->flags |= 1;
            }
            if (entries[i].team == 1) {
                entries[i].color = 0xffdcb400;
            } else if (entries[i].team == 2) {
                entries[i].color = 0xff009696;
            }
            entries[i].charModel = (Model_0010ABD0 *)func_00025700(0xd, data_0021C4B0[entries[i].charIndex], 0, 0);
            if (entries[i].charModel) {
                entries[i].charModel->flags &= ~1;
                entries[i].charModel->flags |= 1;
                entries[i].charModel->flags &= ~8;
            }
        }
        break;
    case 2: {
        int total = data_001FB8E8.func_00066FF0();
        for (int i = 0; i < 4; i++) {
            Wrapper_0010AF10 *wrapper = (Wrapper_0010AF10 *)data_0022FCE0->func_000128C0(entries[i].playerSlot + 0xc);
            if (wrapper) {
                Player_0010AF10 *player = (Player_0010AF10 *)data_0022FCE0->func_000128C0(wrapper->playerId);
                if (player && player->stat) {
                    entries[i].progress = (float)player->stat->value / (float)total;
                }
            }
        }
        int first;
        int second;
        if (data_001EB938.func_00014C30(&first, &second)) {
            if (second != value_124) {
                value_120 = first;
                value_124 = second;
                for (int i = 0; i < 4; i++) {
                    if (entries[i].playerSlot == first) {
                        value_11c = entries[i].progress;
                    }
                }
            }
        } else if (!data_001EB938.func_000149E0()) {
            value_11c = -1.0f;
            value_120 = -1;
            value_124 = -1;
        }
        break;
    }
    }
}
