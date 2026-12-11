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
    virtual void __stdcall slot26(int state, Matrix_001BA950 *matrix, int unknown);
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

int func_0005BCE0(unsigned int flags, struct Frame_000479D0 *frame);

// A vertex shader effect: slot 3 begins, slot 4 ends, slot 5 sets constants.
struct Effect_00047B10 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5(int index, const float *values, int count);
};

// The effects of one kind of skinned model (+0x2d8 of 0x251D7C, 0x24 bytes each): 0 plain, 1-4 with stage 1,
// 5 to 7 animated, 8 untinted.
struct Effects_0003D830 {
    Effect_00047B10 *effects[9];
};

struct Vector3 {
    float x;
    float y;
    float z;
};

// A row of the texture transform: func_0014C370 scales the first three.
struct Row_0003D830 {
    Vector3 xyz;
    float w;
};

struct Context_00251D7C {
    char unknown_000[0x378];
    Effects_0003D830 effects[4];
    char unknown_408[0x170];
    Row_0003D830 rows[2];
};

extern Context_00251D7C *data_00251D7C;

struct Game {
    char unknown_0000[0x87e4];
    unsigned int frame;
};

extern Game *data_0022FCE0;

void __fastcall func_0014C370(Vector3 *out, const Vector3 *in, float scale);

// The object at 0x251F5C: a table of 0x5e floats.
struct Object_000694A0 {
    float func_000694A0(unsigned int index);
};

extern Object_000694A0 data_00251F5C;

// Source and destination blend of each blend mode.
struct Blend_001CAEF8 {
    int source;
    int destination;
};

extern Blend_001CAEF8 data_001CAEF8[];
// The render state 1 value of each blend mode.
extern int data_001CAEC0[];
// Frames per step of each blend mode's animation.
extern unsigned int data_001CAF30[];

extern int data_001FA1CC;
extern int data_00251D40;
extern int data_00251D48;
extern int data_00251D54;
extern int data_00251D58;
extern int data_00251D84;

// One part of a mesh (0x20 bytes): two draw arguments, its texture slot and the colour id at +0x10.
struct Part_0003D830 {
    int first;
    int second;
    char unknown_08[4];
    unsigned int texture;
    int colour;
    char unknown_14[0xc];
};

// The mesh at +0xc: the parts (+0xc) and their count (+0x10).
struct Mesh_0003D830 {
    int data;
    char unknown_04[8];
    Part_0003D830 *parts;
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

// The owner passed as the argument: its matrices at +0x20.
struct Owner_0003D830 {
    char unknown_00[0x20];
    Matrix_001BA950 *matrices;
};

struct Object_00047470 {
    virtual ~Object_00047470();

    Surface_000476F0 *surface;
    char unknown_08[4];
    Mesh_0003D830 *mesh;
    int kind;
    char unknown_14[4];
    int index;
    unsigned int matrixCount;
    Matrix_001BA950 *matrices;
    unsigned int flags;
    char unknown_28[0x1c];
    int texture;
    float colour[4];
    float alpha;
    float raise;
    char unknown_60[4];

    int func_000476C0(unsigned int index);
};

// The class whose table is at 0x1CA490 (constructor 0x3D790).
struct Object_0003D790 : Object_00047470 {
    char unknown_64[0x18];
    float scale;
    char unknown_80[4];
    float fog[3];
    char unknown_90[8];
    float random;

