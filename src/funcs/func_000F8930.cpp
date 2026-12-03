/* sym: ??0Object_000F98B0@@QAE@PAUNode@@HIPAH1HPBDH@Z = 0x000F98B0 */
struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C90_5();
    virtual void func_00011C80_2(int argument);
    virtual void func_00011C90_6();
    virtual void func_00011C90_7();
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C90_9();
    virtual void func_00011C80_4(int argument);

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

    Node *func_00011BD0();
};


// One line of the text (0x114 bytes): its kind at 0x100 and the lines to step at 0x104.
struct Line_000F8930 {
    char text[0x100];
    int kind;
    int step;
    char unknown_108[0xc];
};

// The parent (table 0x1D1BA8): flags at 0x80.
struct Object_000FDDC0 : Node {
    char unknown_040[0x40];
    unsigned int flags_80;

    void func_000FDDF0(int show);
};

// The node 0xF98B0 builds; 0xD8 bytes.
struct Object_000F98B0 : Node {
    Object_000F98B0(Node *owner, int id, unsigned int flags, int *first, int *second, int value, const char *text,
                    int kind);

    char unknown_040[0x98];
};

// A direct child of Node (table 0x1D07B0) that shows its lines of text a character or a code at a time.
struct Object_000F96A0 : Node {
    char unknown_040[4];
    unsigned int state;
    char unknown_048[8];
    Line_000F8930 *lines;
    char unknown_054[0x104];
    unsigned int count;
    unsigned int current;
    unsigned int next;
    char unknown_164[4];
    int length;
    int position;
    int mode;
    int value_174;
    char unknown_178[8];
    int first;
    int second;

    void func_000F8360();
    int func_000F8700(int line);
    void func_000F8930();
};

// Ends the current line and starts the next: past the last line or at a line of kind 4, mode 7. Otherwise steps the
// current line (0x15c) on by its step, clears the buffer state, and by the line's kind: 0 and 3 show it
// (func_000F8360) and set the next line (0x160), 2 first skips the lines func_000F8700 reports, both then set bit 28
// of the parent's flags and mode 1; 1 builds an Object_000F98B0 choice under itself (answers into 0x180 and 0x184)
// and sets mode 6. Then clears bits 24 and 25 of the parent's flags and removes its marker (func_000FDDF0(0)).
void Object_000F96A0::func_000F8930()
{
    Object_000FDDC0 *owner = (Object_000FDDC0 *)func_00011BD0();
    if (lines[next].kind == 4 || next > count) {
        mode = 7;
    } else {
        current += lines[current].step;
        length = 0;
        value_174 = 0;
        position = 0;
        state &= 0x7fffffff;
        unsigned int line = current;
        switch (lines[line].kind) {
        case 0:
        case 3:
            func_000F8360();
            next = current + lines[current].step;
            owner->flags_80 |= 0x10000000;
            mode = 1;
            break;
        case 2:
            current = func_000F8700(line) + line;
            func_000F8360();
            next = current + lines[current].step;
            owner->flags_80 |= 0x10000000;
            mode = 1;
            break;
        case 1:
            new Object_000F98B0(this, -1, 0x100, &first, &second, 0, 0, 0);
            mode = 6;
            break;
        }
    }
    owner->flags_80 &= 0xfcffffff;
    owner->func_000FDDF0(0);
}
