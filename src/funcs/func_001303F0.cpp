// A texture of the canvas: slot 4 locks it, slot 5 unlocks it, slot 7 clears it to a colour.
struct Texture_001303F0 {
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
    virtual void __stdcall slot58(int first, int second, int texture, int format, Texture_001303F0 **surface);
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

struct Interface_001303F0 {
    virtual long __stdcall slot0();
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
    virtual long __stdcall slot9(int first, int second, Interface_001303F0 **result);
};

struct Object_0006E130 {
    int func_0006E130(int id);
    int func_0006E360(int size);
    int func_0006E4E0(int size);
};

// A layout of the canvas (0x2c bytes): the row length in pixels, then its size as floats at +0xc and +0x10.
struct Layout_00130DD0 {
    int pitch;
    char unknown_04[8];
    float width;
    float height;
    char unknown_14[0x18];
};

struct Object_00120420 {
    char unknown_000[0x1dc];
    int layout;
    char unknown_1e0[0x6c4];
    int ids[3];
    char unknown_8b0[0x2a0];
    Texture_001303F0 *canvas;
    Texture_001303F0 *backdrop;
    Texture_001303F0 *brushes;
    unsigned char *pixels;
    char unknown_b60[0x14];
    int mode;
    char unknown_b78[0x48];
    int brush;

    void func_001303F0();
};

extern Device_00251D6C *data_00251D6C;
extern Interface_00251D74 *data_00251D74;
extern Object_0006E130 data_00252790;
extern Layout_00130DD0 data_0022C158[];
extern int data_0025C314;
extern int data_0025C318;
extern int data_0025C31C;
extern int data_0025C320;

// The shapes of the brushes, 24 by 24 each.
extern unsigned char data_002291E8[][24][24];

// Takes four objects from slot 9 of data_00251D74 into data_0025C314..data_0025C320 (cleared when that fails), makes
// the canvas and backdrop textures for the layout (func_0006E4E0 and func_0006E360 of data_00252790 with its row
// length) and a 0x20 brush texture, takes their surfaces into +0xb50, +0xb54 and +0xb58 (slot 58 of the device, with
// slot 85 switched on around each), clears the first two and paints the shape of the brush at +0xbc0 into the third
// in white on clear.
void Object_00120420::func_001303F0()
{
    if (data_00251D74->slot9(1, 0, (Interface_001303F0 **)&data_0025C314) < 0) {
        data_0025C314 = 0;
    }
    if (data_00251D74->slot9(1, 0, (Interface_001303F0 **)&data_0025C318) < 0) {
        data_0025C318 = 0;
    }
    if (data_00251D74->slot9(1, 0, (Interface_001303F0 **)&data_0025C31C) < 0) {
        data_0025C31C = 0;
    }
    if (data_00251D74->slot9(1, 0, (Interface_001303F0 **)&data_0025C320) < 0) {
        data_0025C320 = 0;
    }
    data_00251D6C->slot85(0, 0);
    ids[0] = data_00252790.func_0006E4E0(data_0022C158[mode * 5 + layout].pitch);
    data_00251D6C->slot85(0, 1);
    data_00251D6C->slot58(0, 0, data_00252790.func_0006E130(ids[0]), 2, &canvas);
    canvas->slot7(0);
    data_00251D6C->slot85(0, 0);
    ids[1] = data_00252790.func_0006E360(data_0022C158[mode * 5 + layout].pitch);
    data_00251D6C->slot85(0, 1);
    data_00251D6C->slot58(0, 0, data_00252790.func_0006E130(ids[1]), 2, &backdrop);
    backdrop->slot7(0);
    data_00251D6C->slot85(0, 0);
    ids[2] = data_00252790.func_0006E4E0(0x20);
    data_00251D6C->slot85(0, 1);
    data_00251D6C->slot58(0, 0, data_00252790.func_0006E130(ids[2]), 2, &brushes);
    void *bits;
    brushes->slot4(&bits, 0, 0);
    pixels = (unsigned char *)bits;
    for (unsigned int y = 0; y < 24; y++) {
        for (unsigned int x = 0; x < 24; x++) {
            int offset = y * 0x80 + x * 4;
            if (data_002291E8[brush][y][x] != 0) {
                pixels[offset + 2] = 0;
                pixels[offset + 1] = 0;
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
    brushes->slot5();
}
