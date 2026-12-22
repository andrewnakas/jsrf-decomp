void func_00065C80();
void func_000659C0();
__int64 func_0015FA20();
unsigned long func_0015FA10();
void func_00011C90_14();

// The Direct3D device.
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
    virtual void __stdcall slot42(int value);
    virtual void __stdcall slot43();
    virtual int __stdcall slot44();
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
    virtual void __stdcall slot81(int stage, int value);
    virtual void __stdcall slot82(int stage, int value);
    virtual void __stdcall slot83();
    virtual void __stdcall slot84();
    virtual void __stdcall slot85();
    virtual void __stdcall slot86();
    virtual void __stdcall slot87();
    virtual void __stdcall slot88();
    virtual void __stdcall slot89();
    virtual void __stdcall slot90();
    virtual void __stdcall slot91();
    virtual void __stdcall slot92();
    virtual void __stdcall slot93();
    virtual void __stdcall slot94();
    virtual void __stdcall slot95();
    virtual void __stdcall slot96();
    virtual void __stdcall slot97();
    virtual void __stdcall slot98();
    virtual void __stdcall slot99();
    virtual void __stdcall slot100();
    virtual void __stdcall slot101();
    virtual void __stdcall slot102();
    virtual void __stdcall slot103();
    virtual void __stdcall slot104();
    virtual void __stdcall slot105();
    virtual void __stdcall slot106();
    virtual void __stdcall slot107();
    virtual void __stdcall slot108();
    virtual void __stdcall slot109();
    virtual void __stdcall slot110();
    virtual void __stdcall slot111();
    virtual void __stdcall slot112();
    virtual void __stdcall slot113();
    virtual void __stdcall slot114(int index, float value);
};

// The debug text writer.
struct Interface_00251D68 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __cdecl slot8(int x, int y, const char *format, ...);
};

struct Interface_00251D70 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5(float first, float second, int index);
};

struct Object_000694A0 {
    float func_000694A0(unsigned int index);
};

struct Object_0003E430 {
    void func_0003E430(int value);
    void func_0003E440(int value);
};

extern Device_00251D6C *data_00251D6C;
extern Interface_00251D68 *data_00251D68;
extern Interface_00251D70 *data_00251D70;
extern Object_000694A0 data_00251F5C;
extern int data_00251D40;
extern int data_00251D44;
extern int data_00251D54;
extern int data_00251D58;
extern int data_00251D88;

struct Game {
    char unknown_0000[0x18];
    int debug;
    char unknown_001c[0xc];
    int colour_28;
    int colour_2c;
    int colour_30;
    int colour_34;
    int colour_38;
    int fixed_34;
    int flag_40;
    int flag_44;
    int flag_48;
    int flag_4c;
    int set_40;
    int clear_40;
    int set_44;
    int clear_44;
    int set_48;
    int clear_48;
    int set_4c;
    int clear_4c;
    char unknown_0070[4];
    int unknown_74;
    char unknown_0078[4];
    int fps;
    int tps;
    int tpf;
    char unknown_0088[0xc];
    int mode;
    char unknown_0098[0x39c];
    Object_0003E430 *object;
    char unknown_0438[0x8380];
    __int64 exec;
    __int64 draw;
    char unknown_87c8[8];
    unsigned long field;
    char unknown_87d4[0xc];
    int frames;
    int frames_87e4;

    void func_000123E0();
    void func_00013930();
    void func_00013A80();
};

