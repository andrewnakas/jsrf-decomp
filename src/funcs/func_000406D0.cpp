void func_001BA9C0();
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
    virtual void __stdcall slot74();
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78();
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

// The three effects of one kind of model (0x24 bytes each).
struct Effects_000406D0 {
    Effect_00047B10 *plain;
    char unknown_04[0xc];
    Effect_00047B10 *fourth;
    char unknown_14[0xc];
    Effect_00047B10 *first;
};

struct Context_00251D7C {
    char unknown_000[0x460];
    Effects_000406D0 effects[4];
    Effect_00047B10 *outlines[27];
    Effect_00047B10 *skinFourth;
    Effect_00047B10 *skin;
};

extern Context_00251D7C *data_00251D7C;

extern int data_001FA1CC;
extern int data_00251D40;
extern int data_00251D54;
extern int data_00251D58;
extern int data_00251D5C;

// The constant 0 of the skinned effects.
extern float data_001F8BBC[4];

struct Part_000406D0 {
    int first;
    int second;
    char unknown_08[4];
    unsigned int texture;
    int colour;
    char unknown_14[0xc];
};

struct Mesh_000406D0 {
    int data;
    char unknown_04[8];
    Part_000406D0 *parts;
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

struct Colour_000406D0 {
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
    Mesh_000406D0 *mesh;
    int kind;
    char unknown_14[4];
    int index;
    unsigned int matrixCount;
    char unknown_20[4];
    unsigned int flags;
    char unknown_28[0x1c];
    int texture;
    Colour_000406D0 colour;
    float alpha;
    float raise;
    char unknown_60[0x14];
    float weights[5];
    float scales[5];
    int skinTexture;

    int func_000476C0(unsigned int index);
    void func_00047B10(Owner_000477C0 *owner, Effect_00047B10 *effect);
};

// The class whose table is at 0x1CA5A8 (constructor 0x40540).
struct Object_00040540 : Object_00047470 {
    void func_000406D0(Matrix_001BA950 *matrices);
};

#define SET_STAGE(cache, stage, value) \
    if (cache != (value)) { \
        cache = (value); \
        data_00251D6C->slot81(stage, (value)); \
    }

// Skinned draw of slot 5 of the table at 0x1CA5A8: as func_00049B20 with the texture at +0x9c in stage 2, the
// skin effect (0x251D7C +0x55c for kind 4, else +0x560) begun inside the model's effect, constant 0 from 0x1F8BBC,
// the colour plus +0x5c as constant 2, two empty blocks (6 and 7), each matrix (func_001BA8F0) as constants 11 + 4 i
// and the five pairs at +0x74 / +0x88 as constants 0x5b..0x5f. Each part is drawn through the surface's slot 22.
void Object_00040540::func_000406D0(Matrix_001BA950 *matrices)
{
    if (data_001FA1CC != 0) {
        data_001FA1CC = 0;
        data_00251D6C->slot71(0);
    }
    SET_STAGE(data_00251D5C, 2, data_00252790.func_0006E130(skinTexture));
    Effects_000406D0 *effects = &data_00251D7C->effects[index];
    Effect_00047B10 *effect;
    Effect_00047B10 *skin;
    if (kind == 4) {
        effect = effects->fourth;
        SET_STAGE(data_00251D58, 1, data_00252790.func_0006E130(texture));
        data_00251D6C->slot85(1, 0);
        skin = data_00251D7C->skinFourth;
    } else {
        if (flags & 1)
            effect = effects->first;
        else
            effect = effects->plain;
        skin = data_00251D7C->skin;
    }
    if (effect->slot3() >= 0) {
        if (skin->slot3() >= 0) {
            Colour_000406D0 values = colour;
            values.alpha += raise;
            effect->slot5(0, data_001F8BBC, 1);
            effect->slot5(2, &values.red, 1);
            effect->slot5(6, 0, 0x30);
            effect->slot5(7, 0, 3);
            func_001BA9C0();
            unsigned int i;
            for (i = 0; i < matrixCount; i++) {
                func_001BA8F0(&matrices[i]);
                effect->slot5(11 + i * 4, 0, 2);
            }
            func_001BAA50();
            for (i = 0; i < 5; i++) {
                float pair[4];
                pair[0] = weights[i];
                pair[1] = 0.0f;
                pair[2] = scales[i];
                pair[3] = 0.0f;
                effect->slot5(0x5b + i, pair, 1);
            }
            Part_000406D0 *part = mesh->parts;
            for (i = 0; i < mesh->count; part++, i++) {
                unsigned int value;
                data_00251D6C->slot111(part->colour, 1, &value);
                float tint[4];
                tint[0] = (float)((value >> 16) & 0xff) * (1.0f / 255.0f);
                tint[1] = (float)((value >> 8) & 0xff) * (1.0f / 255.0f);
                tint[2] = (float)(value & 0xff) * (1.0f / 255.0f);
                tint[3] = (float)(value >> 24) * (1.0f / 255.0f);
                if (alpha >= 0.0f)
                    tint[3] = alpha;
                effect->slot5(1, tint, 1);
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
    if (flags & 0x10)
        func_00047B10((Owner_000477C0 *)this, data_00251D7C->outlines[index]);
}
