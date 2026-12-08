// The texture the strokes are painted into (at +0xb50): slot 4 locks it, slot 5 unlocks it.
struct Texture_00132600 {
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
    char unknown_05c[0xaf4];
    Texture_00132600 *texture;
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
    void func_00132600();
};

// Paints the line from the previous point (+0xb8c/+0xb90) to the new one (+0xb84/+0xb88), both scaled by the
// mode at +0xb74 (1: a half, 2: a quarter), one pixel step at a time with func_00130FD0 (Bresenham, the pen at
// +0x54/+0x58), with the texture at +0xb50 locked; a single point instead takes the chosen brush (+0xb78), counts
// it at +0xb7c and paints once. Then clears +0x4c and makes the new point the previous one.
void Object_00120420::func_00132600()
{
    void *bits;
    texture->slot4(&bits, 0, 0);
    pixels = (unsigned char *)bits;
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
    float dx = x0 - x1;
    if (dx < 0.0f) {
        stepX = -1.0f;
        dx = -dx;
    } else {
        stepX = 1.0f;
    }
    float dy = y0 - y1;
    if (dy < 0.0f) {
        stepY = -1.0f;
        dy = -dy;
    } else {
        stepY = 1.0f;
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
