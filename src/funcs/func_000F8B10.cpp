/* sym: ?func_00011C90@Object_000F96A0@@UAEXXZ = 0x000F8B10 */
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
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
};


// One line of the text (0x114 bytes): its kind at 0x100 and the lines to step at 0x104.
struct Line_000F8930 {
    char text[0x100];
    int kind;
    int step;
    int alternate;
    char unknown_10c[8];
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
    virtual ~Object_000F96A0();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_6();
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C80_4(int argument);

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
    unsigned int value_174;
    unsigned int limit_178;
    char unknown_17c[4];
    int first;
    int second;
    int answer;
    int *answers;
    char unknown_190[0xc];
    int fade;
    int skippable;

    void func_000F8360();
    int func_000F8700(int line);
    void func_000F8930();
    void func_000F86A0();

    int choice() const
    {
        return second;
    }
};

// The four controller ports (64 bytes each): flags first.
struct Entry_00251DE8 {
    unsigned char flags;
    char unknown_01[0x33];
    int unknown_34;
    char unknown_38[8];
};

extern Entry_00251DE8 data_00251DE8[];

// Whether any of the four ports has one of the flags in `mask`.
#define ANY_PORT(mask) \
    ((data_00251DE8[0].flags & (mask)) || (data_00251DE8[1].flags & (mask)) || (data_00251DE8[2].flags & (mask)) || \
     (data_00251DE8[3].flags & (mask)))

// The text box's update, by mode (0x170): 0 resets and shows the first line (like func_000F8930), then 1 waits for
// bit 29 of the parent's flags; 2 shows a character every limit (0x178) + 1 frames (bit 31 of 0x44 ends the line ->
// mode 3) and, when skipping is allowed (0x1a0), port flag 4 shows the rest (func_000F86A0); 3 builds the choice
// (Object_000F98B0) when the next line is of kind 1, else mode 4; 4 marks the parent (bits 25, 24 at the end),
// lets port flag 4 go on (func_000F8930) and moves a kind 3 line on after 60 frames; 6 follows the answer (0x180 /
// 0x184: the step or the alternate step of the next line, recorded in 0x18c[0x188]); 7 fades 0x19c out, then 8
// takes the box out. Afterwards bit 27 of the parent's flags forces mode 7 and bit 26 moves on a line.
void Object_000F96A0::func_00011C90()
{
    Object_000FDDC0 *owner = (Object_000FDDC0 *)func_00011BD0();
    switch (mode) {
    case 0:
        answer = 0;
        current = 0;
        length = 0;
        value_174 = 0;
        position = 0;
        fade = 0xff;
        switch (lines[current].kind) {
        case 0:
        case 3:
            func_000F8360();
            next = current + lines[current].step;
            break;
        case 2:
            current = func_000F8700(current);
            func_000F8360();
            next = current + lines[current].step;
            break;
        }
        mode = 2;
    case 1:
        if (owner->flags_80 & 0x20000000) {
            mode = 2;
            owner->flags_80 &= 0xcfffffff;
        }
        break;
    case 2:
        if (++value_174 > limit_178) {
            value_174 = 0;
            func_000F8360();
            if (state & 0x80000000) {
                mode = 3;
            }
        }
        if (skippable != 0 && ANY_PORT(4)) {
            func_000F86A0();
            mode = 3;
        }
        break;
    case 3: {
        unsigned int following = current + lines[current].step;
        if (lines[following].kind != 1) {
            value_174 = 0;
            mode = 4;
        } else {
            new Object_000F98B0(this, -1, 0x100, &first, &second, 0, 0, 0);
            mode = 6;
        }
        break;
    }
    case 4:
        owner->flags_80 |= 0x2000000;
        if (lines[next].kind == 4 || next > count) {
            owner->flags_80 |= 0x1000000;
        }
        if (skippable != 0) {
            owner->func_000FDDF0(1);
            if (ANY_PORT(4)) {
                func_000F8930();
            }
        }
        if (lines[current].kind == 3) {
            if (++value_174 > 0x3c) {
                func_000F8930();
            }
        }
        break;
    case 5:
        break;
    case 6:
        if (first == 1) {
            unsigned int line = current + lines[current].step;
            if (choice() == 0) {
                current = lines[line].step + line;
                if (answers != 0) {
                    answers[answer] = 1;
                }
            } else {
                current = lines[line].alternate + line;
                if (answers != 0) {
                    answers[answer] = 0;
                }
            }
            answer++;
            length = 0;
            value_174 = 0;
            position = 0;
            state &= 0x7fffffff;
            switch (lines[current].kind) {
            case 0:
            case 3:
                func_000F8360();
                next = current + lines[current].step;
                owner->flags_80 |= 0x10000000;
                mode = 1;
                break;
            case 2:
                line = current;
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
            case 4:
                mode = 7;
                break;
            }
        }
        break;
    case 7:
        fade -= 10;
        if (fade < 0) {
            fade = 0;
            mode = 8;
        }
        break;
    case 8:
        owner->flags_80 |= 0x80000000;
        func_00011BE0(this);
        func_00011C20(child);
        break;
    }
    if ((owner->flags_80 & 0x8000000) && mode != 8) {
        mode = 7;
    }
    if (owner->flags_80 & 0x4000000) {
        owner->flags_80 &= 0xfbffffff;
        func_000F8930();
    }
}
