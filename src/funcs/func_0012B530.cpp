/* const: 0x14008 */
/* const: 0x32000 */
/* const: 0x11b24 */
// A texture: slot 4 locks it, slot 5 unlocks it, slot 7 clears it to a colour.
struct Texture_0012B530 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4(void **bits, int first, int second);
    virtual long __stdcall slot5();
    virtual long __stdcall slot6();
    virtual long __stdcall slot7(int value);
};

// The device at data_00251D6C: slot 58 gives the surface of a texture, slot 85 sets a state.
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
    virtual void __stdcall slot58(int first, int second, int texture, int format, Texture_0012B530 **surface);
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
    virtual void __stdcall slot81();
    virtual void __stdcall slot82();
    virtual void __stdcall slot83();
    virtual void __stdcall slot84();
    virtual void __stdcall slot85(int first, int second);
};

struct Interface_0012BDF0 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
};

struct Interface_00251D74 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5();
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8();
    virtual long __stdcall slot9(int first, int second, Interface_0012BDF0 **result);
};

struct Object_0006E130 {
    int func_0006E130(int id);
    int func_0006E4E0(int size);
};

struct Object_00120420 {
    char unknown_000[0x8b0];
    int id;
    char unknown_8b4[0x2a8];
    unsigned char *pixels;
    char unknown_b60[8];
    int red;
    int green;
    int blue;
    char unknown_b74[0x30];
    unsigned int blink;

    void func_0012B530();
};

extern Device_00251D6C *data_00251D6C;
extern Interface_00251D74 *data_00251D74;
extern Object_0006E130 data_00252790;
extern Interface_0012BDF0 *data_002590D0;

// The swatch texture, kept as an untyped pointer (func_0012BDA0 frees it).
extern void *data_00259008;

// The palette: 8 rows of 16 colours, red, green and blue.
extern unsigned char data_002280E8[384];

// The masks of the brush (10 by 10), the five brush shapes (24 by 24) and the colour swatch (20 by 20).
extern unsigned char data_00228268[10][10];
extern unsigned char data_002286A8[5][24][24];
extern unsigned char data_002282D0[20][20];

// Takes an interface from slot 9 of data_00251D74 into data_002590D0 (cleared when that fails), makes a 0x100
// texture (func_0006E4E0 of data_00252790, id at +0x8b0) and takes its surface into data_00259008, clears it to
// white and paints it (256 pixels a row): the palette as 10 by 10 squares at (0, 0), the brush mask in white at
// (200, 0), the five brush shapes in white at (0, 200) and the colour swatch at (200, 50), as func_0012C010 does.
// Resets the blink counter at +0xba4.
void Object_00120420::func_0012B530()
{
    if (data_00251D74->slot9(4, 0, &data_002590D0) < 0) {
        data_002590D0 = 0;
    }
    data_00251D6C->slot85(0, 0);
    id = data_00252790.func_0006E4E0(0x100);
    data_00251D6C->slot85(0, 1);
    data_00251D6C->slot58(0, 0, data_00252790.func_0006E130(id), 2, (Texture_0012B530 **)&data_00259008);
    ((Texture_0012B530 *)data_00259008)->slot7(-1);
    void *bits;
    ((Texture_0012B530 *)data_00259008)->slot4(&bits, 0, 0);
    pixels = (unsigned char *)bits;
    unsigned int x;
    unsigned int y;
    unsigned int row;
    unsigned int column;
    int offset;
    int colour = 0;
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 16; x++) {
            for (row = 0; row < 10; row++) {
                for (column = 0; column < 10; column++) {
                    offset = ((y * 10 + row) * 256 + x * 10 + column) * 4;
                    pixels[offset + 2] = data_002280E8[colour];
                    pixels[offset + 1] = data_002280E8[colour + 1];
                    pixels[offset] = data_002280E8[colour + 2];
                    pixels[offset + 3] = 0xff;
                }
            }
            colour += 3;
        }
    }
    for (y = 0; y < 10; y++) {
        for (x = 0; x < 10; x++) {
            offset = (y * 256 + 200 + x) * 4;
            if (data_00228268[y][x] != 0) {
                pixels[offset + 2] = 0xff;
                pixels[offset + 1] = 0xff;
                pixels[offset] = 0xff;
                pixels[offset + 3] = 0xff;
            } else {
                pixels[offset + 2] = 0;
                pixels[offset + 1] = 0;
                pixels[offset] = 0;
                pixels[offset + 3] = 0;
            }
        }
    }
    unsigned int left = 0;
    for (unsigned int shape = 0; shape < 5; shape++) {
        for (y = 0; y < 24; y++) {
            for (x = left; x < left + 24; x++) {
                offset = ((y + 200) * 256 + x) * 4;
                if (data_002286A8[shape][y][x - left] != 0) {
                    pixels[offset + 2] = 0xff;
                    pixels[offset + 1] = 0xff;
                    pixels[offset] = 0xff;
                    pixels[offset + 3] = 0xff;
                } else {
                    pixels[offset + 2] = 0;
                    pixels[offset + 1] = 0;
                    pixels[offset] = 0;
                    pixels[offset + 3] = 0;
                }
            }
        }
        left += 24;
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
    blink = 0;
    ((Texture_0012B530 *)data_00259008)->slot5();
}
