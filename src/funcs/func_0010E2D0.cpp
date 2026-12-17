/* sym: ?func_00011C90@Object_0010E2C0@@UAEXXZ = 0x0010E2D0 */
struct Game {
    void func_000127C0(int index, unsigned int value);
};

extern Game *data_0022FCE0;

void func_00117140(int sound);
int func_001168D0();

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

struct Object_00107FE0 {
    void func_001077C0(int index);
};

// A direct child of Node (table 0x1D23B0, constructor func_0010E120, destructor func_0010E2C0).
struct Object_0010E2C0 : Node {
    virtual ~Object_0010E2C0();
    virtual void func_00011C90();

    int unknown_040;
    unsigned int flag_44;
    char unknown_048[0x10];
    unsigned int kind;
    char unknown_05c[0x20];
    int values_7c[4];
    float alphas[4];
    float scales[4];
    int current;
    unsigned int state;
    unsigned int timer;

    __forceinline void stepAnimation()
    {
        timer++;
        switch (kind) {
        case 0:
            if (timer == 240) {
                data_0022FCE0->func_000127C0(0x1b4, 0);
            }
            alphas[current] += 1.0f / 60.0f;
            if (alphas[current] >= 1.0f) {
                alphas[current] = 1.0f;
            }
            scales[current] -= 1.0f / 60.0f;
            if (scales[current] <= 0.0f) {
                current++;
                if (current > 3) {
                    current = 3;
                    state = 4;
                }
            }
            for (int i = 0; i < current; i++) {
                alphas[i] -= 1.0f / 30.0f;
                if (alphas[i] < 0.0f) {
                    alphas[i] = 0.0f;
                }
            }
            break;
        case 1:
        case 2:
            alphas[current] += 1.0f / 30.0f;
            if (alphas[current] >= 1.0f) {
                alphas[current] = 1.0f;
            }
            scales[current] -= 1.0f / 30.0f;
            if (scales[current] <= 0.0f) {
                timer = 0;
                state = 3;
            }
            break;
        }
    }
};

// Slot 1: 6-state countdown/banner animation state machine (init, wait for sound 2 via func_001168D0, fade/scale
// sequence by kind 0..2, 60-frame hold, fade-out, and notify parent func_001077C0(0x11) + unlink).
void Object_0010E2C0::func_00011C90()
{
    switch (state) {
    case 0:
        timer = 0;
        for (int i = 0; i < 4; i++) {
            alphas[i] = 0.0f;
            values_7c[i] = 0;
            scales[i] = 1.0f;
        }
        if (kind != 0) {
            state = 2;
        } else {
            state = 1;
            func_00117140(1);
        }
    case 1:
        if (func_001168D0() != 2) {
            break;
        }
        state = 2;
        stepAnimation();
        break;
    case 2:
        stepAnimation();
        break;
    case 3:
        timer++;
        if (timer >= 60) {
            state = 4;
        }
        break;
    case 4:
        alphas[current] -= 1.0f / 30.0f;
        if (alphas[current] <= 0.0f) {
            alphas[current] = 0.0f;
            state = 5;
        }
        break;
    case 5:
        if (flag_44 & 0x80000000) {
            Object_00107FE0 *owner = (Object_00107FE0 *)func_00011BD0();
            if (owner) {
                owner->func_001077C0(0x11);
            }
        }
        func_00011BE0(this);
        func_00011C20(child);
        break;
    }
}
