/* const: 0x80000 */
/* const: 0x40000 */
// A texture of the canvas: slot 4 locks it, slot 5 unlocks it.
struct Texture_00120670 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4(void **bits, int first, int second);
    virtual long __stdcall slot5();
};

// A rectangle the device takes in slot 30.
struct Rect_00120670 {
    int x;
    int y;
    int width;
    int height;
};

// The device at data_00251D6C.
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
    virtual void __stdcall slot24(int value);
    virtual void __stdcall slot25(int value);
    virtual void __stdcall slot26();
    virtual void __stdcall slot27();
    virtual void __stdcall slot28();
    virtual void __stdcall slot29();
    virtual void __stdcall slot30(const Rect_00120670 *rect);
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
    virtual long __stdcall slot42(int texture);
    virtual void __stdcall slot43();
    virtual long __stdcall slot44();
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
    virtual void __stdcall slot71(int value);
    virtual void __stdcall slot72();
    virtual void __stdcall slot73(int value);
    virtual void __stdcall slot74(int source, int destination);
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78();
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual void __stdcall slot81(int stage, int texture);
    virtual void __stdcall slot82(int stage, int value);
    virtual void __stdcall slot83();
    virtual void __stdcall slot84();
    virtual void __stdcall slot85(int first, int second);
};

struct Object_0006E130 {
    int func_0006E130(int id);
};

// The size of a canvas layout (two words).
struct Size_00120670 {
    unsigned int width;
    unsigned int height;
};

// How a canvas layout is sampled (four words): the row length, the size and the step of the small copy.
struct Sampling_00120670 {
    unsigned int pitch;
    unsigned int width;
    unsigned int height;
    unsigned int step;
};

struct Object_00120420 {
    char unknown_000[0x8a8];
    int backdropId;
    char unknown_8ac[0x2a8];
    Texture_00120670 *backdrop;

    void func_00120670(int layout);
    void func_00131F60();
    void func_001237A0();
};

extern Device_00251D6C *data_00251D6C;
extern Object_0006E130 data_00252790;
extern int data_001FA1CC;
extern int data_001FA1D0;
extern int data_00251D44;
extern int data_00251D54;
extern Size_00120670 data_00225C28[];
extern Sampling_00120670 data_00225BD8[];

// The two copies of the backdrop: every step-th pixel (at most 0x1000) and all of them (at most 0x40000).
extern void *data_00258C74;
extern void *data_00258C78;

// Renders the backdrop of a layout: switches the cached device states 1 (data_001FA1D0, slot 73) and 1
// (data_001FA1CC, slot 71) on, renders into the backdrop texture (+0x8a8 through slot 42; nothing more when that
// fails), clears it to 0xc0c0c0, draws the canvas (func_00131F60) and the frame (func_001237A0) one pixel inside the
// layout's size, then copies the backdrop's 16-bit pixels into data_00258C74 (sampled) and data_00258C78 (whole).
void Object_00120420::func_00120670(int layout)
{
    if (data_001FA1D0 != 1) {
        data_001FA1D0 = 1;
        data_00251D6C->slot73(1);
    }
    if (data_001FA1CC != 1) {
        data_001FA1CC = 1;
        data_00251D6C->slot71(1);
    }
    if (data_00251D6C->slot42(data_00252790.func_0006E130(backdropId)) < 0) {
        return;
    }
    Rect_00120670 rect;
    rect.x = 0;
    rect.y = 0;
    rect.width = data_00225C28[layout].width;
    rect.height = data_00225C28[layout].height;
    data_00251D6C->slot30(&rect);
    data_00251D6C->slot24(0xc0c0c0);
    data_00251D6C->slot25(-1);
    rect.width = data_00225C28[layout].width - 1;
    rect.height = data_00225C28[layout].height - 1;
    rect.x = 1;
    rect.y = 1;
    data_00251D6C->slot30(&rect);
    if (data_00251D6C->slot44() >= 0) {
        if (data_00251D44 != 2) {
            data_00251D44 = 2;
            data_00251D6C->slot82(0, 2);
        }
        data_00251D6C->slot74(0x302, 0x303);
        data_00251D6C->slot85(0, 0);
        func_00131F60();
        if (data_00251D54 != -1) {
            data_00251D54 = -1;
            data_00251D6C->slot81(0, -1);
        }
        data_00251D6C->slot85(0, 1);
        func_001237A0();
        data_00251D6C->slot42(-1);
        data_00251D6C->slot30(0);
        data_00251D6C->slot45();
    }
    data_00258C74 = operator new(0x2000);
    data_00258C78 = operator new(0x80000);
    void *bits;
    backdrop->slot4(&bits, 0, 0);
    unsigned short *pixels = (unsigned short *)bits;
    unsigned int count = 0;
    unsigned int x;
    unsigned int y;
    for (y = 0; y < data_00225BD8[layout].height; y += data_00225BD8[layout].step) {
        for (x = 0; x < data_00225BD8[layout].width && count < 0x1000; x += data_00225BD8[layout].step) {
            ((unsigned short *)data_00258C74)[count++] = pixels[data_00225BD8[layout].pitch * y + x];
        }
    }
    count = 0;
    for (y = 0; y < data_00225BD8[layout].height; y++) {
        for (x = 0; x < data_00225BD8[layout].width && count < 0x40000; x++) {
            ((unsigned short *)data_00258C78)[count++] = pixels[data_00225BD8[layout].pitch * y + x];
        }
    }
    backdrop->slot5();
}
