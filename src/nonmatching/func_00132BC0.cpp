/* fuzzy: 67.9 */
// A canvas layout (0x2c bytes): the right and bottom edges at +0x24 and +0x28.
struct Edges_00132BC0 {
    char unknown_00[0x24];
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
    char unknown_b80[4];
    float toX;
    float toY;
    float fromX;
    float fromY;
    float scrollX;
    float scrollY;
    char unknown_b9c[0x20];
    int painted;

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
extern Edges_00132BC0 data_0022C150[];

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
        toX = data_0022C150[layout].right * 0.5f;
        toY = data_0022C150[layout].bottom * 0.5f;
        fromX = toX;
        fromY = toY;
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
            if (trigger < 0.3f || trigger == 0.0f) {
                fromX = toX;
                fromY = toY;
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
    default:
        break;
    }
}
