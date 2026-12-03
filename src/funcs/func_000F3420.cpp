struct Owner_000F2AA0 {
    char unknown_00[0xa4];
    unsigned int flags;
};

struct Motion_0005F060 {
    short unknown_00;
    short frames;
};

// The motions of the body.
struct Set_000F2AA0 {
    char unknown_00[8];
    Motion_0005F060 *motions[4];
};

// The body at 0x80 (an Object_000F1820).
struct Body_000F2AA0 {
    char unknown_00[0x84];
    Set_000F2AA0 *set;
    Motion_0005F060 *motions[4];
    char unknown_98[0x1c];
    float ends[4];
};

struct Object_000F2AA0 {
    int unknown_00;
    Owner_000F2AA0 *owner;
    int state;
    int timer;
    char unknown_10[8];
    int busy[4];
    char unknown_28[8];
    unsigned int count;
    int value_34;
    char unknown_38[0x48];
    Body_000F2AA0 *body;

    void func_000F2420(int index, int value);
    void func_000F2970(int index, int value);
    // Part `index` of the body takes its motion from the set (its end frame too when busy is 2) and is marked 3.
    __forceinline void Settle(int index)
    {
        if (busy[index]) {
            body->motions[index] = body->set->motions[index];
            if (busy[index] == 2) {
                body->ends[index] = body->motions[index]->frames - 1.0f;
            }
            busy[index] = 3;
        }
    }
    void func_000F3420();
};

// A handler of the table at 0x21B0F0 (entry at 0x21B138): while the timer runs, func_000F2420 on parts 0 to 2 (or 1
// to 3 once the count is set). When it runs out the first time, parts 0 to 2 settle, the count becomes 1, +0x34 3 and
// the state 15, and parts 1 to 3 get func_000F2970(part, 0); after that all four parts settle and the state is 19.
void Object_000F2AA0::func_000F3420()
{
    if (--timer <= 0) {
        if (!count) {
            count = 1;
            state = 0xf;
            value_34 = 3;
            Settle(0);
            Settle(1);
            Settle(2);
            func_000F2970(1, 0);
            func_000F2970(2, 0);
            func_000F2970(3, 0);
        } else {
            state = 0x13;
            Settle(0);
            Settle(1);
            Settle(2);
            Settle(3);
        }
    } else if (!count) {
        func_000F2420(0, 0);
        func_000F2420(1, 0);
        func_000F2420(2, 0);
    } else {
        func_000F2420(1, 0);
        func_000F2420(2, 0);
        func_000F2420(3, 0);
    }
}
