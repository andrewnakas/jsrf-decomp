/* sym: ?func_00011C90_4@Object_00074D60@@UAEXXZ = 0x00075D00 */
int func_00024650();
void func_00024620(unsigned int color, float step);
int func_0006F190();
void func_0006F5B0(int slot);

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// One of the four controller slots (0x40 bytes each).
struct Slot_001116E0 {
    int busy;
    char unknown_04[0x3c];
};

extern Slot_001116E0 data_00251E1C[4];
extern int data_00251F20;

struct Node {
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_4();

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

struct Object_00012170 : Node {
    char unknown_44[0x50];
    int unknown_94;
};

struct PageRow_00075A30 {
    int unknown_00;
    int count;
    int selected;
    unsigned int back;
};

// The pause/options menu node (constructor 0x75A30, table 0x1CCCE0).
struct Object_00074D60 : Object_00012170 {
    virtual void func_00011C90_4();

    int state;
    int mode_9c;
    unsigned int page;
    int unknown_a4;
    char unknown_a8[8];
    PageRow_00075A30 *pages;

    void func_00074F10(int page, int show);
    void func_00077000();
};

// Slot 7 of the table at 0x1CCCE0: the menu's state step. State 3 runs the menu (func_00077000) while the active
// controller slot is in use, and otherwise hands it to func_0006F5B0 and waits in state 5 for func_0006F190; on page
// 12 it goes back to the page's parent once object 0x12af is gone. State 7 waits for the fade and takes the node
// out.
void Object_00074D60::func_00011C90_4()
{
    switch (state) {
    case 3:
        if (page != 12) {
            if (data_00251E1C[data_00251F20].busy == 0) {
                func_0006F5B0(data_00251F20);
                state = 5;
            } else {
                func_00077000();
            }
        } else {
            if (!data_0022FCE0->func_000128C0(0x12af)) {
                page = pages[page].back;
                func_00074F10(page, 1);
            }
        }
        break;
    case 5:
        if (func_0006F190())
            state = 3;
        break;
    case 7:
        if (func_00024650()) {
            // FAKEMATCH: the one-pass loop leaves no code. With it the page row at 0x00075DBF is addressed as
            // [edx + eax + 0xc] and the 11-byte pad after the last ret (0x00075DD5) is emitted, both as in
            // retail; without it base and index are swapped and the pad is missing.
            for (int pass = 0; pass < 1; pass++)
                func_00024620(0, 0.083333336f);
            func_00011BE0(this);
            func_00011C20(child);
        }
        break;
    }
}
