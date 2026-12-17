/* sym: ?func_00011C90@Object_00067980@@UAEXXZ = 0x00067E90 */

struct Game {
    void func_000127C0(int index, unsigned int value);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_00043700 {
    int func_00043700();
};

extern Object_00043700 data_001FC724;

struct Sound_001FBCA8 {
    int unknown_00;
    int unknown_04;
    char unknown_08[0x10];
    int unknown_18;
    int unknown_1c;
    int unknown_20;
    int unknown_24;
};

extern Sound_001FBCA8 *data_001FBCA8[];

void func_00024620(unsigned int color, float step);
int func_00024650();
int func_0006F190();
void func_0006F450(int sound, int first, int flags, int value);

struct Node {
    virtual ~Node();
    virtual void func_00011C90();

    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);

    char unknown_04[0x24];
    Node *child;
    char unknown_2c[0x18];
};

struct PageGroup_000676A0 {
    int unknown_00;
    int count;
    int index;
    int unknown_0c;
};

struct Settings_000676A0 {
    PageGroup_000676A0 groups[3];
};

struct Item_00067730 {
    int unknown_00;
    int nextPage;
    int enabled;
    char unknown_0c[0x14];
};

struct Object_00067980 : Node {
    virtual void func_00011C90();

    void func_000673D0(int kind, int enable);
    void func_00067860(int mode);
    int func_000678B0();
    int func_000678D0(int index);
    int func_00067940(int index);
    int func_00067A40(int mode);
    void func_00069430();

    char unknown_044[0x54];
    int state;
    int unknown_9c;
    int unknown_a0;
    int unknown_a4;
    int page;
    char unknown_0ac[0x288];
    int unknown_334;
    int unknown_338;
    Settings_000676A0 *settings;
    Item_00067730 *buffers[3];
    char unknown_34c[0x320];
    int childIds[3];
    char unknown_678[0x40];
    int unknown_6b8;
};

// Slot 1 of Object_00067980: runs the 9-state save/load menu machine (fade in, input dispatch via func_00069430,
// saving/loading slots with prompt sounds, page switching, and fade-out teardown of child dialogs and self).
void Object_00067980::func_00011C90()
{
    switch (state) {
    case 0:
        state = 1;
        break;
    case 1:
        if (func_00024650()) {
            func_00024620(0, 1.0f / 12.0f);
            state = 2;
        }
        break;
    case 2:
        if (unknown_334) {
            func_00069430();
        }
        break;
    case 4:
        if (unknown_6b8 == 1) {
            func_00067A40(1);
        }
        func_000678D0(settings->groups[1].index);
        if (func_000678B0()) {
            unknown_6b8 = 0;
            func_00067860(0);
            func_0006F450(data_001FBCA8[data_001FC724.func_00043700()]->unknown_24, -1, 0x28000000, -1);
        } else {
            func_0006F450(data_001FBCA8[data_001FC724.func_00043700()]->unknown_18, -1, 0x28000000, -1);
        }
        state = 3;
        unknown_a0++;
        break;
    case 5:
        if (!func_00067940(settings->groups[1].index)) {
            func_0006F450(data_001FBCA8[data_001FC724.func_00043700()]->unknown_20, 0x78, 0x28000000, -1);
            data_0022FCE0->func_000127C0(0x1b1, 1);
            for (int i = 0; i < 4; i++) {
                data_0022FCE0->func_000127C0(i + 0xd, -1);
            }
            state = 7;
            unknown_a0++;
        } else {
            func_0006F450(data_001FBCA8[data_001FC724.func_00043700()]->unknown_04, -1, 0x28000000, -1);
            state = 3;
            unknown_a0++;
        }
        break;
    case 3:
        if (func_0006F190()) {
            state = 2;
        }
        break;
    case 6:
        if (func_0006F190()) {
            func_000673D0(1, 0);
            page = 0;
            func_000673D0(0, 1);
            settings->groups[page].index = 0;
            while (!buffers[page][settings->groups[page].index].enabled) {
                settings->groups[page].index++;
            }
            state = 2;
        }
        break;
    case 7:
        if (func_0006F190()) {
            state = 8;
            func_00024620(0xff000000, 1.0f / 12.0f);
        }
        break;
    case 8:
        if (func_00024650()) {
            func_00024620(0, 1.0f / 12.0f);
            for (int i = 0; i < 3; i++) {
                if (childIds[i] > 0) {
                    Node *node = (Node *)data_0022FCE0->func_000128C0(childIds[i]);
                    if (node) {
                        node->func_00011BE0(node);
                        node->func_00011C20(node->child);
                    }
                    childIds[i] = 0;
                }
            }
            func_00011BE0(this);
            func_00011C20(child);
        }
        break;
    }
}
