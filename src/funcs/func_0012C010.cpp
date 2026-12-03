/* const: 0x11b24 */
// A texture: slot 4 locks it, slot 5 unlocks it.
struct Texture_0012C010 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4(void **bits, int first, int second);
    virtual long __stdcall slot5();
};

struct Object_00120420 {
    char unknown_000[0xb5c];
    unsigned char *pixels;
    char unknown_b60[8];
    int red;
    int green;
    int blue;
    char unknown_b74[0x30];
    unsigned int blink;
    char unknown_ba8[0x30];
    unsigned char brushRed;
    unsigned char brushGreen;
    unsigned char brushBlue;

    void func_0012C010();
};

// The swatch texture, kept as an untyped pointer (func_0012BDA0 frees it).
extern void *data_00259008;

// The masks of the two swatches: the brush (10 by 10) and the colour (20 by 20).
extern unsigned char data_00228268[10][10];
extern unsigned char data_002282D0[20][20];

// Paints the two swatches into the texture at data_00259008 (256 pixels a row): at (200, 0) the brush mask in the
// brush colour (+0xbd8) on clear pixels, at (200, 50) the colour mask's clear cells in the colour (+0xb68) on white.
// Then steps the blink counter at +0xba4 (0..36).
void Object_00120420::func_0012C010()
{
    void *bits;
    ((Texture_0012C010 *)data_00259008)->slot4(&bits, 0, 0);
    pixels = (unsigned char *)bits;
    unsigned int x;
    unsigned int y;
    int offset;
    for (y = 0; y < 10; y++) {
        for (x = 0; x < 10; x++) {
            offset = (y * 256 + 200 + x) * 4;
            if (data_00228268[y][x] != 0) {
                pixels[offset + 2] = brushRed;
                pixels[offset + 1] = brushGreen;
                pixels[offset] = brushBlue;
                pixels[offset + 3] = 0xff;
            } else {
                pixels[offset + 2] = 0;
                pixels[offset + 1] = 0;
                pixels[offset] = 0;
                pixels[offset + 3] = 0;
            }
        }
    }
    for (y = 0; y < 20; y++) {
        for (x = 0; x < 20; x++) {
            offset = ((y + 50) * 256 + 200 + x) * 4;
            if (data_002282D0[y][x] == 0) {
                pixels[offset + 2] = (unsigned char)red;
                pixels[offset + 1] = (unsigned char)green;
                pixels[offset] = (unsigned char)blue;
                pixels[offset + 3] = 0xff;
            } else {
                pixels[offset + 2] = 0xff;
                pixels[offset + 1] = 0xff;
                pixels[offset] = 0xff;
                pixels[offset + 3] = 0xff;
            }
        }
    }
    ((Texture_0012C010 *)data_00259008)->slot5();
    if (++blink > 36) {
        blink = 0;
    }
}
