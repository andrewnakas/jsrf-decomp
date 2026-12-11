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

struct Vertex_001388F0 {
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
    virtual long __stdcall slot5(Vertex_001388F0 *vertices, int count);
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8(float depth, float offset);
    virtual long __stdcall slot9();
    virtual long __stdcall slot10(int value);
};

struct Object_0006E130 {
    int func_0006E130(int id);
};

// A position in data_0022D9A8.
struct Point_001388F0 {
    float x;
    float y;
};

// The class whose table is at 0x1DEA60 (destructor 0x1379E0).
struct Object_001379E0 {
    char unknown_000[0x4c];
    int value_4c;
    int value_50;
    unsigned int value_54;
    char unknown_058[0x2d4];
    Interface_00136690 *icons[6];
    char unknown_344[0x84];
    unsigned int first;
    unsigned int second;

    void func_001388F0(float depth);
};

extern Device_00251D6C *data_00251D6C;
extern int data_00251D54;
extern Object_0006E130 data_00252790;
extern Point_001388F0 data_0022D9A8[6];

void *func_00025700(unsigned int index, int first, int second, int third);

// Draws up to six 29x21 icons with the drawers at +0x32c at `depth` (offset -0.1), at the positions of
// data_0022D9A8: the numbers +0x3c8 and +0x3cc (with +0x50 set: 4, +0x3c8, +0x3cc, 4, 4 after the first), each a
// column of texture 2 of group 0x12. Nothing below step 6 of +0x54 unless +0x4c is set.
void Object_001379E0::func_001388F0(float depth)
{
    if (value_4c == 0 && value_54 < 6) {
        return;
    }
    unsigned int numbers[6];
    numbers[2] = 0xffffffff;
    numbers[3] = 0xffffffff;
    numbers[4] = 0xffffffff;
    numbers[5] = 0xffffffff;
    if (value_50 == 0) {
        numbers[0] = first;
        numbers[1] = second;
    } else {
        numbers[0] = first;
        numbers[1] = 4;
        numbers[2] = first;
        numbers[3] = second;
        numbers[4] = 4;
        numbers[5] = 4;
    }
    for (unsigned int i = 0; i < 6; i++) {
        unsigned int number = numbers[i];
        if (number == 0xffffffff) {
            continue;
        }
        if (icons[i]->slot3() >= 0) {
            int texture = data_00252790.func_0006E130((int)func_00025700(0x12, 1, 1, 2));
            if (data_00251D54 != texture) {
                data_00251D54 = texture;
                data_00251D6C->slot81(0, texture);
            }
            Vertex_001388F0 vertices[4];
            vertices[0].x = vertices[2].x = data_0022D9A8[i].x;
            vertices[0].y = vertices[1].y = data_0022D9A8[i].y;
            vertices[1].x = vertices[3].x = data_0022D9A8[i].x + 29.0f;
            vertices[2].y = vertices[3].y = data_0022D9A8[i].y + 21.0f;
            vertices[0].u = vertices[2].u = 0.626953125f + number * 0.029296875f;
            vertices[0].v = vertices[1].v = 0.001953125f;
            vertices[1].u = vertices[3].u = number * 0.029296875f + 0.65625f;
            vertices[2].v = vertices[3].v = 0.0234375f;
            vertices[0].color = vertices[1].color = vertices[2].color = vertices[3].color = 0xffffffff;
            vertices[0].value_0c = vertices[1].value_0c = vertices[2].value_0c = vertices[3].value_0c = 0;
            icons[i]->slot8(depth, -0.1f);
            icons[i]->slot5(vertices, 0);
            icons[i]->slot4();
        }
        icons[i]->slot10(1);
    }
}
