struct Object_00043700 {
    int func_00043700();
};

extern Object_00043700 data_001FC724;

struct Object_0006E130 {
    int func_0006E130(int id);
};

extern Object_0006E130 data_00252790;
extern int data_00251D54;

struct Device_00251D6C {
    virtual void __stdcall slot00();
    virtual void __stdcall slot01();
    virtual void __stdcall slot02();
    virtual void __stdcall slot03();
    virtual void __stdcall slot04();
    virtual void __stdcall slot05();
    virtual void __stdcall slot06();
    virtual void __stdcall slot07();
    virtual void __stdcall slot08();
    virtual void __stdcall slot09();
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

extern Device_00251D6C *data_00251D6C;

void *func_00025700(unsigned int index, int first, int second, int third);
void func_0003D610(float x, float y, float scale, unsigned int color, float width, float height, int text);

struct Rect_0020CDE0 {
    float x0;
    float y0;
    float x1;
    float y1;
};

extern Rect_0020CDE0 data_0020CDE0[3];
extern int data_0020CDA4[][3];

struct Vertex_0006FE40 {
    float x;
    float y;
    unsigned int color;
    int flag;
    float u;
    float v;
};

struct Drawer_0006FE40 {
    virtual void __stdcall slot00();
    virtual void __stdcall slot01();
    virtual void __stdcall slot02();
    virtual int __stdcall slot03();
    virtual void __stdcall slot04();
    virtual void __stdcall slot05(Vertex_0006FE40 *verts, int flag);
    virtual void __stdcall slot06();
    virtual void __stdcall slot07();
    virtual void __stdcall slot08(float scale, float z);
    virtual void __stdcall slot09();
    virtual void __stdcall slot10(int mode);
};

struct Object_00071040 {
    char unknown_000[0x4b8];
    Drawer_0006FE40 *drawer_4b8;
    Drawer_0006FE40 *drawers[3];
    char unknown_4c8[0x14];
    unsigned char colors[4];
    int selected;

    void func_00070060(float scale);
};

// Draws the three option boxes (the selected one in the colour at +0x4dc, the others black) with their drawers at
// +0x4bc, the panel from texture need 0x12 with the drawer at +0x4b8, and the selected option's text (func_0003D610).
void Object_00071040::func_00070060(float scale)
{
    Vertex_0006FE40 verts[4];
    for (unsigned int i = 0; i < 3; i++) {
        unsigned int color = 0xff000000;
        if ((int)i == selected) {
            color = (((((0xff << 8) | colors[1]) << 8) | colors[2]) << 8) | colors[3];
        }
        if (drawers[i]->slot03() >= 0) {
            if (data_00251D54 != -1) {
                data_00251D54 = -1;
                data_00251D6C->slot81(0, -1);
            }
            verts[0].x = data_0020CDE0[i].x0;
            verts[0].y = data_0020CDE0[i].y0;
            verts[1].x = data_0020CDE0[i].x1;
            verts[1].y = data_0020CDE0[i].y1;
            verts[0].v = 0.0f;
            verts[0].u = 0.0f;
            verts[1].v = 0.0f;
            verts[1].u = 0.0f;
            verts[0].flag = verts[1].flag = 0;
            verts[0].color = verts[1].color = color;
            drawers[i]->slot08(scale + 0.1f, -0.1f);
            drawers[i]->slot05(verts, 1);
            drawers[i]->slot04();
        }
        drawers[i]->slot10(1);
    }

    if (drawer_4b8->slot03() >= 0) {
        int texture = data_00252790.func_0006E130((int)func_00025700(0x12, 1, 1, 3));
        if (data_00251D54 != texture) {
            data_00251D54 = texture;
            data_00251D6C->slot81(0, texture);
        }
        verts[0].x = verts[2].x = 144.0f;
        verts[0].y = verts[1].y = 185.0f;
        verts[1].x = verts[3].x = 495.0f;
        verts[2].y = verts[3].y = 294.0f;
        verts[0].u = verts[2].u = 0.642578125f;
        verts[0].v = verts[1].v = 0.21875f;
        verts[1].u = verts[3].u = 0.9853515625f;
        verts[2].v = verts[3].v = 0.3251953125f;
        verts[0].color = verts[1].color = verts[2].color = verts[3].color = 0xffffffff;
        verts[0].flag = verts[1].flag = verts[2].flag = verts[3].flag = 0;
        drawer_4b8->slot08(scale + 0.05f, -0.1f);
        drawer_4b8->slot05(verts, 0);
        drawer_4b8->slot04();
    }
    drawer_4b8->slot10(1);
    func_0003D610(160.0f, 200.0f, scale, 0xffffffff, 1.0f, 1.0f, data_0020CDA4[data_001FC724.func_00043700()][selected]);
}