    void func_0003D830(int argument);
};

#define SET_STATE(cache, stage, value) \
    if (cache != (value)) { \
        cache = (value); \
        data_00251D6C->slot82(stage, (value)); \
    }

#define SET_STAGE(cache, stage, value) \
    if (cache != (value)) { \
        cache = (value); \
        data_00251D6C->slot81(stage, (value)); \
    }

// Mode-5 draw of slot 6 of the table at 0x1CA490 (argument: the owner, its matrices at +0x20): as func_0003D830,
// with the effects at 0x251D7C +0x378 (models 2 and 3 use the first two) and, with the first part, constant 4 from
// the scale (+0x7c, varied by the random +0x98), the depth of the view and the values 0x49 / 0x4a / 0x4b of 0x251F5C
// (faded by value 0x4e when 0x4d is over a half), and constant 5 from +0x84.
void Object_0003D790::func_0003D830(int argument)
{
    if (data_001FA1CC != 0) {
        data_001FA1CC = 0;
        data_00251D6C->slot71(0);
    }
    float colour[4] = { 0.0f };
    colour[0] = fog[0];
    colour[1] = fog[1];
    colour[2] = fog[2];
    int set = 0;
    Part_0003D830 *part = mesh->parts;
    Effects_0003D830 *effects;
    if (index == 2)
        effects = &data_00251D7C->effects[0];
    else if (index == 3)
        effects = &data_00251D7C->effects[1];
    else
        effects = &data_00251D7C->effects[index];
    Effect_00047B10 *effect;
    for (unsigned int i = 0; i < mesh->count; i++, part++) {
        unsigned int value[5];
        data_00251D6C->slot111(part->colour, 0x20, value);
        unsigned int flags = ((unsigned char *)value)[6];
        unsigned int mode = flags & 0xf;
        int pushed = 0;
        unsigned int blend = (flags >> 4) & 0xf;
        float scroll[8] = {
            (float)((value[1] >> 8) & 0xf) * (1.0f / 16.0f),
            (float)((value[1] >> 12) & 0xf) * (1.0f / 16.0f),
            (float)(value[1] & 0xf) * (1.0f / 16.0f),
            (float)((value[1] >> 4) & 0xf) * (1.0f / 16.0f),
        };
        float tint[4];
        tint[0] = (float)((value[0] >> 16) & 0xff) * (1.0f / 255.0f);
        tint[1] = (float)((value[0] >> 8) & 0xff) * (1.0f / 255.0f);
        tint[2] = (float)(value[0] & 0xff) * (1.0f / 255.0f);
        tint[3] = (float)(value[0] >> 24) * (1.0f / 255.0f);
        SET_STAGE(data_00251D54, 0, func_000476C0(part->texture));
        value[1] &= 0xffffff;
        if (value[1] != 0xffffff && value[1] != 0xff0000) {
            switch (mode & 7) {
            case 7: {
                unsigned int step = data_001CAF30[blend];
                unsigned int frame = data_0022FCE0->frame % (((value[1] & 0xff) + 1) * step) / step;
                float speed = (float)((value[1] >> 8) & 0xff) * (1.0f / 256.0f);
                scroll[3] = 1.0f;
                scroll[0] = 1.0f;
                scroll[2] = 0.0f;
                scroll[1] = 0.0f;
                if (mode == 7) {
                    scroll[4] = (float)frame * speed;
                    scroll[5] = 0.0f;
                } else {
                    scroll[4] = 0.0f;
                    scroll[5] = (float)frame * speed;
                }
                effect = effects->effects[7];
                SET_STAGE(data_00251D58, 1, -1);
                break;
            }
            case 4:
                scroll[3] += raise;
                data_00251D6C->slot85(1, 0);
                pushed = 1;
            case 1:
            case 2:
            case 3:
                mode &= 7;
                SET_STATE(data_00251D48, 1, data_001CAEC0[blend]);
                SET_STAGE(data_00251D58, 1, data_00252790.func_0006E130(texture));
                effect = effects->effects[mode];
                break;
            case 5:
                mode = 5;
                SET_STATE(data_00251D48, 1, data_001CAEC0[blend]);
                SET_STAGE(data_00251D58, 1, data_00252790.func_0006E130(texture));
                effect = effects->effects[5];
                effect->slot5(3, 0, 0x40);
                break;
            case 6: {
                Row_0003D830 rows[2];
                func_0014C370(&rows[0].xyz, &data_00251D7C->rows[0].xyz, scroll[0]);
                func_0014C370(&rows[1].xyz, &data_00251D7C->rows[1].xyz, scroll[2]);
                rows[0].w = scroll[1];
                rows[1].w = scroll[3];
                scroll[0] = rows[0].xyz.x;
                scroll[1] = rows[1].xyz.x;
                scroll[2] = rows[0].xyz.y;
                scroll[3] = rows[1].xyz.y;
                scroll[4] = rows[0].xyz.z;
                scroll[5] = rows[1].xyz.z;
                scroll[6] = rows[0].w;
                scroll[7] = rows[1].w;
                effect = effects->effects[6];
                data_00251D6C->slot85(1, 0);
                pushed = 1;
                SET_STATE(data_00251D48, 1, data_001CAEC0[blend]);
                SET_STAGE(data_00251D58, 1, data_00252790.func_0006E130(texture));
                mode = 6;
                break;
            }
            case 0:
                mode = 0;
                SET_STAGE(data_00251D58, 1, -1);
                if (blend > 0) {
                    data_00251D6C->slot74(data_001CAEF8[blend].source, data_001CAEF8[blend].destination);
                    if (blend == 2 || blend == 5) {
                        if (data_00251D84 != 0) {
                            data_00251D84 = 0;
                            data_00251D6C->slot78(0);
                        }
                    }
                }
                effect = effects->effects[0];
                break;
            }
        } else {
            SET_STAGE(data_00251D58, 1, -1);
            effect = effects->effects[8];
        }
        if (effect->slot3() >= 0) {
            if (!set) {
                float constant[4] = { 1024.0f, 1.0f, 0.0f, 0.5f };
                Matrix_001BA950 view;
                float start = (random * 0.4f + 0.6f) * scale;
                data_00251D6C->slot26(1, &view, 0);
                float depth = view.m[2][3] * ((Owner_0003D830 *)argument)->matrices->m[3][2];
                float range = data_00251F5C.func_000694A0(0x4b);
                float fade = data_00251F5C.func_000694A0(0x4a);
                if (data_00251F5C.func_000694A0(0x4d) > 0.5f) {
                    float end = data_00251F5C.func_000694A0(0x4e);
                    if (depth >= 0.0f && depth < end) {
                        float t = depth / end;
                        fade += 1.0f - t;
                        range *= t * 0.6f + 0.4f;
                    }
                }
                float fourth[4];
                fourth[0] = data_00251F5C.func_000694A0(0x49);
                fourth[1] = start;
                fourth[2] = range;
                fourth[3] = fade;
                effect->slot5(0, constant, 1);
                effect->slot5(4, fourth, 1);
                effect->slot5(5, colour, 1);
                effect->slot5(6, 0, 0x30);
                effect->slot5(7, 0, 3);
                func_001BA9C0();
                for (unsigned int j = 0; j < matrixCount; j++) {
                    func_001BA8F0(&((Owner_0003D830 *)argument)->matrices[j]);
                    effect->slot5(11 + j * 4, 0, 2);
                }
                func_001BAA50();
                set = 1;
            }
            effect->slot5(1, tint, 1);
            effect->slot5(2, scroll, 2);
            surface->slot22(mesh->data, part->first, part->second);
            data_00251D40++;
            if (mode == 0 && blend > 0)
                data_00251D6C->slot74(0x302, 0x303);
            effect->slot4();
        }
        if (pushed)
            data_00251D6C->slot85(1, 1);
    }
    SET_STAGE(data_00251D58, 1, -1);
}
