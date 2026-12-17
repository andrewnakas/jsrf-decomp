// A canvas layout seen from its left edge (0x2c bytes): the left and top edges, then the right and bottom edges at
// +0x24 and +0x28.
struct Edges_001308D0 {
    float left;
    float top;
    char unknown_08[0x1c];
    float right;
    float bottom;
};

struct Object_00120420 {
    char unknown_000[0x4c];
    unsigned int frames;
    int pressure;
    char unknown_054[0x174];
    int state;
    int large;
    char unknown_1d0[0xc];
    int layout;
    char unknown_1e0[0x994];
    int mode;
    unsigned int peak;
    unsigned int dots;
    int idle;
    float x;
    float y;
    float fromX;
    float fromY;
    float scrollX;
    float scrollY;
    char unknown_b9c[0x20];
    int painted;
    int brush;

    void func_0012B530();
    void func_001302B0();
    void func_001303F0();
    void func_001308D0();
    void func_00130BA0();
    void func_001325B0();
    void func_00132600();
    void func_001328D0();
    void func_00132BC0();
};

// The trigger strength (0 to 1).
extern float data_00251F0C;
extern Edges_001308D0 data_0022C150[];
extern float data_00251EF4;
extern float data_00251EF8;
extern float data_00251F18;
extern float data_0022C4D8[];
extern float data_0022C4EC[];
extern float data_0022C4F8[];

// Moves the cursor (+0xb84, +0xb88) by twice the stick while it is pushed (strength data_00251F18 0.2 or more; below
// that only counts the idle frames at +0xb80), keeps it inside the layout less the brush margin, and scrolls the
// canvas (+0xb94, +0xb98) when the cursor comes within 50 of an edge.
void Object_00120420::func_001308D0()
{
    if (data_00251F18 < 0.2) {
        idle++;
        return;
    }
    idle = 0;
    float dx = data_00251EF4 + data_00251EF4;
    float dy = data_00251EF8 + data_00251EF8;
    if (x <= data_0022C150[mode * 5 + layout].right) {
        x += dx;
    }
    if (y <= data_0022C150[mode * 5 + layout].bottom) {
        y += dy;
    }
    float low = data_0022C4F8[brush] * data_0022C4EC[mode];
    float margin = (data_0022C4D8[brush] + 2.0f) * data_0022C4EC[mode];
    if (data_0022C150[mode * 5 + layout].right - margin < x) {
        x = data_0022C150[mode * 5 + layout].right - margin;
    }
    if (low > x) {
        x = low;
    }
    if (data_0022C150[mode * 5 + layout].bottom - margin < y) {
        y = data_0022C150[mode * 5 + layout].bottom - margin;
    }
    if (low > y) {
        y = low;
    }
    float limit;
    if (dx > 0.0f) {
        limit = data_0022C150[mode * 5 + layout].right - data_0022C150[mode * 5 + layout].left;
        if (limit > scrollX && data_0022C150[mode * 5 + layout].left - 50.0f < x) {
            scrollX += dx;
            if (scrollX > limit) {
                scrollX = limit;
            }
        }
    } else if (0.0f < scrollX && scrollX + 50.0f > x) {
        scrollX += dx;
        if (scrollX < 0.0f) {
            scrollX = 0.0f;
        }
    }
    if (dy > 0.0f) {
        limit = data_0022C150[mode * 5 + layout].bottom - data_0022C150[mode * 5 + layout].top;
        if (limit > scrollY && data_0022C150[mode * 5 + layout].top - 50.0f < y) {
            scrollY += dy;
            if (scrollY > limit) {
                scrollY = limit;
            }
        }
    } else if (0.0f < scrollY && scrollY + 50.0f > y) {
        scrollY += dy;
        if (scrollY < 0.0f) {
            scrollY = 0.0f;
        }
    }
}

// The paint screen's frame: state 0 runs func_001303F0 and falls into state 1, which puts the cursor in the middle
// of the layout at +0x1dc, clears the scroll and the counter at +0x4c and redraws (func_0012B530, func_001302B0) as
// state 2. In state 2 (with +0x1cc 0, 1 or 2) moves the cursor (func_001308D0; with +0x1cc 0 also func_00130BA0 and
// func_001325B0); a trigger below 0.3 or at 0 lifts the pen (the cursor becomes the previous point, the dot count at
// +0xb7c drops by 2), else the pressure (0-255) goes to +0x50, the peak to +0xb78, and the stroke is painted with
// func_001328D0 (large brush, after 4 frames) or func_00132600.
void Object_00120420::func_00132BC0()
{
    frames++;
    switch (state) {
    case 0:
        func_001303F0();
    case 1:
        state = 2;
        mode = 0;
        x = data_0022C150[layout].right * 0.5f;
        y = data_0022C150[layout].bottom * 0.5f;
        fromX = x;
        fromY = y;
        scrollY = 0;
        scrollX = 0;
        frames = 0;
        func_0012B530();
        func_001302B0();
        return;
    case 2:
        if (large == 1 || large == 2 || large == 0) {
            func_001308D0();
            if (large == 0) {
                func_00130BA0();
                func_001325B0();
            }
            float trigger = data_00251F0C;
            bool lifted = trigger < 0.3f || trigger == 0.0f;
            if (lifted) {
                fromX = x;
                fromY = y;
                pressure = 0;
                peak = 0;
                if (dots > 1) {
                    dots -= 2;
                }
            } else {
                painted = 1;
                pressure = (int)(trigger * 255.0f);
                if (peak < pressure) {
                    peak = pressure;
                }
                if (large == 1) {
                    if (frames > 4) {
                        func_001328D0();
                    }
                } else if (frames > 0) {
                    func_00132600();
                }
            }
        }
        break;
    }
}
