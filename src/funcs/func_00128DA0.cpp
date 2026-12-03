struct Game {
    void *func_000128C0(int id);
};

struct Object_0006E130 {
    int func_0006E130(int texture);
};

struct Viewport_00128DA0 {
    int x;
    int y;
    int width;
    int height;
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
    virtual void __stdcall slot24(int value);
    virtual void __stdcall slot25(int value);
    virtual void __stdcall slot26();
    virtual void __stdcall slot27();
    virtual void __stdcall slot28();
    virtual void __stdcall slot29();
    virtual void __stdcall slot30(Viewport_00128DA0 *viewport);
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
    virtual long __stdcall slot42(int target);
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
    virtual void __stdcall slot71(int texture);
    virtual void __stdcall slot72();
    virtual void __stdcall slot73(int value);
    virtual void __stdcall slot74(int source, int destination);
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78();
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual void __stdcall slot81();
    virtual void __stdcall slot82(int stage, int value);
};

// A layout of the canvas (0x2c bytes): the row length in pixels, its size as floats at +0xc and +0x10, and the size
// of its view as floats at +0x1c and +0x20.
struct Layout_00130DD0 {
    int pitch;
    char unknown_04[8];
    float width;
    float height;
    char unknown_14[0x8];
    float view_width;
    float view_height;
    char unknown_24[0x8];
};

struct Object_00120420 {
    char unknown_0000[0x1cc];
    int step;
    char unknown_01d0[0xc];
    int layout;
    int value_1e0;
    char unknown_01e4[0x28];
    int value_20c;
    char unknown_0210[0x698];
    int target;
    char unknown_08ac[0x264e];
    unsigned char marks_2efa[15];
    unsigned char marks_2f09[15];

    void func_00123240();
    void func_001237A0();
    void func_00131F60();
    void func_001320E0();
};

// The class whose table is at 0x1DA350 (destructor 0x127E60).
struct Object_00127E60 {
    void func_00128DA0();
};

extern Game *data_0022FCE0;
extern Device_00251D6C *data_00251D6C;
extern Object_0006E130 data_00252790;
extern Layout_00130DD0 data_0022C158[];
extern int data_001FA1CC;
extern int data_001FA1D0;
extern int data_00251D44;

// Draws object 0x1de2's canvas into its target texture (+0x8a8): sets the viewport to the layout's view size, clears
// it, and inside a device scene with alpha blending runs func_001320E0, func_00131F60 and func_001237A0, then
// restores the render target and viewport. Afterwards marks the 15 flags at +0x2f09 (step 8) or +0x2efa (steps 9 to
// 12, 14 and 15), and runs func_00123240 unless at step 8 with +0x1e0 set or +0x20c not 1.
void Object_00127E60::func_00128DA0()
{
    Object_00120420 *menu = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
    Viewport_00128DA0 viewport;
    if (data_001FA1D0 != 1) {
        data_001FA1D0 = 1;
        data_00251D6C->slot73(1);
    }
    if (data_001FA1CC != 0) {
        data_001FA1CC = 0;
        data_00251D6C->slot71(0);
    }
    if (data_00251D6C->slot42(data_00252790.func_0006E130(menu->target)) >= 0) {
        viewport.x = 0;
        viewport.y = 0;
        viewport.width = (int)data_0022C158[menu->layout].view_width;
        viewport.height = (int)data_0022C158[menu->layout].view_height;
        data_00251D6C->slot30(&viewport);
        data_00251D6C->slot24(0);
        data_00251D6C->slot25(-1);
        if (data_00251D6C->slot44() >= 0) {
            if (data_00251D44 != 2) {
                data_00251D44 = 2;
                data_00251D6C->slot82(0, 2);
            }
            data_00251D6C->slot74(0x302, 0x303);
            menu->func_001320E0();
            menu->func_00131F60();
            menu->func_001237A0();
            data_00251D6C->slot42(-1);
            data_00251D6C->slot30(0);
            data_00251D6C->slot45();
        }
    }
    switch (menu->step) {
    case 8:
        for (int i = 0; i < 15; i++) {
            menu->marks_2f09[i] = 1;
        }
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 14:
    case 15:
        for (int j = 0; j < 15; j++) {
            menu->marks_2efa[j] = 1;
        }
        break;
    }
    if (menu->step != 8 || menu->value_1e0 == 0 && menu->value_20c == 1) {
        menu->func_00123240();
    }
}
