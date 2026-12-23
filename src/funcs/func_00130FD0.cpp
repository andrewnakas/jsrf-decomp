// A layout of the canvas (0x2c bytes): the row length in pixels, then its size as floats at +0xc and +0x10.
struct Layout_00130DD0 {
    int pitch;
    char unknown_04[8];
    float width;
    float height;
    char unknown_14[0x18];
};

extern Layout_00130DD0 data_0022C158[];

// The cells of the colour mask (32 by 32) and the shapes of the brushes (24 by 24 each).
extern int data_0025B120[32][32];
extern unsigned char data_002286A8[][24][24];

unsigned int func_0014C2B0();

struct Object_00120420 {
    char unknown_000[0x50];
    unsigned int alpha;
    float x;
    float y;
    char unknown_05c[0x170];
    int screen;
    char unknown_1d0[0xc];
    int layout;
    char unknown_1e0[0x97c];
    unsigned char *pixels;
    char unknown_b60[8];
    int red;
    int green;
    int blue;
    int mode;
    unsigned int value_b78;
    char unknown_b7c[0x44];
    int brush;

    // The first screen: the colour mask is painted, not a brush shape.
    bool onMask() const
    {
        if (screen == 1) {
            return true;
        }
        return false;
    }

    void func_00130FD0();
};

// Stamps the brush into the locked pixels at (x, y) (+0x54, +0x58): on screen 1 the colour mask's 32 by 32 cells,
// else the 24 by 24 shape of brush +0xbc0; screen 2 clears the pixels, the others take the colour (+0xb68..+0xb70) with
// the alpha at +0x50 (raised to +0xb78 from 250 on, at most 254). Cells past the layout's size are skipped.
void Object_00120420::func_00130FD0()
{
    if (value_b78 >= 250) {
        alpha = value_b78;
    }
    unsigned int size;
    // FAKEMATCH: the 24 is stored through a volatile lvalue. Retail stores the size to its slot and loads it back in the
    // second arm only (0x130FFC `mov [esp + 0x10], 0x18`, 0x131004 `mov ebx, [esp + 0x10]`); plain arms become `sete` / `lea`.
    if (onMask()) {
        size = 32;
    } else {
        *(volatile unsigned int *)&size = 24;
    }
    if (alpha > 254) {
        alpha = 254;
    }
    unsigned int level = alpha;
    func_0014C2B0();
    func_0014C2B0();
    for (unsigned int i = 0; i < size; i++) {
        for (unsigned int j = 0; j < size; j++) {
            if ((i + x) >= data_0022C158[mode * 5 + layout].width || j + y >= data_0022C158[mode * 5 + layout].height) {
                continue;
            }
            if (screen == 1) {
                if (data_0025B120[j][i] == 0) {
                    continue;
                }
            } else if (data_002286A8[brush][j][i] == 0) {
                continue;
            }
            {
                int offset = (((int)y + j) * data_0022C158[mode * 5 + layout].pitch + i + (int)x) * 4;
                if (screen == 2) {
                    pixels[offset + 2] = 0;
                    pixels[offset + 1] = 0;
                    pixels[offset] = 0;
                    pixels[offset + 3] = 0;
                } else {
                    pixels[offset + 2] = red;
                    pixels[offset + 1] = green;
                    pixels[offset] = blue;
                    pixels[offset + 3] = (level + 1) * 255 / 255;
                }
            }
        }
    }
}
