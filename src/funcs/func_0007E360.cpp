/* sym: ?func_00011C90@Object_0007E2F0@@UAEXXZ = 0x0007E360 */
int func_0007E100();
int func_00024650();
void func_00024620(unsigned int color, float step);
void func_00024FD0(unsigned int value);

struct Game {
    void func_00012750();
};

extern Game *data_0022FCE0;

// The four controller ports (64 bytes each): the buttons just pressed in the low byte.
struct Entry_00251DE8 {
    unsigned char flags;
    char unknown_01[0x3f];
};

extern Entry_00251DE8 data_00251DE8[];

struct Node {
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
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

// A node with no virtual functions of its own (table 0x1C43D8 repeats Node's slots 1 to 15) and mask 7.
struct Object_00012170 : Node {
    char unknown_44[0x50];
    int unknown_94;
};

// Whether any of the four ports has one of the buttons in `mask`.
inline int AnyPort(unsigned char mask)
{
    return (data_00251DE8[0].flags & mask) || (data_00251DE8[1].flags & mask) || (data_00251DE8[2].flags & mask) ||
           (data_00251DE8[3].flags & mask);
}

// The node class whose table is at 0x1CCFB8 (constructor 0x7E6A0; 0xbc bytes).
struct Object_0007E2F0 : Object_00012170 {
    virtual void func_00011C90();

    int step;
    unsigned int timer;
    int skip;
    int started;
};

// Slot 1 of the table at 0x1CCFB8: runs the game's func_00012750 and notes a skip (buttons 1 or 4 on any port). Steps
// through three screens (each: wait for the fade, show for 0x78 frames, fade out to black over 120 frames; a skip
// goes on at once), then one shown for up to 0x2d0 frames (skippable after 0x1a4), waits for the last fade and takes
// itself out. Once func_0007E100 says so, runs func_00024FD0(-1) one time.
void Object_0007E2F0::func_00011C90()
{
    data_0022FCE0->func_00012750();
    if (AnyPort(5))
        skip = 1;
    switch (step) {
    case 0:
    case 3:
    case 6:
    case 9:
        if (func_00024650()) {
            timer = 0;
            step++;
        } else if (skip) {
            skip = 0;
            timer = 0;
            step += 2;
            func_00024620(0xff000000, 0.008333334f);
        }
        break;
    case 1:
    case 4:
    case 7:
    case 10:
        if (++timer > 0x78) {
            step++;
            func_00024620(0xff000000, 0.008333334f);
        } else if (skip) {
            skip = 0;
            step++;
            func_00024620(0xff000000, 0.008333334f);
        }
        break;
    case 2:
    case 5:
    case 8:
    case 11:
        if (func_00024650()) {
            step++;
            func_00024620(0, 0.008333334f);
        } else if (skip) {
            skip = 0;
        }
        break;
    case 12:
        if (func_00024650()) {
            timer = 0;
            step++;
        }
        break;
    case 13:
        if (++timer > 0x2d0) {
            step = 14;
            func_00024620(0xff000000, 0.008333334f);
        } else if (timer > 0x1a4 && skip) {
            step = 14;
            func_00024620(0xff000000, 0.008333334f);
        }
        break;
    case 14:
        if (func_00024650())
            step = 15;
        break;
    case 15:
        func_00011BE0(this);
        func_00011C20(child);
        break;
    }
    if (!started && func_0007E100()) {
        started = 1;
        func_00024FD0(-1);
    }
}
