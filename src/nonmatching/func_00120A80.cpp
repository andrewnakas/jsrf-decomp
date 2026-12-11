/* fuzzy: 98.3 */
// One corner of a textured quad (0x18 bytes).
struct Vertex_00120A80 {
    float x;
    float y;
    unsigned int color;
    unsigned int value_0c;
    float u;
    float v;
};

// The drawers at data_00258BC0.
struct Interface_001205D0 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5(Vertex_00120A80 *vertices, int value);
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8(float depth, float offset);
    virtual long __stdcall slot9();
    virtual long __stdcall slot10(int value);
};

extern Interface_001205D0 *data_00258BC0[5];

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

struct Object_0006E130 {
    int func_0006E130(int id);
};

extern Object_0006E130 data_00252790;

// The texture last given to the device.
extern int data_00251D54;

// The quad the drawers at data_00258BC0 draw.
extern Vertex_00120A80 data_00258B00[4];

// Where each piece starts on the screen and in the texture.
struct Corner_00120F40 {
    float x;
    float y;
};

extern Corner_00120F40 data_00225B74[];

// Each piece's size in pixels.
struct Size_001212C0 {
    int width;
    int height;
};

extern Size_001212C0 data_00225B4C[];

// Where each piece goes on the screen and its scale there.
struct Place_00120A80 {
    float x;
    float y;
    float scale;
};

extern Place_00120A80 data_00225C7C[];

struct Object_00120420 {
    char unknown_000[0x908];
    int texture;

    void func_00120A80(int index, unsigned int color);
};

// Draws piece `index` of the texture at 0x908 through its drawer at data_00258BC0 (slots 3, 5, 4, 8 with 2 and
// -0.1, 10 with 1): a quad of the colour from the piece's place (0x225C7C) by its pixel size times the place's
// scale, its texture coordinates from the piece's corner (0x225B74) by the pixel size; setting the texture on stage
// 0 when it changed.
void Object_00120420::func_00120A80(int index, unsigned int color)
{
    float x = data_00225B74[index].x;
    float y = data_00225B74[index].y;
    if (data_00258BC0[index]->slot3() >= 0) {
        if (data_00251D54 != data_00252790.func_0006E130(texture)) {
            data_00251D54 = data_00252790.func_0006E130(texture);
            data_00251D6C->slot81(0, data_00252790.func_0006E130(texture));
        }
        data_00258B00[0].x = data_00225C7C[index].x;
        data_00258B00[0].y = data_00225C7C[index].y;
        data_00258B00[0].color = color;
        data_00258B00[0].value_0c = 0;
        data_00258B00[0].u = x;
        data_00258B00[0].v = y;
        data_00258B00[1].x = data_00225B4C[index].width * data_00225C7C[index].scale + data_00225C7C[index].x;
        data_00258B00[1].y = data_00225C7C[index].y;
        data_00258B00[1].color = color;
        data_00258B00[1].value_0c = 0;
        data_00258B00[1].u = data_00225B4C[index].width + x;
        data_00258B00[1].v = y;
        data_00258B00[2].x = data_00225C7C[index].x;
        data_00258B00[2].y = data_00225B4C[index].height * data_00225C7C[index].scale + data_00225C7C[index].y;
        data_00258B00[2].color = color;
        data_00258B00[2].value_0c = 0;
        data_00258B00[2].u = x;
        data_00258B00[2].v = data_00225B4C[index].height + y;
        data_00258B00[3].x = data_00225B4C[index].width * data_00225C7C[index].scale + data_00225C7C[index].x;
        data_00258B00[3].y = data_00225B4C[index].height * data_00225C7C[index].scale + data_00225C7C[index].y;
        data_00258B00[3].color = color;
        data_00258B00[3].value_0c = 0;
        data_00258B00[3].u = data_00225B4C[index].width + x;
        data_00258B00[3].v = data_00225B4C[index].height + y;
        data_00258BC0[index]->slot5(data_00258B00, 0);
        data_00258BC0[index]->slot4();
        data_00258BC0[index]->slot8(2.0f, -0.1f);
        data_00258BC0[index]->slot10(1);
    }
}
