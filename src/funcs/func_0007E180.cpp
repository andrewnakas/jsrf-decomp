/* sym: ?func_00011C90@Object_0007E120@@UAEXXZ = 0x0007E180 */
int func_000256A0(unsigned int index, int argument);
int func_000256C0(unsigned int index, int argument);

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

// The twelve actions the node puts to object 7 in turn: the index and the argument of each.
extern unsigned int data_0020D438[12];
extern int data_0020D468[12];

// Node child with the table at 0x1CCF78 (id 0x1df3, 0x50 bytes; made by func_0007E260).
struct Object_0007E120 : Node {
    virtual ~Object_0007E120();
    virtual void func_00011C90();

    int phase;
    int done;
    unsigned int action;
};

// Slot 1 of the table at 0x1CCF78: walks the twelve actions of data_0020D438 / data_0020D468. Phase 0 asks
// object 7's second handler table (func_000256C0) and, when that says no, its first (func_000256A0), and waits
// while neither does; phase 1 waits for the second table; phase 2 goes on to the next action. After the last one,
// or when +0x48 is 1, the node takes itself out.
void Object_0007E120::func_00011C90()
{
    switch (phase) {
    case 0:
        if (done != 1) {
            if (!func_000256C0(data_0020D438[action], data_0020D468[action])) {
                if (!func_000256A0(data_0020D438[action], data_0020D468[action]))
                    break;
                phase = 1;
            } else {
                phase = 2;
            }
        } else {
            func_00011BE0(this);
            func_00011C20(child);
            break;
        }
    case 1:
        if (!func_000256C0(data_0020D438[action], data_0020D468[action]))
            break;
        phase = 2;
    case 2:
        phase = 0;
        if (++action >= 12) {
            func_00011BE0(this);
            func_00011C20(child);
            return;
        }
        break;
    }
}
