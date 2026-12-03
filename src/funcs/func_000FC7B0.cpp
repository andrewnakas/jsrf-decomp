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

    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
};


// A motion: its frame count at 0x2.
struct Motion_0005F060 {
    short unknown_00;
    short frames;
};

// The node 0xFBFD0 builds (table 0x1D1B68); entry 3 of data_0021FDA8 is this.
struct Object_000FBFD0 : Node {
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);

    char unknown_040[0x1c];
    unsigned int flags_5c;
    char unknown_060[0x14];
    float shadowAlpha;
    float pulse;
    void *model;
    Motion_0005F060 *motion;
    char unknown_084[4];
    Motion_0005F060 *nextMotion;
    float time;
    float alpha;
    int state;
    unsigned int timer;
    int *result;
    int delay;

    void func_000FC7B0();
};

// Entry 3 of data_0021FDA8: as entry 5 (func_000FCE20), but without a model at 0x7c it starts at state 3 (frame 45),
// state 3 plays no shadow motion, and in state 5 with flag bit 30 at 0x5c the shadow alpha and the alpha pulse by the
// step at 0x78 (1/30 of it a frame), which turns at 0 and 1; state 5 moves on when it counts down a positive delay.
void Object_000FBFD0::func_000FC7B0()
{
    switch (state) {
    case 0:
        timer = 0;
        shadowAlpha = 0.0f;
        alpha = 0.0f;
        pulse = -1.0f;
        time = 0.0f;
        if (model) {
            state = 1;
        } else {
            timer = 45;
            state = 3;
        }
    case 1:
        alpha += 1.0f / 30.0f;
        if (alpha >= 1.0f) {
            alpha = 1.0f;
        }
        time += 1.0f;
        if (++timer >= 30) {
            alpha = 1.0f;
            state = 2;
        }
        break;
    case 2:
        time += 1.0f;
        if (time > motion->frames - 1.0f) {
            time = 0.0f;
        }
        if (++timer >= 45) {
            state = 3;
            motion = nextMotion;
            time = 0.0f;
        }
        break;
    case 3:
        shadowAlpha += 0.05f;
        if (motion) {
            time += 1.0f;
            if (time > motion->frames - 1.0f) {
                time = 0.0f;
            }
        }
        if (++timer >= 65) {
            shadowAlpha = 1.0f;
            state = 4;
        }
        break;
    case 4:
        if (motion) {
            time += 1.0f;
            if (time > motion->frames - 1.0f) {
                time = 0.0f;
            }
        }
        if (result) {
            *result = 1;
        }
        state = 5;
        break;
    case 5:
        if (motion) {
            time += 1.0f;
            if (time > motion->frames - 1.0f) {
                time = 0.0f;
            }
        }
        if (flags_5c & 0x40000000) {
            float step = pulse * (1.0f / 30.0f);
            shadowAlpha += step;
            alpha += step;
            if (pulse < 0.0f) {
                if (shadowAlpha <= 0.0f) {
                    pulse *= -1.0f;
                }
            } else if (shadowAlpha >= 1.0f) {
                pulse *= -1.0f;
            }
        }
        if (delay > 0 && --delay >= 0) {
            state = 6;
        }
        break;
    case 6:
        shadowAlpha -= 0.05f;
        if (shadowAlpha <= 0.0f) {
            shadowAlpha = 0.0f;
        }
        alpha -= 0.05f;
        if (alpha <= 0.0f) {
            alpha = 0.0f;
        }
        if (shadowAlpha == 0.0f && alpha == 0.0f) {
            state = 7;
        }
        break;
    case 7:
        func_00011BE0(this);
        func_00011C20(child);
        break;
    }
}
