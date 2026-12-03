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

struct Line_0020CC90 {
    int language;
    int page;
    int text;
};

extern Line_0020CC90 data_0020CC90[];

struct Vertex_0006FE40 {
    float x;
    float y;
    int color;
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
    char unknown_000[0x4b4];
    Drawer_0006FE40 *drawer;
    char unknown_4b8[0x14];
    int page;

    void func_0006FE40(float scale);
};

void Object_00071040::func_0006FE40(float scale)
{
    Vertex_0006FE40 verts[4];
    if (drawer->slot03() >= 0) {
        int texture = data_00252790.func_0006E130((int)func_00025700(0x12, 1, 1, 3));
        if (data_00251D54 != texture) {
            data_00251D54 = texture;
            data_00251D6C->slot81(0, texture);
        }
        verts[0].x = verts[2].x = 145.0f;
        verts[0].y = verts[1].y = 140.0f;
        verts[1].x = verts[3].x = 495.0f;
        verts[2].y = verts[3].y = 340.0f;
        verts[0].u = verts[2].u = 0.642578125f;
        verts[0].v = verts[1].v = 0.015625f;
        verts[1].u = verts[3].u = 0.9853515625f;
        verts[2].v = verts[3].v = 0.2119140625f;
        verts[0].color = verts[1].color = verts[2].color = verts[3].color = -1;
        verts[0].flag = verts[1].flag = verts[2].flag = verts[3].flag = 0;
        drawer->slot08(scale, -0.1f);
        drawer->slot05(verts, 0);
        drawer->slot04();
    }
    drawer->slot10(1);

    unsigned int y = 0;
    for (int i = 0; data_0020CC90[i].language != -1; i++) {
        if (data_0020CC90[i].language == data_001FC724.func_00043700() &&
            (data_0020CC90[i].page == page || data_0020CC90[i].page == -1)) {
            switch ((unsigned int)data_001FC724.func_00043700()) {
            case 0:
                func_0003D610(170.0f, 170.0f + (float)y, scale, 0xff000000, 0.7f, 0.8f, data_0020CC90[i].text);
                break;
            case 1:
            case 2:
            case 3:
            case 4:
                func_0003D610(170.0f, 170.0f + (float)y, scale, 0xff000000, 0.8f, 0.8f, data_0020CC90[i].text);
                break;
            }
            y += 0x18;
        }
    }
}
