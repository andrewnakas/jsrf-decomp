// A canvas layout seen from its left edge (0x2c bytes): the left and top edges, then the right and bottom edges at
// +0x24 and +0x28 (data_0022C158 is the same table from +8).
struct Edges_001308D0 {
    float left;
    float top;
    char unknown_08[0x1c];
    float right;
    float bottom;
};

struct Object_00120420 {
    char unknown_000[0x1dc];
    int layout;
    char unknown_1e0[0x994];
    int mode;
    char unknown_b78[8];
    int idle;
    float x;
    float y;
    char unknown_b8c[8];
    float scrollX;
    float scrollY;
    char unknown_b9c[0x24];
    int brush;

    void func_001308D0();
};

extern float data_00251EF4;
extern float data_00251EF8;
extern float data_00251F18;
extern Edges_001308D0 data_0022C150[];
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
