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

// The node 0xFBFD0 builds (table 0x1D1B68); entry 4 of data_0021FDA8 is this.
struct Object_000FBFD0 : Node {
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);

    char unknown_040[0x34];
    float shadowAlpha;
    float value_78;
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

    void func_000FCB40();
};

// Entry 4 of data_0021FDA8, by the state at 0x94: 0 resets (alpha 1, 0x78 -1) and goes on as 1; 1 counts 30 frames; 2
// loops the motion at 0x80 for 45 frames and switches to the one at 0x88; 3 fades the shadow in (0.05 a frame) until
// frame 65; 4 reports 1 through the pointer at 0x9c; 5 moves on when it counts down a positive delay at 0xa0; 6 fades
// the shadow and the alpha out; 7 unlinks the node. States 3 to 5 keep looping the motion.
void Object_000FBFD0::func_000FCB40()
{
    switch (state) {
    case 0:
        timer = 0;
        shadowAlpha = 0.0f;
        alpha = 1.0f;
        value_78 = -1.0f;
        time = 0.0f;
        state = 1;
    case 1:
        time += 1.0f;
        if (++timer >= 30) {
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
