/* sym: ?func_00011C90@Object_00110830@@UAEXXZ = 0x00110890 */
/* const: 0x10000 */
struct Node {
    Node(Node *owner, int id, unsigned int flags);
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
    char unknown_34[0x10];
};

// The owner: its flags at +0xb0.
struct Owner_00110890 {
    char unknown_00[0xb0];
    unsigned int flags;
};

struct Object_00110830 : Node {
    virtual void func_00011C90();

    char unknown_44[0x8];
    int target[7];
    int shown[7];
    int next[7];
    char unknown_a0[0x1c];
    int digit;
    char unknown_c0[0x68];
    int state;
    unsigned int frames;
    float phase;
    char unknown_134[0x10];
    int value_144;
    int position;
    int turns;
    int length;
};

void func_001087D0(int handle, unsigned int count, int *values, int value);

extern float data_001F8B5C;

// Slot 1: rolls a seven-digit counter up to the value at +0x144: once the owner sets flag 0x800000 it splits the
// value into +0x4c (counting its digits at +0x150), then every 5 frames steps the shown digit (+0xbc, with the next
// one at +0x84) and, after a full turn, fixes the digit at +0x148 once it matches, moving left until all are fixed
// (owner flag 0x10000, state 3). State 4 (the owner's flag 0x40000000) shows the value at once.
void Object_00110830::func_00011C90()
{
    Owner_00110890 *owner = (Owner_00110890 *)parent;
    switch (state) {
    case 0:
        state = 1;
    case 1:
        if (owner->flags & 0x800000) {
            position = 6;
            turns = 0;
            digit = 0;
            length = 0;
            func_001087D0(value_144, 7, target, 0);
            for (int i = 6; i >= 0; i--) {
                if (target[i] == -1) {
                    break;
                }
                length++;
            }
            func_001087D0(0, 7, shown, digit);
            func_001087D0(0, 7, next, (digit + 1) % 10);
            frames = 0;
            state = 2;
        }
        break;
    case 2:
        frames++;
        phase = (frames * 0.2f) * (data_001F8B5C * 0.532f);
        if (frames > 4) {
            phase = 0.0f;
            frames = 0;
            if (++digit > 9) {
                digit = 0;
                turns++;
            }
            func_001087D0(0, 7, shown, digit);
            func_001087D0(0, 7, next, (digit + 1) % 10);
            if (turns > 0 && shown[position] == target[position]) {
                if (--position < 0) {
                    owner->flags |= 0x10000;
                    position = 0;
                    state = 3;
                }
                turns = 0;
            }
            for (int j = 6; j >= position; j--) {
                shown[j] = target[j];
                next[j] = target[j];
            }
            for (int k = 0; k < 7; k++) {
                if (next[k] == shown[k]) {
                    next[k] = -1;
                }
            }
        }
        break;
    case 4:
        func_001087D0(value_144, 7, shown, 0);
        for (int k = 0; k < 7; k++) {
            next[k] = -1;
        }
        owner->flags |= 0x10000;
        state = 3;
        break;
    case 3:
        break;
    }
    if (owner->flags & 0x40000000) {
        state = 4;
    }
}
