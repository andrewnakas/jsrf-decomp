/* sym: ??0Object_000F98B0@@QAE@PAUNode@@HIPAH1HPBDH@Z = 0x000F98B0 */

struct Game {
    void func_000127C0(int index, unsigned int value);
};

extern Game *data_0022FCE0;

struct Object_00043700 {
    int func_00043700();
};

extern Object_00043700 data_001FC724;

struct Slot_00047080 {
    int unknown_00[2];
    int unknown_08;
    int unknown_0c;
    char unknown_10[0x40];
};

struct Info_00047080 {
    Slot_00047080 slots[9];
};

struct Object_00047110 {
    int func_000470C0(Info_00047080 *info);
};

extern Object_00047110 data_001F97A8;

extern unsigned int data_0021C450[];
extern const char *data_0020D240[];
extern int data_00251F20;

void func_000681C0(int value, int info);
void func_0006F520(int value);
int func_000F7BE0(unsigned int stage);
int func_00119540(int group, int index, void *position);

struct Node {
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);

    char unknown_00[0x28];
    Node *child;
    char unknown_2c[0x18];
};

struct Object_000F98B0 : Node {
    Object_000F98B0(Node *owner, int id, unsigned int flags, int *first, int *second, int value, const char *text,
                    int last);
    char unknown_44[0x94];
};

struct Cell_000791C0 {
    int id;
    int nextPage;
    int enabled;
    int value;
    int links[4];
};

struct Cursor_00079360 {
    char unknown_00[4];
    int count;
    int index;
    char unknown_0c[4];
};

struct Object_000780F0 : Node {
    void func_00077E40(int first, int second, int show);
    void func_00078210(int first, int second);
    void func_00078CC0();

    char unknown_044[0x54];
    int unknown_098;
    int unknown_09c;
    Cursor_00079360 *cursors;
    Cell_000791C0 *pages[4];
    char unknown_0b4[0x74];
    int state;
    unsigned int flags;
    char unknown_130[4];
    unsigned int stage;
    char unknown_138[0x320];
    int mode;
};

// Handles confirm on the garage/pause menu (+0x458): mode 0 dispatches into character select (1), save/load (2),
// stage select (3), exit (4), or title confirmation dialog (5); mode 1 commits the chosen character; mode 6 returns
// to mode 0.
void Object_000780F0::func_00078CC0()
{
    switch (mode) {
    case 0: {
        int index = cursors[0].index;
        mode = pages[0][index].nextPage;
        switch (mode) {
        case 1:
            data_0022FCE0->func_000127C0(0x1ae, 0);
            func_00078210(0, 0);
            for (int i = 0; i < 24; i++) {
                if (pages[1][i].enabled) {
                    cursors[1].index = i;
                    break;
                }
            }
            func_00078210(mode, 1);
            break;
        case 2: {
            Info_00047080 info;
            if (data_001F97A8.func_000470C0(&info)) {
                func_00078210(0, 0);
                func_000681C0(0, (int)&info);
            } else {
                state = 5;
                func_0006F520(data_00251F20);
            }
            break;
        }
        case 3: {
            func_00078210(0, 0);
            func_00078210(mode, 1);
            unsigned int idx = func_000F7BE0(stage);
            if (idx == 0xb || (idx > 0xd && idx <= 0x16)) {
                for (int i = 0; i < 23; i++) {
                    if (pages[3][i].enabled == 1) {
                        cursors[3].index = i;
                        break;
                    }
                }
            } else {
                for (int i = 0; i < 23; i++) {
                    if (pages[3][i].id == func_000F7BE0(stage)) {
                        cursors[3].index = i;
                        break;
                    }
                }
            }
            func_00077E40(pages[mode][cursors[3].index].id, pages[mode][cursors[3].index].value, 1);
            func_00119540(8, 0, 0);
            break;
        }
        case 4:
            flags |= 0x40000000;
            func_00011BE0(this);
            func_00011C20(child);
            func_00119540(8, 2, 0);
            break;
        case 5:
            func_00119540(8, 0, 0);
            state = 6;
            unknown_09c = 0;
            new Object_000F98B0(this, -1, 0x100, &unknown_09c, &unknown_098, 0,
                                data_0020D240[data_001FC724.func_00043700()], 0);
            break;
        }
        break;
    }
    case 1:
        data_0022FCE0->func_000127C0(0x1ae, 1);
        data_0022FCE0->func_000127C0(0x1ac, data_0021C450[pages[1][cursors[1].index].id]);
        flags |= 0x40000000;
        func_00011BE0(this);
        func_00011C20(child);
        func_00119540(8, 2, 0);
        break;
    case 6:
        mode = 0;
        func_00119540(8, 0, 0);
        break;
    }
}
