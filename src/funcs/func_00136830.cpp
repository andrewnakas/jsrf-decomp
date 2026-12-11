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
    virtual void __stdcall slot81(int first, int second);
};

struct Vertex_00136830 {
    float x;
    float y;
    unsigned int color;
    int value_0c;
    float u;
    float v;
};

// The sprite drawer interface (as at data_0025ECF8).
struct Interface_00136690 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5(Vertex_00136830 *vertices, int count);
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8(float depth, float offset);
    virtual long __stdcall slot9();
    virtual long __stdcall slot10(int value);
};

// A line from (x0, y0) to (x1, y1).
struct Line_00136830 {
    float x0;
    float y0;
    float x1;
    float y1;
};

// Member slot of the 0x1DE828 class (0x38 bytes).
struct Slot_00136830 {
    int state;
    char unknown_04[0x10];
    unsigned int column;
    char unknown_18[0x20];
};

struct Object_00134880 {
    char unknown_000[0x54c];
    Slot_00136830 slots[4];
    char unknown_62c[0x10c];
    unsigned char pulse;

    void func_00136830(int port);
};

extern Device_00251D6C *data_00251D6C;
extern int data_00251D54;
extern Interface_00136690 *data_0025EBE8[4][5];
extern Line_00136830 data_0022C960[5];
extern Vertex_00136830 data_0025E3B0[2];

// Draws port `port`'s five lines of data_0022C960 (moved down 102 per port) with the interfaces of data_0025EBE8,
// red (0xff640000), the current column (0-4, or 5-9 less 5) in a red pulsing with the byte at +0x738; no texture.
void Object_00134880::func_00136830(int port)
{
    unsigned int column = slots[port].column;
    if (column >= 5) {
        column -= 5;
    }
    for (int i = 0; i < 5; i++) {
        unsigned int color;
        if (i == column) {
            color = 0xff000000 | pulse << 16;
        } else {
            color = 0xff640000;
        }
        if (data_0025EBE8[port][i]->slot3() >= 0) {
            if (data_00251D54 != -1) {
                data_00251D54 = -1;
                data_00251D6C->slot81(0, -1);
            }
            data_0025E3B0[0].x = data_0022C960[i].x0;
            float y = (float)(port * 102);
            data_0025E3B0[0].y = y + data_0022C960[i].y0;
            data_0025E3B0[0].color = color;
            data_0025E3B0[0].value_0c = 0;
            data_0025E3B0[0].u = 0;
            data_0025E3B0[0].v = 0;
            data_0025E3B0[1].x = data_0022C960[i].x1;
            data_0025E3B0[1].y = y + data_0022C960[i].y1;
            data_0025E3B0[1].color = color;
            data_0025E3B0[1].value_0c = 0;
            data_0025E3B0[1].u = 0;
            data_0025E3B0[1].v = 0;
            data_0025EBE8[port][i]->slot8(110.0f, -0.1f);
            data_0025EBE8[port][i]->slot5(data_0025E3B0, 1);
            data_0025EBE8[port][i]->slot4();
        }
        data_0025EBE8[port][i]->slot10(1);
    }
}
