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

struct Context_00251D7C {
    char unknown_000[0x544];
    Effect_00047B10 *effect;
    char unknown_548[0x24];
    Effect_00047B10 *skin;
};

extern Context_00251D7C *data_00251D7C;

extern int data_001FA1CC;
extern int data_00251D40;
extern int data_00251D48;
extern int data_00251D4C;
extern int data_00251D50;
extern int data_00251D54;
extern int data_00251D58;
extern int data_00251D5C;
extern int data_00251D60;

struct Buffer_00042CC0 {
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
    virtual void __stdcall slot22(long handle, unsigned int count, int first);
};

// The object at 0x1F90C0: an interface (+0x4) with a handle (+0x8).
struct Object_00042CC0 {
    int unknown_00;
    Buffer_00042CC0 *buffer;
    long handle;
};

extern Object_00042CC0 data_001F90C0;

// The texture ids: the count, then the ids.
struct Textures_00042EE0 {
    unsigned int count;
    int ids[1];
};

// A batch in the shared buffers (triangle count, first index) with its textures and two tables of eleven pairs.
struct Object_00042E80 {
    unsigned int count;
    int first;
    Textures_00042EE0 *ids;
    float a[11][2];
    float b[11][2];

    int textureOf(unsigned int slot)
    {
        if (ids && slot < ids->count)
            return data_00252790.func_0006E130(ids->ids[slot]);
        return -1;
    }

    void func_00042EE0();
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

// Draws the batch with the effect at 0x251D7C +0x544 and the skin at +0x56c: render state 1 of stages 1-3 set to 2,
// texture 0 on stages 0-3, constant 0 (256, 1, 0, 0.5), empty blocks at 3, 4 and 8, then for each of ten rows i the
// pairs i and i + 1 of both tables (swapped on odd rows) as constants 12 + i and 22 + i.
void Object_00042E80::func_00042EE0()
{
    if (data_001FA1CC != 0) {
        data_001FA1CC = 0;
        data_00251D6C->slot71(0);
    }
    SET_STATE(data_00251D48, 1, 2);
    SET_STATE(data_00251D4C, 2, 2);
    SET_STATE(data_00251D50, 3, 2);
    SET_STAGE(data_00251D54, 0, textureOf(0));
    SET_STAGE(data_00251D58, 1, textureOf(0));
    SET_STAGE(data_00251D5C, 2, textureOf(0));
    SET_STAGE(data_00251D60, 3, textureOf(0));
    Effect_00047B10 *effect = data_00251D7C->effect;
    Effect_00047B10 *skin = data_00251D7C->skin;
    if (effect->slot3() >= 0) {
        float constant[4] = { 256.0f, 1.0f, 0.0f, 0.5f };
        effect->slot5(0, constant, 1);
        effect->slot5(3, 0, 0x30);
        effect->slot5(4, 0, 2);
        effect->slot5(8, 0, 3);
        for (unsigned int i = 0; i < 10; i++) {
            unsigned int even = i + (i & 1);
            unsigned int odd = i + ((i + 11) & 1);
            float values[8];
            values[0] = a[even][0];
            values[1] = a[odd][0];
            values[2] = a[even][1];
            values[3] = a[odd][1];
            values[4] = b[even][0];
            values[5] = b[odd][0];
            values[6] = b[even][1];
            values[7] = b[odd][1];
            effect->slot5(i + 12, values, 1);
            effect->slot5(i + 22, &values[4], 1);
        }
        if (skin->slot3() >= 0) {
            data_001F90C0.buffer->slot22(data_001F90C0.handle, count, first);
            data_00251D40++;
            skin->slot4();
        }
        effect->slot4();
    }
    SET_STAGE(data_00251D58, 1, -1);
    SET_STAGE(data_00251D5C, 2, -1);
    SET_STAGE(data_00251D60, 3, -1);
}
