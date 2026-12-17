struct Game {
    void func_000127C0(int index, unsigned int value);
};

extern Game *data_0022FCE0;
extern int data_00251F20;

void func_00024620(unsigned int color, float step);
int func_00119540(int group, int index, void *position);
void func_00117350(int first, int second);

struct Entry_00251DE4 {
    unsigned int held;
    unsigned int pressed;
    char unknown_08[8];
    float stickX;
    float stickY;
    char unknown_18[0x28];
};

extern Entry_00251DE4 data_00251DE4[];

struct Motion_0005F060 {
    short unknown_00;
    short frames;
};

struct Object_0007C250 {
    char unknown_00[0x44];
    int step;
    char unknown_48[4];
    unsigned int time;
    int skipped;
    int selection;
    char unknown_58[4];
    float frame;
    char unknown_60[4];
    int repeatDir;
    unsigned int repeatTime;
    int tick;
    int confirmed;
    int hasContinue;
    char unknown_78[8];
    Motion_0005F060 **motion;

    int func_0007D970();
    void func_0007DBD0();
};

static __forceinline bool StickUp_0007DBD0()
{
    for (unsigned int i = 0; i < 4; i++) {
        if (data_00251DE4[i].stickY <= -0.5f) {
            return true;
        }
    }
    return false;
}

static __forceinline bool StickDown_0007DBD0()
{
    for (unsigned int i = 0; i < 4; i++) {
        if (data_00251DE4[i].stickY >= 0.5f) {
            return true;
        }
    }
    return false;
}

// Title menu input handler: cycles selection up/down across 3 items (skipping item 1 when hasContinue is 0) with a
// 10-frame hold repeat; on confirm (pressed & 5) records the pad port, fades out and enters step 7; after 600 idle
// frames enters step 5 at the motion's last frame.
void Object_0007C250::func_0007DBD0()
{
    tick++;
    if ((data_00251DE4[0].held & 0x1000) || (data_00251DE4[1].held & 0x1000) ||
        (data_00251DE4[2].held & 0x1000) || (data_00251DE4[3].held & 0x1000) || StickUp_0007DBD0()) {
        if (repeatDir == 1 && ++repeatTime <= 10) {
            return;
        }
        selection--;
        if (selection < 0) {
            selection = 2;
        }
        if (hasContinue == 0 && selection == 1) {
            selection = 0;
        }
        time = 0;
        repeatDir = 1;
        repeatTime = 0;
        func_00119540(8, 3, 0);
    } else if ((data_00251DE4[0].held & 0x2000) || (data_00251DE4[1].held & 0x2000) ||
               (data_00251DE4[2].held & 0x2000) || (data_00251DE4[3].held & 0x2000) || StickDown_0007DBD0()) {
        if (repeatDir == 2 && ++repeatTime <= 10) {
            return;
        }
        selection++;
        if (selection >= 3) {
            selection = 0;
        }
        if (hasContinue == 0 && selection == 1) {
            selection = 2;
        }
        time = 0;
        repeatDir = 2;
        repeatTime = 0;
        func_00119540(8, 3, 0);
    } else if ((data_00251DE4[0].pressed & 5) || (data_00251DE4[1].pressed & 5) ||
               (data_00251DE4[2].pressed & 5) || (data_00251DE4[3].pressed & 5)) {
        for (unsigned int i = 0; i < 4; i++) {
            if (data_00251DE4[i].pressed & 5) {
                data_00251F20 = i;
                break;
            }
        }
        step = 7;
        data_0022FCE0->func_000127C0(0, 0xe);
        data_0022FCE0->func_000127C0(0x1cc, selection);
        repeatDir = 0;
        func_00024620(0xff000000, 1.0f / 60.0f);
        func_00119540(8, 0, 0);
        confirmed = 1;
        func_00117350(0x1e, 0);
    } else {
        if (time++ >= 0x258) {
            step = 5;
            func_0007D970();
            time = 0;
            frame = (*motion)->frames - 1.0f;
        }
        repeatDir = 0;
    }
}
