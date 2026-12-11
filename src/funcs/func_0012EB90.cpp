struct Texture_0012EDC0 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4(void **bits, int first, int second);
    virtual long __stdcall slot5();
};

struct Layer_0012EB90 {
    int id;
    unsigned char flag_04;
    char pad_05;
    unsigned short value_06;
    unsigned short angle_08;
    short pad_0a;
    int w0;
    int w1;
    int w2;
    int w3;
    int w4;
    int w5;
    float scaleX;
    float scaleY;
    int w8;
};

struct Color_0012EB90 {
    int a;
    int b;
    int c;
    int mode;
};

struct Object_00120420 {
    char unknown_000[0x1dc];
    int layout;
    char unknown_1e0[0x846];
    unsigned char slots[0x12a];
    Texture_0012EDC0 *texture;
    char unknown_b54[0x254];
    Layer_0012EB90 layers[15];
    Color_0012EB90 currentColor;
    Color_0012EB90 savedColors[0x21f];
    Layer_0012EB90 savedLayers[1][15];

    void func_0012CB40(int kind, int value);
    int func_0012D6C0(char drive, int kind, int value);
    int func_0012EB90(int kind, int value);
};

// File-static in retail: only the functions 0x12CC40-0x12EEF0 (one source file) refer to data_0025B108..data_0025B114.
static void *data_0025B114;
extern unsigned int data_002284B8[];

// Loads a saved graffiti entry via func_0012CB40 and func_0012D6C0('U', kind, value): copies the
// pixel buffer from data_0025B114 into the texture at +0xb50, then restores and clamps the 15
// layers (+0xda8 from +0x3278) and color parameters (+0x1078 from +0x1088) for slot `slots[value]`.
int Object_00120420::func_0012EB90(int kind, int value)
{
    func_0012CB40(kind, value);
    if (!func_0012D6C0('U', kind, value))
        return 0;

    void *bits;
    texture->slot4(&bits, 0, 0);
    unsigned int *pixels = (unsigned int *)bits;
    for (unsigned int i = 0; i < data_002284B8[layout]; i++)
        pixels[i] = ((unsigned int *)data_0025B114)[i];
    texture->slot5();

    int slot = slots[value];
    for (int j = 0; j < 15; j++) {
        layers[j].id = savedLayers[slot][j].id;
        layers[j].w0 = savedLayers[slot][j].w0;
        layers[j].w1 = savedLayers[slot][j].w1;
        layers[j].w2 = savedLayers[slot][j].w2;
        layers[j].w3 = savedLayers[slot][j].w3;
        layers[j].w4 = savedLayers[slot][j].w4;
        layers[j].w5 = savedLayers[slot][j].w5;
        layers[j].scaleX = savedLayers[slot][j].scaleX;
        layers[j].scaleY = savedLayers[slot][j].scaleY;
        layers[j].w8 = savedLayers[slot][j].w8;
        layers[j].value_06 = savedLayers[slot][j].value_06;
        layers[j].angle_08 = savedLayers[slot][j].angle_08;
        layers[j].flag_04 = savedLayers[slot][j].flag_04;

        if (layers[j].id >= 0x84)
            layers[j].id = -1;
        if (layers[j].scaleX < 0.1f)
            layers[j].scaleX = 0.1f;
        if (layers[j].scaleY < 0.1f)
            layers[j].scaleY = 0.1f;
        if (layers[j].scaleX > 5.0f)
            layers[j].scaleX = 5.0f;
        if (layers[j].scaleY > 5.0f)
            layers[j].scaleY = 5.0f;
        if (layers[j].angle_08 >= 0x50)
            layers[j].angle_08 = 0;
    }

    currentColor.a = savedColors[slot].a;
    currentColor.b = savedColors[slot].b;
    currentColor.c = savedColors[slot].c;
    currentColor.mode = savedColors[slot].mode;
    if (currentColor.mode <= 0 || currentColor.mode > 7)
        currentColor.mode = 3;
    if (currentColor.a < 0 || currentColor.a > 359)
        currentColor.a = 0;
    if (currentColor.b < 0 || currentColor.b > 359)
        currentColor.b = 0;
    if (currentColor.c < 0 || currentColor.c > 359)
        currentColor.c = 0;

    return 1;
}
