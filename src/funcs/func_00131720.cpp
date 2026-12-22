// The cursor texture (at +0xb58): slot 4 locks it, slot 5 unlocks it.
struct Texture_00131720 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4(void **bits, int first, int second);
    virtual long __stdcall slot5();
};

struct Device_00251D6C {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8();
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14();
    virtual void __stdcall slot15();
    virtual void __stdcall slot16();
    virtual void __stdcall slot17();
    virtual void __stdcall slot18();
    virtual void __stdcall slot19();
    virtual void __stdcall slot20();
    virtual void __stdcall slot21();
    virtual void __stdcall slot22();
    virtual void __stdcall slot23();
    virtual void __stdcall slot24();
    virtual void __stdcall slot25();
    virtual void __stdcall slot26();
    virtual void __stdcall slot27();
    virtual void __stdcall slot28();
    virtual void __stdcall slot29();
    virtual void __stdcall slot30();
    virtual void __stdcall slot31();
    virtual void __stdcall slot32();
    virtual void __stdcall slot33();
    virtual void __stdcall slot34();
    virtual void __stdcall slot35();
    virtual void __stdcall slot36();
    virtual void __stdcall slot37();
    virtual void __stdcall slot38();
    virtual void __stdcall slot39();
    virtual void __stdcall slot40();
    virtual void __stdcall slot41();
    virtual void __stdcall slot42();
    virtual void __stdcall slot43();
    virtual void __stdcall slot44();
    virtual void __stdcall slot45();
    virtual void __stdcall slot46();
    virtual void __stdcall slot47();
    virtual void __stdcall slot48();
    virtual void __stdcall slot49();
    virtual void __stdcall slot50();
    virtual void __stdcall slot51();
    virtual void __stdcall slot52();
    virtual void __stdcall slot53();
    virtual void __stdcall slot54();
    virtual void __stdcall slot55();
    virtual void __stdcall slot56();
    virtual void __stdcall slot57();
    virtual void __stdcall slot58();
    virtual void __stdcall slot59();
    virtual void __stdcall slot60();
    virtual void __stdcall slot61();
    virtual void __stdcall slot62();
    virtual void __stdcall slot63();
    virtual void __stdcall slot64();
    virtual void __stdcall slot65();
    virtual void __stdcall slot66();
    virtual void __stdcall slot67();
    virtual void __stdcall slot68();
    virtual void __stdcall slot69();
    virtual void __stdcall slot70();
    virtual void __stdcall slot71();
    virtual void __stdcall slot72();
    virtual void __stdcall slot73();
    virtual void __stdcall slot74();
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78();
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual void __stdcall slot81(int stage, int texture);
};

extern Device_00251D6C *data_00251D6C;
extern int data_00251D54;

// Sets stage `stage` of the texture state cached at `cache` when it changes.
#define SET_STAGE(cache, stage, value) \
    if (cache != (value)) { \
        cache = (value); \
        data_00251D6C->slot81(stage, (value)); \
    }

// A screen vertex of the cursor quad (0x18 bytes).
struct Vertex_00131720 {
    float x;
    float y;
    unsigned int colour;
    float z;
    float u;
    float v;
};

// The effect at data_0025C31C: slot 3 begins (negative on failure), slot 5 draws, slot 4 ends.
struct Interface_0025C31C {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5(Vertex_00131720 *vertices, int count);
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8(float first, float second);
    virtual long __stdcall slot9();
    virtual long __stdcall slot10(int value);
};

extern int data_0025C31C;

struct Object_0006E130 {
    int func_0006E130(int id);
};

extern Object_0006E130 data_00252790;

// A layout of the canvas (0x2c bytes): the row length in pixels, its size as floats at +0xc and +0x10, and the
// bounds of the cursor at +0x1c and +0x20.
struct Layout_00130DD0 {
    int pitch;
    char unknown_04[8];
    float width;
    float height;
    char unknown_14[8];
    float right;
    float bottom;
    char unknown_24[8];
};

extern Layout_00130DD0 data_0022C158[];

struct Scale_0012A640 {
    float x;
    float y;
};

extern Scale_0012A640 data_0022C128[];
extern float data_0022C5CC[];
extern float data_0022C5E4[];
extern float data_0022C5F0[];

// The colour mask (32 by 32) and the cursor shapes of the brushes (24 by 24 each).
extern unsigned char data_00229D28[32][32];
extern unsigned char data_002291E8[][24][24];

struct Object_00120420 {
    char unknown_000[0x14c];
    Vertex_00131720 vertices[4];
    char unknown_1ac[0x30];
    int layout;
    char unknown_1e0[0x6c4];
    int ids[3];
    char unknown_8b0[0x2a8];
    Texture_00131720 *cursor;
    unsigned char *pixels;
    char unknown_b60[0x14];
    int mode;
    char unknown_b78[0xc];
    float x;
    float y;
    char unknown_b8c[0x34];
    int brush;
    char unknown_bc4[8];
    int screen;
    float left;
    float top;
    unsigned char color[3];
    char unknown_bdb;
    int blink;

    void func_00131720();
};

