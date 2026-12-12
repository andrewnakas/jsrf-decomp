/* sym: ?func_00011C90@Object_000FB530@@UAEXXZ = 0x000FB9F0 */
/* sym: ??0Object_000F96A0@@QAE@PAUNode@@HIHHIPBDHHHH@Z = 0x000F96A0 */
/* sym: ??0Object_000FF9B0@@QAE@PAUNode@@HIH@Z = 0x000FF8E0 */

struct Game {
    void *func_000128C0(int id);
    int func_000128E0(int first, int last);
};

extern Game *data_0022FCE0;

struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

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

struct Object_000F96A0 : Node {
    Object_000F96A0(Node *owner, int id, unsigned int flags, int x, int y, unsigned int color, const char *text,
                    int first, int second, int third, int last);

    char unknown_40[0x164];
};

struct Object_000FF9B0 : Node {
    Object_000FF9B0(Node *owner, int id, unsigned int flags, int value);

    char unknown_40[0x30];
};

struct Object_000FDF30 {
    void func_000FE160(int index);
    void func_000FE370(int index);
    int func_000FE480(int index);
};

struct Line_000FA780 {
    int type;
    int param1;
    int param2;
    unsigned int count;
    const char *text;
};

struct Object_000FDDC0 : Node {
    virtual ~Object_000FDDC0();
    virtual void func_00011C90();

    char unknown_040[0x3c];
    int lineIndex;
    unsigned int flags_80;
    char unknown_084[0x10];
};

struct Object_000FB530 : Object_000FDDC0 {
    virtual ~Object_000FB530();
    virtual void func_00011C90();

    unsigned int state;
    char unknown_098[0x1c];
    char *text;
    unsigned int count;
    int posHalf;
    int nameId;
    int extraId;
    unsigned int timer;
    int textId;
    int nextIndex;
    unsigned int nextCount;
    int nextFirst;
    int nextSecond;
    int soundHandle;

    int func_000FB5C0(int index);
    void func_000FB680(int name);
};

// File-static in retail: only 0xFB550, 0xFB5C0, 0xFB680, 0xFB870 and 0xFB9F0 (one source file) refer to it.
static Line_000FA780 *data_0025889C;
extern int data_0021FD78;
extern int data_0021FD7C;
extern int data_0021C510[];

void func_001166B0(int value);
void func_00117140(int sound);
int func_001168D0();
int func_00118710(int handle);
int func_00119540(int group, int index, void *position);
int func_000FB280(unsigned int index);
int func_000FB2A0(unsigned int index);
int func_000FB2C0(unsigned int index);
int func_000FB2E0(unsigned int index);

// Slot 1 update state machine (states 0..8) for Object_000FB530 dialogue/voice lines:
// plays speech/SE for the current line, spawns the text (Object_000F96A0) and portrait (Object_000FF9B0)
// children, tracks playback completion, handles queued line transitions, and unlinks when finished.
void Object_000FB530::func_00011C90()
{
    switch (state) {
    case 0:
        if (data_0025889C[lineIndex].type == 1) {
            state = 2;
        } else {
            func_001166B0(1);
            func_00117140(data_0025889C[lineIndex].param1);
            state = 1;
        }
        break;
    case 1:
        if (func_001168D0() == 2) {
            state = 2;
        }
        break;
    case 2: {
        Line_000FA780 *line = &data_0025889C[lineIndex];
        timer = 0;
        state = 3;
        switch (line->type) {
        case 0:
            func_001166B0(0);
            break;
        case 1:
            soundHandle = func_00119540(line->param2, line->param1, 0);
            break;
        case 2:
            if (posHalf == 1) {
                soundHandle = func_00119540(func_000FB280(nameId), func_000FB2A0(nameId), 0);
            } else if (posHalf == 2) {
                func_001166B0(0);
            }
            break;
        case 3:
            soundHandle = func_00119540(func_000FB280(nameId), func_000FB2A0(nameId), 0);
            break;
        }
        if (text != 0) {
            flags_80 |= 0x20000000;
            textId = data_0022FCE0->func_000128E0(0x1208, 0x1288);
            new Object_000F96A0(this, textId, 4, data_0021FD78, data_0021FD7C, 0xffffff, text, 2, 0, 0,
                                0x20000000);
            new Object_000FF9B0(this, -1, 0x100, 0x13);
        }
        break;
    }
    case 3:
        timer++;
        switch (data_0025889C[lineIndex].type) {
        case 0:
            if (func_001168D0() == 0) {
                state = 5;
            }
            break;
        case 1:
            if (func_00118710(soundHandle) == 0) {
                state = 5;
            }
            break;
        case 2:
            if (posHalf == 1) {
                if (func_00118710(soundHandle) == 0) {
                    func_001166B0(0);
                    state = 4;
                }
            } else if (posHalf == 2) {
                if (func_001168D0() == 0) {
                    soundHandle = func_00119540(func_000FB280(nameId), func_000FB2C0(nameId), 0);
                    state = 4;
                }
            }
            break;
        case 3:
            if (func_00118710(soundHandle) == 0) {
                func_001166B0(0);
                state = 4;
            }
            break;
        }
        if (flags_80 & 0x10000000) {
            flags_80 |= 0x20000000;
        }
        break;
    case 4: {
        timer++;
        int type = data_0025889C[lineIndex].type;
        if (type == 2) {
            if (posHalf == 1) {
                if (func_001168D0() == 0) {
                    state = 5;
                }
            } else if (posHalf == 2) {
                if (func_00118710(soundHandle) == 0) {
                    state = 5;
                }
            }
        } else if (type == 3) {
            if (func_001168D0() == 0) {
                func_00117140(func_000FB2E0(extraId));
                timer = 0x48;
                state = 5;
            }
        }
        if (flags_80 & 0x10000000) {
            flags_80 |= 0x20000000;
        }
        break;
    }
    case 5: {
        void *textNode = data_0022FCE0->func_000128C0(textId);
        Object_000FDF30 *owner = (Object_000FDF30 *)func_00011BD0();
        timer++;
        if (textNode != 0 && owner != 0) {
            int status = owner->func_000FE480(6);
            if (status == 3) {
                if (timer > 0x78 && func_001168D0() == 0) {
                    timer = 0;
                    state = 8;
                }
            } else if (status == 1) {
                timer = 0;
                flags_80 |= 0x20000000;
            } else {
                if (timer > 0xb4 && (flags_80 & 0x10000000)) {
                    flags_80 |= 0x20000000;
                    timer = 0;
                }
            }
        } else {
            state = 8;
        }
        break;
    }
    case 6: {
        Object_000FDF30 *owner = (Object_000FDF30 *)func_00011BD0();
        if (owner != 0) {
            owner->func_000FE160(6);
            state = 7;
        }
        break;
    }
    case 7:
        if (data_0022FCE0->func_000128C0(textId) == 0 && func_001168D0() == 0) {
            lineIndex = nextIndex;
            nameId = data_0021C510[nextFirst];
            extraId = nextSecond;
            count = nextCount;
            text = 0;
            if (data_0025889C[lineIndex].text != 0) {
                func_000FB680(nameId);
            }
            posHalf = func_000FB5C0(lineIndex);
            state = 0;
            flags_80 &= ~0x88000000;
        }
        break;
    case 8: {
        Object_000FDF30 *owner = (Object_000FDF30 *)func_00011BD0();
        owner->func_000FE370(6);
        func_00011BE0(this);
        func_00011C20(child);
        break;
    }
    }
}
