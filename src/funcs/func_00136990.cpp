// A line batch: slot 3 begins (below 0 on failure), slot 8 sets the width and depth, slot 5 draws lines from vertex
// pairs, slot 4 ends, slot 10 flushes.
struct Vertex_00136990 {
    float x;
    float y;
    unsigned int color;
    int value;
    float u;
    float v;
};

struct Interface_00136690 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5(Vertex_00136990 *vertices, int count);
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8(float width, float depth);
    virtual long __stdcall slot9();
    virtual long __stdcall slot10(int flush);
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

// Member slot of the 0x1DE828 class (0x38 bytes): its state, and the port's id at +0x10.
struct Slot_00134970 {
    int state;
    char unknown_04[0xc];
    int id;
    char unknown_14[0x24];
};

// A line's span: its x and y offset at each end.
struct Span_00136990 {
    float x0;
    float y0;
    float x1;
    float y1;
};

struct Object_00134880 {
    char unknown_000[0x54c];
    Slot_00134970 slots[4];
    char unknown_62c[0x109];
    unsigned char red;
    unsigned char green;
    unsigned char blue;

    void func_00136990(int index);
};

extern Device_00251D6C *data_00251D6C;
extern int data_00251D54;
extern Interface_00136690 *data_0025EC98[4];
extern Vertex_00136990 data_0025ECFC[2];
extern Span_00136990 data_0022CA00[];

// Draws the line under row `index` (102 pixels a row) through its line batch: for a slot with no id a faint dark line
// across (48 to 592, width 4); otherwise, by the slot's state, one of the spans at data_0022CA00 in the colour at
// +0x735 (magenta in state 6, nothing in state 5 or outside 1 to 6), width 110.
void Object_00134880::func_00136990(int index)
{
    if (slots[index].id < 0) {
        Interface_00136690 *line = data_0025EC98[index];
        float y = index * 0x66 + 36.0f;
        if (line->slot3() >= 0) {
            if (data_00251D54 != -1) {
                data_00251D54 = -1;
                data_00251D6C->slot81(0, -1);
            }
            data_0025ECFC[0].x = 48.0f;
            data_0025ECFC[0].y = y;
            data_0025ECFC[0].color = 0x96000000;
            data_0025ECFC[0].value = 0;
            data_0025ECFC[0].u = 0.0f;
            data_0025ECFC[0].v = 0.0f;
            data_0025ECFC[1].x = 592.0f;
            data_0025ECFC[1].y = y + 102.0f;
            data_0025ECFC[1].color = 0x96000000;
            data_0025ECFC[1].value = 0;
            data_0025ECFC[1].u = 0.0f;
            data_0025ECFC[1].v = 0.0f;
            data_0025EC98[index]->slot8(4.0f, -0.1f);
            data_0025EC98[index]->slot5(data_0025ECFC, 1);
            data_0025EC98[index]->slot4();
        }
        data_0025EC98[index]->slot10(1);
        return;
    }
    unsigned int color = 0xff000000 | red << 16 | green << 8 | blue;
    int kind;
    switch (slots[index].state) {
    case 2:
        kind = 1;
        break;
    case 3:
    case 4:
        kind = 2;
        break;
    case 6:
        color = 0xff00ffff;
    case 1:
        kind = 0;
        break;
    default:
        return;
    }
    if (data_0025EC98[index]->slot3() >= 0) {
        if (data_00251D54 != -1) {
            data_00251D54 = -1;
            data_00251D6C->slot81(0, -1);
        }
        data_0025ECFC[0].x = data_0022CA00[kind].x0;
        data_0025ECFC[0].y = index * 0x66 + data_0022CA00[kind].y0;
        data_0025ECFC[0].color = color;
        data_0025ECFC[0].value = 0;
        data_0025ECFC[0].u = 0.0f;
        data_0025ECFC[0].v = 0.0f;
        data_0025ECFC[1].x = data_0022CA00[kind].x1;
        data_0025ECFC[1].y = index * 0x66 + data_0022CA00[kind].y1;
        data_0025ECFC[1].color = color;
        data_0025ECFC[1].value = 0;
        data_0025ECFC[1].u = 0.0f;
        data_0025ECFC[1].v = 0.0f;
        data_0025EC98[index]->slot8(110.0f, -0.1f);
        data_0025EC98[index]->slot5(data_0025ECFC, 1);
        data_0025EC98[index]->slot4();
    }
    data_0025EC98[index]->slot10(1);
}