// Draws the cursor: every 32 frames swaps its colour (+0xbd8) between blue and yellow, paints the colour mask (screen
// 3) or the border-less 24 by 24 shape of brush +0xbc0 into the cursor texture at +0xb58, clamps the cursor (+0xb84,
// +0xb88) to the layout less the shape's size, and draws a 24 (32 on screen 3) pixel quad there through the effect at
// data_0025C31C with texture ids[2]; also keeps the scrolled origin at +0xbd0.
void Object_00120420::func_00131720()
{
    blink = (blink + 1) & 0x1f;
    if (blink == 16) {
        if (color[2] == 0) {
            color[0] = 0;
            color[1] = 0;
            color[2] = 0xff;
        } else {
            color[0] = 0xff;
            color[1] = 0xff;
            color[2] = 0;
        }
    }
    void *bits;
    cursor->slot4(&bits, 0, 0);
    pixels = (unsigned char *)bits;
    if (screen == 3) {
        for (unsigned int row = 0; row < 32; row++) {
            for (unsigned int column = 0; column < 32; column++) {
                int offset = row * 0x80 + column * 4;
                if (data_00229D28[row][column] != 0) {
                    pixels[offset + 2] = color[0];
                    pixels[offset + 1] = color[1];
                    pixels[offset] = color[2];
                    pixels[offset + 3] = 0xff;
                } else {
                    pixels[offset + 2] = 0;
                    pixels[offset + 1] = 0;
                    pixels[offset] = 0;
                    pixels[offset + 3] = 0;
                }
            }
        }
    } else {
        for (unsigned int row = 0; row < 25; row++) {
            for (unsigned int column = 0; column < 25; column++) {
                if (column != 24 && row != 24 && data_002291E8[brush][row][column] != 0) {
                    pixels[row * 0x80 + column * 4 + 2] = color[0];
                    pixels[row * 0x80 + column * 4 + 1] = color[1];
                    pixels[row * 0x80 + column * 4] = color[2];
                    pixels[row * 0x80 + column * 4 + 3] = 0xff;
                } else {
                    pixels[row * 0x80 + column * 4 + 2] = 0;
                    pixels[row * 0x80 + column * 4 + 1] = 0;
                    pixels[row * 0x80 + column * 4] = 0;
                    pixels[row * 0x80 + column * 4 + 3] = 0;
                }
            }
        }
    }
    cursor->slot5();
    if (((Interface_0025C31C *)data_0025C31C)->slot3() >= 0) {
        SET_STAGE(data_00251D54, 0, data_00252790.func_0006E130(ids[2]));
        float margin = data_0022C5F0[brush] * data_0022C5E4[mode];
        float extent = data_0022C5CC[brush] * data_0022C5E4[mode];
        if (screen == 3) {
            margin = data_0022C5F0[5] * data_0022C5E4[mode];
            extent = data_0022C5CC[5] * data_0022C5E4[mode];
        }
        if (data_0022C158[mode * 5 + layout].right - extent < x) {
            x = data_0022C158[mode * 5 + layout].right - extent;
        }
        if (margin > x) {
            x = margin;
        }
        if (data_0022C158[mode * 5 + layout].bottom - extent < y) {
            y = data_0022C158[mode * 5 + layout].bottom - extent;
        }
        if (margin > y) {
            y = margin;
        }
        float px;
        float py;
        if (mode == 0) {
            px = x;
            py = y;
        } else if (mode == 1) {
            px = x * 0.5f;
            py = y * 0.5f;
        } else {
            px = x * 0.25f;
            py = y * 0.25f;
        }
        float size = 24.0f;
        if (screen == 3) {
            size = 32.0f;
        }
        left = -(data_0022C158[layout].right * 0.5f);
        top = data_0022C158[layout].bottom * 0.5f;
        left = left + (px + 20.0f);
        top -= py + 12.0f;
        left *= data_0022C128[layout].x;
        top *= data_0022C128[layout].y;
        double x0 = px;
        vertices[0].x = x0;
        double y0 = py;
        vertices[0].y = y0;
        vertices[0].colour = 0xffffffff;
        vertices[0].z = 0.0f;
        vertices[0].u = 0.0f;
        vertices[0].v = 0.0f;
        vertices[1].x = px + size;
        vertices[1].y = y0;
        vertices[1].colour = 0xffffffff;
        vertices[1].z = 0.0f;
        vertices[1].u = size;
        vertices[1].v = 0.0f;
        vertices[2].x = x0;
        vertices[2].y = py + size;
        vertices[2].colour = 0xffffffff;
        vertices[2].z = 0.0f;
        vertices[2].u = 0.0f;
        vertices[2].v = size;
        vertices[3].x = px + size;
        vertices[3].y = py + size;
        vertices[3].colour = 0xffffffff;
        vertices[3].z = 0.0f;
        vertices[3].u = size;
        vertices[3].v = size;
        ((Interface_0025C31C *)data_0025C31C)->slot8(5.0f, -0.1f);
        ((Interface_0025C31C *)data_0025C31C)->slot5(vertices, 0);
        ((Interface_0025C31C *)data_0025C31C)->slot4();
    }
    ((Interface_0025C31C *)data_0025C31C)->slot10(1);
}
