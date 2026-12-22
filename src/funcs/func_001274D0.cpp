// The device type the XPP library's func_001BD5FF counts (it reports one bit per port); it lies in a code section.
extern char data_001BC860[];

// One controller's state (0x40 bytes); +0 holds the buttons pressed this frame.
struct Entry_00251DE8 {
    unsigned char flags;
    char unknown_01[0x3];
    unsigned char flags_4;
    char unknown_05[0x3b];
};

extern Entry_00251DE8 data_00251DE8[];
extern int data_00251F20;

unsigned long __stdcall func_001BD5FF(void *type);

struct Object_00120420 {
    char unknown_0000[0x1e0];
    int busy;

    void func_001274D0();
};

static inline void func_fill(unsigned long *ports, unsigned long value)
{
    for (unsigned int i = 0; i < 4; i++) {
        ports[i] = value;
    }
}

static inline int func_missing(unsigned long *ports)
{
    int missing = 0;
    for (unsigned int i = 0; i < 4; i++) {
        if (!ports[i]) {
            missing++;
        }
    }
    return missing;
}

// While busy is 0 or 1, checks that the current controller (data_00251F20) is still plugged in: busy 0 when it is,
// 1 when it is not. At 2, waits for bit 0 of that controller's +4 flags and then clears busy.
void Object_00120420::func_001274D0()
{
    unsigned long mask = func_001BD5FF((void *)data_001BC860);
    switch ((unsigned int)busy) {
    case 0:
    case 1: {
        unsigned long ports[4];
        func_fill(ports, 1);
        switch (data_00251F20) {
        case 0:
            ports[0] = mask & 1;
            break;
        case 1:
            ports[1] = mask & 2;
            break;
        case 2:
            ports[2] = mask & 4;
            break;
        case 3:
            ports[3] = mask & 8;
            break;
        }
        int missing = func_missing(ports);
        if (missing == 0) {
            busy = 0;
        } else {
            // FAKEMATCH: both arms are the same. They keep the other paths' returns on the epilogue after this store
            // (0x1274F2 `jne 0x12757B`, 0x127506 `je 0x12757B`); one plain store sends them to the nearer epilogue
            // at 0x127512.
            if (missing > 2) {
                busy = 1;
            } else {
                busy = 1;
            }
        }
        break;
    }
    case 2:
        if (data_00251DE8[data_00251F20].flags_4 & 1) {
            busy = 0;
        }
        break;
    }
}
