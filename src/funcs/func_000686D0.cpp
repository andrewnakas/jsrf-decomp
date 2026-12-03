struct Page_000685E0 {
    int unknown_00;
    int count;
    int current;
    int unknown_0c;
};

struct Entry_000685E0 {
    int unknown_00;
    int unknown_04;
    int enabled;
    int unknown_0c;
    int unknown_10;
    int right;
    int up;
    int down;
};

struct Object_00067980 {
    char unknown_000[0xa8];
    int mode;
    char unknown_0ac[0x290];
    Page_000685E0 *pages;
    Entry_000685E0 *entries0;
    Entry_000685E0 *entries1;

    void func_000686D0();
};

// Moves the menu cursor down in Object_00067980 for mode 0 (grid graph with fallback scan) or mode 1 (wrapping list).
void Object_00067980::func_000686D0()
{
    switch (mode) {
    case 0: {
        int cur = pages[0].current;
        int next = entries0[cur].down;
        while (!entries0[next].enabled) {
            next = entries0[next].down;
        }
        if (next == cur) {
            int alt = entries0[(next != 0) ? entries0[cur].down : 2].right;
            while (!entries0[alt].enabled) {
                alt = entries0[alt].right;
                if (next != 0) {
                    if (alt == entries0[cur].up) {
                        alt = -1;
                        break;
                    }
                } else {
                    if (alt == entries0[2].right) {
                        alt = -1;
                        break;
                    }
                }
            }
            if (alt != -1) {
                pages[0].current = alt;
                break;
            }
        }
        pages[0].current = next;
        break;
    }
    case 1: {
        int next = pages[1].current + 1;
        if (next >= pages[1].count) {
            next = 0;
        }
        while (!entries1[next].enabled) {
            next++;
            if (next >= pages[1].count) {
                next = 0;
            }
        }
        pages[1].current = next;
        break;
    }
    }
}
