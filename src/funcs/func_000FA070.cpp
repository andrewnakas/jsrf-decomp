extern unsigned int data_00251EE4;
extern unsigned int data_00251EE8;
extern float data_00251EF4;

int func_00119540(int group, int index, void *position);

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

    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
};

// The child of Node whose table is at 0x1D08A0 (constructor func_000F98B0).
struct Object_000F98B0 : Node {
    char unknown_040[0x20];
    int *first;
    int *second;
    char unknown_068[0x30];
    int downHold;
    int downRepeat;
    int upHold;
    int upRepeat;
    char unknown_0a8[0x10];
    int stickDownHold;
    int stickDownRepeat;
    int stickUpHold;
    int stickUpRepeat;

    void func_000FA070();
};

// Handles single-controller dialog input: A/Start (0x5) confirms and closes with sound (8,1); B/Back (0xa) sets
// *second = 1, confirms and closes with sound (8,2); d-pad and stick Y toggle *second between 0 and 1 with repeat.
void Object_000F98B0::func_000FA070()
{
    if (!(data_00251EE8 & 5)) {
        if (!(data_00251EE8 & 0xa)) {
            if (data_00251EE8 & 0x4000) {
                (*second)--;
                if (*second < 0) {
                    *second = 1;
                }
                func_00119540(8, 8, 0);
            }
            if (data_00251EE4 & 0x4000) {
                upHold++;
                if (upHold > upRepeat) {
                    (*second)--;
                    if (*second < 0) {
                        *second = 1;
                    }
                    func_00119540(8, 8, 0);
                    upHold = 0;
                    upRepeat--;
                    if (upRepeat < 10) {
                        upRepeat = 10;
                    }
                }
            } else {
                upHold = 0;
                upRepeat = 15;
            }
            if (data_00251EF4 <= -0.5f) {
                if (stickUpHold == -1) {
                    stickUpHold = 0;
                    (*second)--;
                    if (*second < 0) {
                        *second = 1;
                    }
                    func_00119540(8, 8, 0);
                } else {
                    stickUpHold++;
                    if (stickUpHold > stickUpRepeat) {
                        (*second)--;
                        if (*second < 0) {
                            *second = 1;
                        }
                        func_00119540(8, 8, 0);
                        stickUpHold = 0;
                        stickUpRepeat--;
                        if (stickUpRepeat < 10) {
                            stickUpRepeat = 10;
                        }
                    }
                }
            } else {
                stickUpHold = -1;
                stickUpRepeat = 15;
            }
            if (data_00251EE8 & 0x8000) {
                (*second)++;
                if (*second >= 2) {
                    *second = 0;
                }
                func_00119540(8, 8, 0);
            }
            if (data_00251EE4 & 0x8000) {
                downHold++;
                if (downHold > downRepeat) {
                    (*second)++;
                    if (*second >= 2) {
                        *second = 0;
                    }
                    func_00119540(8, 8, 0);
                    downHold = 0;
                    downRepeat--;
                    if (downRepeat < 10) {
                        downRepeat = 10;
                    }
                }
            } else {
                downHold = 0;
                downRepeat = 15;
            }
            if (data_00251EF4 >= 0.5f) {
                if (stickDownHold == -1) {
                    stickDownHold = 0;
                    (*second)++;
                    if (*second >= 2) {
                        *second = 0;
                    }
                    func_00119540(8, 8, 0);
                } else {
                    stickDownHold++;
                    if (stickDownHold > stickDownRepeat) {
                        (*second)++;
                        if (*second >= 2) {
                            *second = 0;
                        }
                        func_00119540(8, 8, 0);
                        stickDownHold = 0;
                        stickDownRepeat--;
                        if (stickDownRepeat < 10) {
                            stickDownRepeat = 10;
                        }
                    }
                }
            } else {
                stickDownRepeat = 15;
                stickDownHold = -1;
            }
        } else {
            *second = 1;
            *first = 1;
            func_00011BE0(this);
            func_00011C20(child);
            func_00119540(8, 2, 0);
        }
    } else {
        *first = 1;
        func_00011BE0(this);
        func_00011C20(child);
        func_00119540(8, 1, 0);
    }
}
