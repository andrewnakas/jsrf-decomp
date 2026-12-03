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

struct Vertex_00138F00 {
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
    virtual long __stdcall slot5(Vertex_00138F00 *vertices, int count);
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8(float depth, float offset);
    virtual long __stdcall slot9();
    virtual long __stdcall slot10(int value);
};

struct Object_0006E130 {
    int func_0006E130(int id);
};

struct Object_00043700 {
    int func_00043700();
};

struct Quotient_0017CB21 {
    int quot;
    int rem;
};

// The class whose table is at 0x1DEA60 (destructor 0x1379E0).
struct Object_001379E0 {
    char unknown_000[0x44];
    unsigned int mode;
    char unknown_048[0xc];
    int value_54;
    char unknown_058[0x27c];
    Interface_00136690 *banner;
    char unknown_2d8[0xf8];
    int last;
    int shown;
    unsigned int alpha;
    int fading;

    void func_00138F00(float depth);
};

extern Device_00251D6C *data_00251D6C;
extern int data_00251D54;
extern Object_0006E130 data_00252790;
extern Object_00043700 data_001FC724;

void *func_00025700(unsigned int index, int first, int second, int third);
Quotient_0017CB21 func_0017CB21(int numerator, int denominator);

// Draws the banner for the value at +0x54 with the drawer at +0x2d4 at `depth` (offset -0.1) in modes 2 and up:
// cell (shown % 3, shown / 3) of texture 2 of group 0x12 on a 266x222 quad at (292, 70), 14 higher when
// func_00043700 of 0x1FC724 says so. A change of value fades the old one out by 8 a frame (+0x3dc set) before the
// new one fades back in; below mode 2 the state is reset.
void Object_001379E0::func_00138F00(float depth)
{
    if (mode >= 2) {
        if (fading != 0) {
            if (alpha > 8) {
                alpha -= 8;
            } else {
                fading = 0;
                shown = value_54;
            }
        } else if (alpha < 0xf8) {
            alpha += 8;
        } else {
            shown = value_54;
        }
        if (last == -1) {
            shown = value_54;
        } else if (fading == 0 && value_54 != last) {
            fading = 1;
            shown = last;
        }
        last = value_54;
        if (banner->slot3() >= 0) {
            int texture = data_00252790.func_0006E130((int)func_00025700(0x12, 1, 1, 2));
            if (data_00251D54 != texture) {
                data_00251D54 = texture;
                data_00251D6C->slot81(0, texture);
            }
            float offset = 0.0f;
            if (data_001FC724.func_00043700()) {
                offset = -14.0f;
            }
            Vertex_00138F00 vertices[4];
            vertices[0].x = vertices[2].x = 292.0f;
            vertices[0].y = vertices[1].y = 70.0f + offset;
            vertices[1].x = vertices[3].x = 558.0f;
            vertices[2].y = vertices[3].y = offset + 222.0f;
            Quotient_0017CB21 cell = func_0017CB21(shown, 3);
            vertices[0].color = vertices[1].color = vertices[2].color = vertices[3].color = (alpha << 24) | 0xffffff;
            vertices[0].u = vertices[2].u = cell.rem * 0.259765625f;
            vertices[0].value_0c = vertices[1].value_0c = vertices[2].value_0c = vertices[3].value_0c = 0;
            vertices[0].v = vertices[1].v = 0.470703125f + cell.quot * 0.1484375f;
            vertices[1].u = vertices[3].u = cell.rem * 0.259765625f + 0.259765625f;
            vertices[2].v = vertices[3].v = cell.quot * 0.1484375f + 0.619140625f;
            banner->slot8(depth, -0.1f);
            banner->slot5(vertices, 0);
            banner->slot4();
        }
        banner->slot10(1);
    } else {
        shown = last = -1;
        alpha = 7;
        fading = 0;
    }
}
