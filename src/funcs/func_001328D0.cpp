// The texture the strokes are painted into (at +0xb50): slot 4 locks it, slot 5 unlocks it.
struct Texture_001328D0 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4(void **bits, int first, int second);
    virtual long __stdcall slot5();
};


struct Object_00120420 {
    char unknown_000[0x4c];
    int value_4c;
    int brush;
    float x;
    float y;
    char unknown_05c[0x170];
    int large;
    char unknown_1d0[0x980];
    Texture_001328D0 *texture;
    char unknown_b54[8];
    unsigned char *pixels;
    char unknown_b60[0x14];
    int mode;
    int chosenBrush;
    int dots;
    char unknown_b80[4];
    float fromX;
    float fromY;
    float toX;
    float toY;

    void func_00130FD0();
    void func_001328D0();
};

// As func_00132600, but in steps of 24 pixels when +0x1cc is 1 (else 1): the distances are counted in steps and
// the pen moves a whole step each time.
void Object_00120420::func_001328D0()
{
    void *bits;
    texture->slot4(&bits, 0, 0);
    pixels = (unsigned char *)bits;
    float step = large == 1 ? 24.0f : 1.0f;
    float x0;
    float y0;
    float x1;
    float y1;
    float error = 0.0f;
    if (mode == 0) {
        x0 = fromX;
        y0 = fromY;
        x1 = toX;
        y1 = toY;
    } else if (mode == 1) {
        x0 = fromX * 0.5f;
        y0 = fromY * 0.5f;
        x1 = toX * 0.5f;
        y1 = toY * 0.5f;
    } else {
        x0 = fromX * 0.25f;
        y0 = fromY * 0.25f;
        x1 = toX * 0.25f;
        y1 = toY * 0.25f;
    }
    x = x1;
    y = y1;
    float stepX;
    float stepY;
    float scale = 1.0f / step;
    float dx = (x0 - x1) * scale;
    if (dx < 0.0f) {
        stepX = -step;
        dx = -dx;
    } else {
        stepX = step;
    }
    float dy = (y0 - y1) * scale;
    if (dy < 0.0f) {
        stepY = -step;
        dy = -dy;
    } else {
        stepY = step;
    }
    if (dx == dy) {
        for (int i = 0; i < dx; i++) {
            func_00130FD0();
            x += stepX;
            y += stepY;
        }
        if (dx == 0.0f) {
            brush = chosenBrush;
            dots++;
            func_00130FD0();
        }
    } else if (dx > dy) {
        for (int i = 0; i < dx; i++) {
            func_00130FD0();
            error += dy;
            if (error >= dx) {
                error -= dx;
                y += stepY;
            }
            x += stepX;
        }
    } else {
        for (int i = 0; i < dy; i++) {
            func_00130FD0();
            error += dx;
            if (error >= dy) {
                error -= dy;
                x += stepX;
            }
            y += stepY;
        }
    }
    value_4c = 0;
    toX = fromX;
    toY = fromY;
    texture->slot5();
}
