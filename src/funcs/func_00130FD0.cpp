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
    // FAKEMATCH: `screen` is read and the 24 is stored through volatile lvalues. Retail stores the size to its slot and
    // loads it back in the second arm only (0x130FFC `mov [esp + 0x10], 0x18`, 0x131004 `mov ebx, [esp + 0x10]`); plain
    // arms become `sete` / `lea`. The volatile read of `screen` compiles to the same `cmp` (0x130FE8) and only adds a
    // memory reference, which puts the base and index of the pixel stores in retail's order (0x131120 on).
    if (*(volatile int *)&screen == 1) {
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
        // FAKEMATCH: the row loop is unrolled by hand, four rows per pass, as the compiler's own unroll lays it out
        // (body copies at 0x13104B, 0x131193, 0x1312C5, 0x1313FB; remainder loop at 0x131555). Retail tests the row
        // count unsigned (`cmp ebx, 4; jb` at 0x131042, back edge `jb` at 0x13154B); the pinned compiler unrolls the
        // plain `for (j < size)` loop itself but guards it with `jl`. Same class as func_0007F340.
        unsigned int j = 0;
        if (size >= 4) {
            unsigned int k = 3;
            do {
                if ((i + x) >= data_0022C158[mode * 5 + layout].width || j + y >= data_0022C158[mode * 5 + layout].height) {
                    goto next0;
                }
                if (screen == 1) {
                    if (data_0025B120[j][i] == 0) {
                        goto next0;
                    }
                } else if (data_002286A8[brush][j][i] == 0) {
                    goto next0;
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
            next0:
                if ((i + x) >= data_0022C158[mode * 5 + layout].width || (j + 1) + y >= data_0022C158[mode * 5 + layout].height) {
                    goto next1;
                }
                if (screen == 1) {
                    if (data_0025B120[(j + 1)][i] == 0) {
                        goto next1;
                    }
                } else if (data_002286A8[brush][(j + 1)][i] == 0) {
                    goto next1;
                }
                {
                    int offset = (((int)y + (j + 1)) * data_0022C158[mode * 5 + layout].pitch + i + (int)x) * 4;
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
            next1:
                if ((i + x) >= data_0022C158[mode * 5 + layout].width || (j + 2) + y >= data_0022C158[mode * 5 + layout].height) {
                    goto next2;
                }
                if (screen == 1) {
                    if (data_0025B120[(j + 2)][i] == 0) {
                        goto next2;
                    }
                } else if (data_002286A8[brush][(j + 2)][i] == 0) {
                    goto next2;
                }
                {
                    int offset = (((int)y + (j + 2)) * data_0022C158[mode * 5 + layout].pitch + i + (int)x) * 4;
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
            next2:
                if ((i + x) >= data_0022C158[mode * 5 + layout].width || (j + 3) + y >= data_0022C158[mode * 5 + layout].height) {
                    goto next3;
                }
                if (screen == 1) {
                    if (data_0025B120[(j + 3)][i] == 0) {
                        goto next3;
                    }
                } else if (data_002286A8[brush][(j + 3)][i] == 0) {
                    goto next3;
                }
                {
                    int offset = (((int)y + (j + 3)) * data_0022C158[mode * 5 + layout].pitch + i + (int)x) * 4;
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
            next3:
                j += 4;
                k += 4;
            } while (k < size);
        }
        for (; j < size; j++) {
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
