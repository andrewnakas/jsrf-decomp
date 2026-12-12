/* sym: ?func_00011C90@Object_000FAB60@@UAEXXZ = 0x000FADA0 */
struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);

    Node *func_00011BD0();
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);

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

// An entry of the 0x14-byte table the global points at: what the line plays (0 nothing, 1 a sound, 2 a voice by
// mode, 3 a voice and a track), the two numbers of a sound, its count and whether it waits for the text.
struct Line_000FA780 {
    int kind;
    int first;
    int second;
    unsigned int count;
    int timed;
};

// Object 0x1165 (constructor func_000FE740, destructor func_000FDF30).
struct Object_000FDF30 {
    void func_000FE370(int index);
};

// The child of Object_000FDDC0 whose table is at 0x1D08E0 (func_000FDFB0 creates it as entry 6
// of object 0x1165).
struct Object_000FAB60 : Node {
    virtual ~Object_000FAB60();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);

    int func_000FA7E0(int index);
    float func_000FA8A0(int key);

    char unknown_044[0x38];
    int index;
    char unknown_080[0x14];
    int state;
    char unknown_098[0x10];
    unsigned int rounds;
    char unknown_0ac[0xc];
    void *text;
    unsigned int count;
    char unknown_0c0[4];
    float width;
    float speed;
    float progress;
    char unknown_0d0[0x10];
    int mode;
    int key;
    int track;
    int nextIndex;
    unsigned int nextCount;
    int nextKey;
    int nextTrack;
};

// File-static in retail: only 0xFA780, 0xFA7E0, 0xFA8A0, 0xFAB60 and 0xFADA0 (one source file) refer to it.
static Line_000FA780 *data_00258898;
extern int data_0021C510[];

int func_000FB280(unsigned int index);
int func_000FB2A0(unsigned int index);
int func_000FB2C0(unsigned int index);
int func_000FB2E0(unsigned int index);
float func_0014CCA0(float value, float low, float high);
void func_001166B0(int value);
int func_001168D0();
void func_00117140(int sound);
int func_00118750(int id, unsigned int index);
int func_00119540(int group, int index, void *position);

// Slot 1: plays the line `index` of the table at 0x00258898 step by step (state at 0x94): 0 starts its music, 1 waits
// for it, 2 starts the sound or voice, 3 and 4 wait for it to end while the progress at 0xcc runs (each time it
// passes 1 counts a round), 5 waits for the rounds, 6 fades out, 7 takes the next line (0xec..0xf8), 8 closes the
// window through object 0x1165 and drops the node.
void Object_000FAB60::func_00011C90()
{
    switch (state) {
    case 0:
        rounds = 0;
        if (data_00258898[index].kind != 1) {
            func_001166B0(1);
            func_00117140(data_00258898[index].first);
            state = 1;
            return;
        }
        state = 2;
        return;
    case 1:
        if (func_001168D0() == 2) {
            state = 2;
        }
        return;
    case 2: {
        Line_000FA780 *line = &data_00258898[index];
        state = 3;
        switch (line->kind) {
        case 0:
            func_001166B0(0);
            return;
        case 1:
            func_00119540(line->second, line->first, 0);
            return;
        case 2:
            if (mode == 1) {
                func_00119540(func_000FB280(key), func_000FB2A0(key), 0);
            } else if (mode == 2) {
                func_001166B0(0);
            }
            return;
        case 3:
            func_00119540(func_000FB280(key), func_000FB2A0(key), 0);
            return;
        }
        return;
    }
    case 3: {
        Line_000FA780 *line = &data_00258898[index];
        switch (line->kind) {
        case 0:
            if (func_001168D0() == 0) {
                state = 5;
            }
            break;
        case 1:
            if (func_00118750(line->second, line->first) == 0) {
                state = 5;
            }
            break;
        case 2:
            if (mode == 1) {
                if (func_00118750(func_000FB280(key), func_000FB2A0(key)) == 0) {
                    func_001166B0(0);
                    state = 4;
                }
            } else if (mode == 2) {
                if (func_001168D0() == 0) {
                    func_00119540(func_000FB280(key), func_000FB2C0(key), 0);
                    state = 4;
                }
            }
            break;
        case 3:
            if (func_00118750(func_000FB280(key), func_000FB2A0(key)) == 0) {
                func_001166B0(0);
                state = 4;
            }
            break;
        }
        progress += speed;
        if (progress > 1.0f) {
            progress = 0.0f;
            rounds++;
        }
        if ((func_001168D0() == 0 && rounds >= 1) || rounds > 2) {
            state = 8;
        }
        return;
    }
    case 4: {
        int kind = data_00258898[index].kind;
        if (kind == 2) {
            if (mode == 1) {
                if (func_001168D0() == 0) {
                    state = 5;
                }
            } else if (mode == 2) {
                if (func_00118750(func_000FB280(key), func_000FB2C0(key)) == 0) {
                    state = 5;
                }
            }
        } else if (kind == 3) {
            if (func_001168D0() == 0) {
                func_00117140(func_000FB2E0(track));
                state = 5;
            }
        }
    }
    case 5:
        progress += speed;
        if (progress > 1.0f) {
            progress = 0.0f;
            rounds++;
        }
        if ((func_001168D0() == 0 && rounds >= 1) || rounds > 2) {
            state = 8;
        }
        return;
    case 8: {
        Object_000FDF30 *owner = (Object_000FDF30 *)func_00011BD0();
        owner->func_000FE370(6);
        func_00011BE0(this);
        func_00011C20(child);
        return;
    }
    case 6:
        progress += (1.0f - progress) * 0.5f;
        if (func_001168D0() == 0 && progress > 0.98f) {
            state = 7;
        }
        return;
    case 7: {
        if (text) {
            operator delete(text);
            text = 0;
        }
        index = nextIndex;
        count = nextCount;
        key = data_0021C510[nextKey];
        track = nextTrack;
        text = 0;
        float extra = 0.0f;
        if (data_00258898[index].timed) {
            extra = func_000FA8A0(key);
        }
        width = extra + 475.0f;
        speed = 1.0f / func_0014CCA0(extra, 130.0f, 260.0f);
        progress = 0.0f;
        nextKey = 0;
        nextCount = 0;
        nextIndex = 0;
        mode = func_000FA7E0(index);
        state = 0;
        return;
    }
    }
}
