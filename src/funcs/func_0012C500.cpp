// The device at data_00251D6C: slot 81 sets a stage's texture.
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

// One corner of a textured quad (0x18 bytes).
struct Vertex_0012C500 {
    float x;
    float y;
    unsigned int color;
    unsigned int value_0c;
    float u;
    float v;
};

// The sprite drawer at data_002590D0: slot 3 begins, slot 5 draws, slot 4 ends, slot 10 flushes.
struct Interface_0012BDF0 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5(Vertex_0012C500 *vertices, int value);
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8(float depth, float offset);
    virtual long __stdcall slot9();
    virtual long __stdcall slot10(int value);
};

struct Object_0006E130 {
    int func_0006E130(int id);
};

struct Object_00120420 {
    char unknown_000[0x8b0];
    int texture;
    char unknown_8b4[0x2e8];
    float scrollX;
    float scrollY;
    char unknown_ba4[0x1c];
    int brush;

    void func_0012C010();
    void func_0012C500();
};

extern Device_00251D6C *data_00251D6C;
extern int data_00251D54;
extern Object_0006E130 data_00252790;
extern Interface_0012BDF0 *data_002590D0;

// The quads of the swatch panel: the colour swatch and its marker, the brush swatch, the frame.
extern Vertex_0012C500 data_0025900C[4];
extern Vertex_0012C500 data_00258FA8[4];
extern Vertex_0012C500 data_00259070[4];

// Paints the swatches (func_0012C010) and draws the panel through the drawer at data_002590D0 with the texture at
// +0x8b0 on stage 0 (set when it changed): the colour swatch from (420, 358) to (580, 438), the marker at the scroll
// (+0xb9c, +0xba0) tenths, the brush at +0xbc0 from its row of the brush strip, and the frame at (394, 364). Then
// slot 10 (-1) either way.
inline void draw(Vertex_0012C500 *vertices, int count)
{
    data_002590D0->slot8(2.0f, -0.1f);
    data_002590D0->slot5(vertices, count);
}

void Object_00120420::func_0012C500()
{
    func_0012C010();
    if (data_002590D0->slot3() >= 0) {
        if (data_00251D54 != data_00252790.func_0006E130(texture)) {
            data_00251D54 = data_00252790.func_0006E130(texture);
            data_00251D6C->slot81(0, data_00252790.func_0006E130(texture));
        }
        data_0025900C[2].x = 420.0f;
        data_0025900C[2].y = 358.0f;
        data_0025900C[2].color = 0xffffffff;
        data_0025900C[2].value_0c = 0;
        data_0025900C[2].u = 0.0f;
        data_0025900C[2].v = 0.0f;
        data_0025900C[3].x = 580.0f;
        data_0025900C[3].y = 438.0f;
        data_0025900C[3].color = 0xffffffff;
        data_0025900C[3].value_0c = 0;
        data_0025900C[3].u = 160.0f;
        data_0025900C[3].v = 80.0f;
        draw(&data_0025900C[2], 1);
        data_0025900C[0].x = scrollX * 10.0f;
        data_0025900C[0].x += 420.0f;
        data_0025900C[0].y = scrollY * 10.0f;
        data_0025900C[0].y += 358.0f;
        data_0025900C[0].color = 0xffffffff;
        data_0025900C[0].value_0c = 0xffffffff;
        data_0025900C[0].u = 200.0f;
        data_0025900C[0].v = 0.0f;
        data_0025900C[1].x = scrollX * 10.0f;
        data_0025900C[1].x += 430.0f;
        data_0025900C[1].y = scrollY * 10.0f;
        data_0025900C[1].y += 358.0f;
        data_0025900C[1].color = 0xffffffff;
        data_0025900C[1].value_0c = 0xffffffff;
        data_0025900C[1].u = 210.0f;
        data_0025900C[1].v = 0.0f;
        data_0025900C[2].x = scrollX * 10.0f;
        data_0025900C[2].x += 420.0f;
        data_0025900C[2].y = scrollY * 10.0f;
        data_0025900C[2].y += 368.0f;
        data_0025900C[2].color = 0xffffffff;
        data_0025900C[2].value_0c = 0xffffffff;
        data_0025900C[2].u = 200.0f;
        data_0025900C[2].v = 10.0f;
        data_0025900C[3].x = scrollX * 10.0f;
        data_0025900C[3].x += 430.0f;
        data_0025900C[3].y = scrollY * 10.0f;
        data_0025900C[3].y += 368.0f;
        data_0025900C[3].color = 0xffffffff;
        data_0025900C[3].value_0c = 0xffffffff;
        data_0025900C[3].u = 210.0f;
        data_0025900C[3].v = 10.0f;
        draw(data_0025900C, 0);
        data_00258FA8[0].x = 390.0f;
        data_00258FA8[0].y = 404.0f;
        data_00258FA8[0].color = 0xffffffff;
        data_00258FA8[0].value_0c = 0;
        data_00258FA8[0].u = (float)(brush * 24);
        data_00258FA8[0].v = 200.0f;
        data_00258FA8[1].x = 414.0f;
        data_00258FA8[1].y = 404.0f;
        data_00258FA8[1].color = 0xffffffff;
        data_00258FA8[1].value_0c = 0;
        data_00258FA8[1].u = (float)(brush * 24) + 24.0f;
        data_00258FA8[1].v = 200.0f;
        data_00258FA8[2].x = 390.0f;
        data_00258FA8[2].y = 428.0f;
        data_00258FA8[2].color = 0xffffffff;
        data_00258FA8[2].value_0c = 0;
        data_00258FA8[2].u = (float)(brush * 24);
        data_00258FA8[2].v = 224.0f;
        data_00258FA8[3].x = 414.0f;
        data_00258FA8[3].y = 428.0f;
        data_00258FA8[3].color = 0xffffffff;
        data_00258FA8[3].value_0c = 0;
        data_00258FA8[3].u = (float)(brush * 24) + 24.0f;
        data_00258FA8[3].v = 224.0f;
        draw(data_00258FA8, 0);
        data_00259070[0].x = 394.0f;
        data_00259070[0].y = 364.0f;
        data_00259070[0].color = 0xffffffff;
        data_00259070[0].value_0c = 0;
        data_00259070[0].u = 200.0f;
        data_00259070[0].v = 50.0f;
        data_00259070[1].x = 414.0f;
        data_00259070[1].y = 364.0f;
        data_00259070[1].color = 0xffffffff;
        data_00259070[1].value_0c = 0;
        data_00259070[1].u = 220.0f;
        data_00259070[1].v = 50.0f;
        data_00259070[2].x = 394.0f;
        data_00259070[2].y = 384.0f;
        data_00259070[2].color = 0xffffffff;
        data_00259070[2].value_0c = 0;
        data_00259070[2].u = 200.0f;
        data_00259070[2].v = 70.0f;
        data_00259070[3].x = 414.0f;
        data_00259070[3].y = 384.0f;
        data_00259070[3].color = 0xffffffff;
        data_00259070[3].value_0c = 0;
        data_00259070[3].u = 220.0f;
        data_00259070[3].v = 70.0f;
        draw(data_00259070, 0);
        data_002590D0->slot4();
    }
    data_002590D0->slot10(-1);
}
