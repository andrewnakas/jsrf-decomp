struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();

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

// The buttons newly pressed on each of the four ports (0x40 bytes a port).
struct Entry_00251DE8 {
    union {
        unsigned int buttons;
        struct {
            unsigned int a : 1;
            unsigned int b : 1;
            unsigned int x : 1;
            unsigned int y : 1;
        } bits;
    };
    char unknown_04[0x3c];
};

// The word 4 bytes before each port of data_00251DE8: the buttons held long enough to repeat.
struct Entry_00251DE4 {
    unsigned int repeat;
    char unknown_04[0x3c];
};

extern Entry_00251DE8 data_00251DE8[];
extern Entry_00251DE4 data_00251DE4[];

// The class whose table is at 0x1DEA60: overrides slots 1 and 3 of Node.
struct Object_001379E0 : Node {
    virtual ~Object_001379E0();

    int mode;
    unsigned int buttons;
    char unknown_04c[0x260];
    unsigned int delay;

    void func_001379F0();
};

// Gathers the menu buttons of all four ports into +0x48, one byte a port: 1 or 4 as 5, 2 or 8 as 0xa, and the
// d-pad (0x1000..0x8000) as 0x10..0x80, either newly pressed (which holds off repeats for 15 frames at +0x2ac) or
// repeating once that delay has run out (then 10 frames). Then counts the delay down.
void Object_001379E0::func_001379F0()
{
    buttons = 0;
    for (unsigned int port = 0; port < 4; port++) {
        if ((data_00251DE8[port].buttons & 0x1) || (data_00251DE8[port].buttons & 0x4)) {
            buttons |= 0x5 << port * 8;
        }
        if ((data_00251DE8[port].buttons & 0x2) || (data_00251DE8[port].buttons & 0x8)) {
            buttons |= 0xa << port * 8;
        }
        if (data_00251DE8[port].buttons & 0x1000) {
            delay = 15;
            buttons |= 0x10 << port * 8;
        }
        if (data_00251DE8[port].buttons & 0x2000) {
            delay = 15;
            buttons |= 0x20 << port * 8;
        }
        if (data_00251DE8[port].buttons & 0x4000) {
            delay = 15;
            buttons |= 0x40 << port * 8;
        }
        if (data_00251DE8[port].buttons & 0x8000) {
            delay = 15;
            buttons |= 0x80 << port * 8;
        }
        if ((data_00251DE4[port].repeat & 0x1000) && delay == 0) {
            delay = 10;
            buttons |= 0x10 << port * 8;
        }
        if ((data_00251DE4[port].repeat & 0x2000) && delay == 0) {
            delay = 10;
            buttons |= 0x20 << port * 8;
        }
        if ((data_00251DE4[port].repeat & 0x4000) && delay == 0) {
            delay = 10;
            buttons |= 0x40 << port * 8;
        }
        if ((data_00251DE4[port].repeat & 0x8000) && delay == 0) {
            delay = 10;
            buttons |= 0x80 << port * 8;
        }
    }
    if (delay > 0) {
        delay--;
    }
}