// Runs a frame: applies the requested flag changes (+0x50 to +0x6c, each calling func_00065C80), packs the colours at
// +0x28 to +0x34 from the settings at 0x251F5C (+0x34 is +0x38 when +0x3c is set) and hands +0x2c / +0x28 to the
// object at +0x434, passes settings 0x1b to 0x21 to 0x251D70 (slot 5) and setting 0x19 to device slot 114, draws the
// frame (func_00013930) and, with +0x18 set, the debug counters; then device slot 46 unless +0x74 is set. In mode 1
// (+0x94) it waits until func_0015FA10 differs from +0x87d0 instead. Counts the frame at +0x87e0 and +0x87e4.
void Game::func_00013A80()
{
    if (set_40)
    {
        func_00065C80();
        flag_40 = 1;
    }
    if (clear_40)
    {
        func_00065C80();
        flag_40 = 0;
    }
    if (set_44)
    {
        func_00065C80();
        flag_44 = 1;
    }
    if (clear_44)
    {
        func_00065C80();
        flag_44 = 0;
    }
    if (set_48)
    {
        func_00065C80();
        flag_48 = 1;
    }
    if (clear_48)
    {
        func_00065C80();
        flag_48 = 0;
    }
    if (set_4c)
    {
        func_00065C80();
        flag_4c = 1;
    }
    if (clear_4c)
    {
        func_00065C80();
        flag_4c = 0;
    }
    set_40 = 0;
    clear_40 = 0;
    set_44 = 0;
    clear_44 = 0;
    set_48 = 0;
    clear_48 = 0;
    set_4c = 0;
    clear_4c = 0;
    func_000659C0();
    unknown_74 = 0;
    func_000123E0();
    if (mode == 0)
    {
        func_0015FA20();
        colour_28 = ((int)data_00251F5C.func_000694A0(8) << 8 |
                    (int)data_00251F5C.func_000694A0(9)) << 8 |
                    (int)data_00251F5C.func_000694A0(10);
        colour_2c = ((int)data_00251F5C.func_000694A0(12) << 8 |
                    (int)data_00251F5C.func_000694A0(13)) << 8 |
                    (int)data_00251F5C.func_000694A0(14);
        colour_30 = (((int)data_00251F5C.func_000694A0(16) << 8 |
                    (int)data_00251F5C.func_000694A0(17)) << 8 |
                    (int)data_00251F5C.func_000694A0(18)) << 8 |
                    (int)data_00251F5C.func_000694A0(19);
        if (!fixed_34)
        {
            colour_34 = ((int)data_00251F5C.func_000694A0(21) << 8 |
                    (int)data_00251F5C.func_000694A0(22)) << 8 |
                    (int)data_00251F5C.func_000694A0(23);
        }
        else
            colour_34 = colour_38;
        Object_0003E430 *lights = object;
        if (lights)
        {
            lights->func_0003E440(colour_2c);
            lights->func_0003E430(colour_28);
        }
        data_00251D70->slot5(data_00251F5C.func_000694A0(0x1b), data_00251F5C.func_000694A0(0x1f), 1);
        data_00251D70->slot5(data_00251F5C.func_000694A0(0x1c), data_00251F5C.func_000694A0(0x20), 2);
        data_00251D70->slot5(data_00251F5C.func_000694A0(0x1d), data_00251F5C.func_000694A0(0x21), 3);
        data_00251D70->slot3();
        data_00251D6C->slot114(0, data_00251F5C.func_000694A0(0x19));
        data_00251D6C->slot114(1, data_00251F5C.func_000694A0(0x19));
        func_00013930();
        if (debug)
        {
            if (data_00251D88 != -1)
            {
                data_00251D88 = -1;
                data_00251D6C->slot42(-1);
            }
            if (data_00251D6C->slot44() >= 0)
            {
                if (data_00251D44 != 1)
                {
                    data_00251D44 = 1;
                    data_00251D6C->slot82(0, 1);
                }
                if (data_00251D54 != -1)
                {
                    data_00251D54 = -1;
                    data_00251D6C->slot81(0, -1);
                }
                if (data_00251D58 != -1)
                {
                    data_00251D58 = -1;
                    data_00251D6C->slot81(1, -1);
                }
                data_00251D68->slot8(0x32, 0x12c, "Object=%d", data_00251D40);
                data_00251D40 = 0;
                data_00251D68->slot8(0x32, 0x140, "Fps=%d", fps);
                data_00251D68->slot8(0x32, 0x154, "Tps=%d", tps);
                data_00251D68->slot8(0x32, 0x168, "Tpf=%d", tpf);
                data_00251D68->slot8(0x32, 0x17c, "Exec =%dus", exec);
                data_00251D68->slot8(0x32, 0x190, "Draw =%dus", draw);
                if (data_00251D44 != 2)
                {
                    data_00251D44 = 2;
                    data_00251D6C->slot82(0, 2);
                }
                func_00011C90_14();
                data_00251D6C->slot45();
            }
        }
        if (!unknown_74)
            data_00251D6C->slot46();
    }
    else if (mode == 1)
    {
        while (func_0015FA10() == field)
            ;
        mode = 0;
        if (!unknown_74)
            data_00251D6C->slot46();
    }
    frames++;
    frames_87e4++;
}
