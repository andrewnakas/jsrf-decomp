void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();

// A world matrix (0x40 bytes).
struct Matrix_001BA950 {
    float m[4][4];
};

void __fastcall func_001BA8F0(Matrix_001BA950 *matrix);

struct Object_0006E130 {
    int func_0006E130(int id);
};

extern Object_0006E130 data_00252790;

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
    virtual void __stdcall slot71(int value);
    virtual void __stdcall slot72();
    virtual void __stdcall slot73();
    virtual void __stdcall slot74(int source, int destination);
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78(int value);
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual void __stdcall slot81(int stage, int texture);
    virtual void __stdcall slot82(int stage, int value);
    virtual void __stdcall slot83();
    virtual void __stdcall slot84();
    virtual void __stdcall slot85(int first, int second);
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
    virtual void __stdcall slot111(int id, int kind, unsigned int *colour);
};

extern Device_00251D6C *data_00251D6C;

// A vertex shader effect: slot 3 begins, slot 4 ends, slot 5 sets constants.
struct Effect_00047B10 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5(int index, const float *values, int count);
};

// The effects of one kind of model (0x24 bytes each): 0 plain, 4 with stage 1, 5 to 7 animated, 8 untinted.
struct Effects_00041BF0 {
    Effect_00047B10 *effects[9];
};

struct Context_00251D7C {
    char unknown_000[0x3c0];
    Effects_00041BF0 effects[4];
    Effect_00047B10 *outlines[4];
    char unknown_460[0xec];
    Effect_00047B10 *skins[6];
};

extern Context_00251D7C *data_00251D7C;

extern int data_001FA1CC;
extern int data_00251D40;
extern int data_00251D54;
extern int data_00251D58;
extern int data_00251D5C;
extern int data_00251D60;

// The constant 0 of the plain effects.
extern float data_001F8BF8[4];

struct Part_00041BF0 {
    int first;
    int second;
    char unknown_08[4];
    unsigned int texture;
    int colour;
    char unknown_14[0xc];
};

struct Mesh_00041BF0 {
    int data;
    char unknown_04[8];
    Part_00041BF0 *parts;
    unsigned int count;
};

struct Surface_000476F0 {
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
    virtual void __stdcall slot22(int data, int first, int second);
};

struct Colour_00041BF0 {
    float red;
    float green;
    float blue;
    float alpha;
};

struct Owner_000477C0;

struct Object_00047470 {
    virtual ~Object_00047470();

    Surface_000476F0 *surface;
    char unknown_08[4];
    Mesh_00041BF0 *mesh;
    int kind;
    char unknown_14[4];
    int index;
    unsigned int matrixCount;
    char unknown_20[4];
    unsigned int flags;
    char unknown_28[0x1c];
    int texture;
    Colour_00041BF0 colour;
    float alpha;
    float raise;
    char unknown_60[0x14];
    float skinFirst;
    float skinSecond;
    float fourthFirst;
    float fourthSecond;
    int skinTexture;
    int skinStages;

    int func_000476C0(unsigned int index);
    void func_00047B10(Owner_000477C0 *owner, Effect_00047B10 *effect);
};

// The class whose table is at 0x1CA5CC (constructor 0x416C0).
struct Object_000416C0 : Object_00047470 {
    void func_00041700(Matrix_001BA950 *matrices, Object_00047470 *model);
};

#define SET_STAGE(cache, stage, value) \
    if (cache != (value)) { \
        cache = (value); \
        data_00251D6C->slot81(stage, (value)); \
    }

// Draw of mode 5 without per-part blend modes (func_00047690 / func_00047820 of the table at 0x1CA5CC): kind 4 uses
// effect 4 with the texture +0x44 on stage 1 and the first skin, the others effect 8 (flag 1 of +0x24) or 0 and the
// second skin; constant 2 is the colour with +0x5c added to its alpha, constant 4 is (0, +0x7c, 0, +0x80) and the
// skin gets (0, 0, 0, +0x74) and (0, 0, 0, +0x78). Each part is drawn with its own tint (alpha +0x58 when not
// negative) and texture; the texture +0x84 is on stage 2 (and on stage 3 when +0x88 is 1). The model's outline is
// drawn at the end.
void Object_000416C0::func_00041700(Matrix_001BA950 *matrices, Object_00047470 *model)
{
    if (data_001FA1CC != 0) {
        data_001FA1CC = 0;
        data_00251D6C->slot71(0);
    }
    SET_STAGE(data_00251D5C, 2, data_00252790.func_0006E130(skinTexture));
    if (skinStages == 1)
        SET_STAGE(data_00251D60, 3, data_00252790.func_0006E130(skinTexture));
    Effects_00041BF0 *effects = &data_00251D7C->effects[index];
    Effect_00047B10 *effect;
    Effect_00047B10 *skin;
    if (kind == 4) {
        effect = effects->effects[4];
        SET_STAGE(data_00251D58, 1, data_00252790.func_0006E130(texture));
        data_00251D6C->slot85(1, 0);
        skin = data_00251D7C->skins[0];
    } else {
        if (flags & 1)
            effect = effects->effects[8];
        else
            effect = effects->effects[0];
        skin = data_00251D7C->skins[1];
    }
    if (effect->slot3() >= 0) {
        if (skin->slot3() >= 0) {
            float fourth[4];
            fourth[0] = 0.0f;
            fourth[1] = fourthFirst;
            fourth[2] = 0.0f;
            fourth[3] = fourthSecond;
            Colour_00041BF0 tint = colour;
            tint.alpha += raise;
            effect->slot5(0, data_001F8BF8, 1);
            effect->slot5(2, &tint.red, 1);
            effect->slot5(4, fourth, 1);
            effect->slot5(6, 0, 0x30);
            effect->slot5(7, 0, 3);
            float constants[8];
            constants[0] = 0.0f;
            constants[1] = 0.0f;
            constants[2] = 0.0f;
            constants[3] = skinFirst;
            constants[4] = 0.0f;
            constants[5] = 0.0f;
            constants[6] = 0.0f;
            constants[7] = skinSecond;
            skin->slot5(0, constants, 2);
            func_001BA9C0();
            for (unsigned int j = 0; j < matrixCount; j++) {
                func_001BA8F0(&matrices[j]);
                effect->slot5(11 + j * 4, 0, 2);
            }
            func_001BAA50();
            Part_00041BF0 *part = mesh->parts;
            for (unsigned int i = 0; i < mesh->count; part++, i++) {
                unsigned int value;
                data_00251D6C->slot111(part->colour, 1, &value);
                float shade[4];
                shade[0] = (float)((value >> 16) & 0xff) * (1.0f / 255.0f);
                shade[1] = (float)((value >> 8) & 0xff) * (1.0f / 255.0f);
                shade[2] = (float)(value & 0xff) * (1.0f / 255.0f);
                shade[3] = (float)(value >> 24) * (1.0f / 255.0f);
                if (alpha >= 0.0f)
                    shade[3] = alpha;
                effect->slot5(1, shade, 1);
                SET_STAGE(data_00251D54, 0, func_000476C0(part->texture));
                surface->slot22(mesh->data, part->first, part->second);
                data_00251D40++;
            }
            skin->slot4();
        }
        effect->slot4();
    }
    if (kind == 4) {
        data_00251D6C->slot85(1, 1);
        SET_STAGE(data_00251D58, 1, -1);
    }
    SET_STAGE(data_00251D5C, 2, -1);
    SET_STAGE(data_00251D60, 3, -1);
    if (flags & 0x10)
        func_00047B10((Owner_000477C0 *)model, data_00251D7C->outlines[index]);
}
