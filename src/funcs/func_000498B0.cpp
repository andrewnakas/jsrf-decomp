struct Matrix_001BA950 {
    float m[4][4];
};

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
    virtual void __stdcall slot83(int first, int second);
    virtual void __stdcall slot84();
    virtual void __stdcall slot85(int first, int second);
};

extern Device_00251D6C *data_00251D6C;
extern int data_001FA1CC;
extern int data_00251D48;
extern int data_00251D58;

// What +0x524 of 0x251D7C points at: slot 3 begins (negative on failure), slot 5 sets, slot 4 ends.
struct Effect_000498B0 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual int __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5(int first, void *second, int third);
};

struct Context_00251D7C {
    virtual ~Context_00251D7C();

    char unknown_004[0x520];
    Effect_000498B0 *effect;
};

extern Context_00251D7C *data_00251D7C;

// What +0x4 points at: slot 12 begins (negative on failure), slot 14 sets a constant, slot 13 ends.
struct Surface_000498B0 {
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
    virtual int __stdcall slot12(int first, int second);
    virtual void __stdcall slot13(int first);
    virtual void __stdcall slot14(int first, void *data);
};

// What the handlers are given: the matrices at +0x20.
struct Owner_00049A80 {
    char unknown_00[0x20];
    Matrix_001BA950 *matrices;
};

struct Object_00047470 {
    virtual ~Object_00047470();

    Surface_000498B0 *surface;
    char unknown_08[0x1c];
    unsigned int flags;
    char unknown_28[0x18];
    int blend;
    int texture;
    float colour[4];
    char unknown_58[4];
    float fade;

    void func_00047BE0(Matrix_001BA950 *matrices, int kind);
    void func_00047C30(Matrix_001BA950 *matrices);
    void func_000498B0(Owner_00049A80 *owner);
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

// Handler 1 of the table at 0x1F97D0 (run by func_00047820): clears the flag at 0x1FA1CC (device slot 71 with 0), sets
// the blend +0x40 and texture +0x44 in stage 1, and draws the frames (func_00047BE0, kind 0) with the colour +0x48
// (alpha raised by +0x5C) as constant 1 of the surface at +0x4; with flag 0x40 instead inside the effect at +0x524 of
// 0x251D7C (slot 5 with the colour as register 9), kind 5. All between device slot 85 (1, 0) and (1, 1).
void Object_00047470::func_000498B0(Owner_00049A80 *owner)
{
    if (data_001FA1CC) {
        data_001FA1CC = 0;
        data_00251D6C->slot71(0);
    }
    SET_STATE(data_00251D48, 1, blend);
    SET_STAGE(data_00251D58, 1, data_00252790.func_0006E130(texture));
    data_00251D6C->slot85(1, 0);
    float colour[4];
    for (int i = 0; i != 4; i++)
        colour[i] = this->colour[i];
    colour[3] += fade;
    if (!(flags & 0x40)) {
        if (surface->slot12(1, 4) >= 0) {
            surface->slot14(1, colour);
            func_00047BE0(owner->matrices, 0);
            surface->slot13(1);
            data_00251D6C->slot83(1, 1);
        }
    } else {
        Effect_000498B0 *effect = data_00251D7C->effect;
        if (effect->slot3() >= 0) {
            effect->slot5(5, 0, 3);
            effect->slot5(9, colour, 1);
            effect->slot5(10, 0, 0x30);
            func_00047BE0(owner->matrices, 5);
            effect->slot4();
        }
    }
    data_00251D6C->slot85(1, 1);
    SET_STAGE(data_00251D58, 1, -1);
    if (flags & 0x10)
        func_00047C30(owner->matrices);
}
