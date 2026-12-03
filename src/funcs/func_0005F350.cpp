extern "C" void *memset(void *to, int value, unsigned int size);

struct Params_0005F2C0 {
    int size;
    void *window;
    int width;
    int height;
    int bpp;
    int buffers;
    int unknown_18;
    int unknown_1c;
    int unknown_20;
    int unknown_24;
    int unknown_28;
    int unknown_2c;
    void *unknown_30;
    void *unknown_34;
};

struct Interface_00251D68 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3(int size, int color);
};

struct Interface_00251D70 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
};

struct Interface_00251D78;

struct Interface_00251D74 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8();
    virtual long __stdcall slot9(int count, int flags, Interface_00251D78 **out);
};

struct Interface_002589F4;

struct Buffer_0005F350 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual long __stdcall Lock(float **data, int flags);
    virtual void __stdcall Unlock();
};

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
    virtual long __stdcall slot54(int a, int b, int c, int d, Buffer_0005F350 **out);
    virtual void __stdcall slot55();
    virtual void __stdcall slot56();
    virtual void __stdcall slot57();
    virtual void __stdcall slot58();
    virtual void __stdcall slot59();
    virtual long __stdcall slot60(Interface_00251D70 **out);
    virtual long __stdcall slot61(int a, const char *path, int b, Interface_00251D68 **out);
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
    virtual void __stdcall slot78(int value);
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual void __stdcall slot81();
    virtual void __stdcall slot82(unsigned int stage, int value);
    virtual void __stdcall slot83();
    virtual void __stdcall slot84();
    virtual void __stdcall slot85();
    virtual void __stdcall slot86();
    virtual void __stdcall slot87();
    virtual void __stdcall slot88(int a, int b);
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
    virtual void __stdcall slot111();
    virtual void __stdcall slot112();
    virtual void __stdcall slot113(int value);
};

extern Interface_00251D68 *data_00251D68;
extern Device_00251D6C *data_00251D6C;
extern Interface_00251D70 *data_00251D70;
extern Interface_00251D74 *data_00251D74;
extern Interface_00251D78 *data_00251D78;
extern Interface_002589F4 *data_002589F4;
extern int data_00251D44;
extern int data_00251D54;
extern int data_00251D84;

struct Interface_00265110;
struct FirstInterface;
struct Unknown;

long __stdcall func_0014CAA0();
long __stdcall func_001BB690(int count);
void *func_0014CAF0();
void *func_001BB750();
long __stdcall func_0005F2C0(Params_0005F2C0 *params, Device_00251D6C **device);
long __stdcall func_00156DF0(Interface_00265110 *device, void **out);
long __stdcall func_001680D0(void *a, FirstInterface **out, Unknown *b);
long func_00116EC0();

struct Context_00251D7C {
    virtual ~Context_00251D7C();

    void *unknown_004;
    void *unknown_008;
    char unknown_00c[0x58c];
    Buffer_0005F350 *buffer_598;

    long func_0005F250();
    void func_000696B0();
    long func_0005F350(void *a, void *b);
};

// Initialises the graphics, input and sound subsystems, loads the debug font, clears cached render/texture states,
// and creates the small vertex buffer at +0x598 filled with (-1, -1, -1).
long Context_00251D7C::func_0005F350(void *a, void *b)
{
    unknown_004 = b;
    unknown_008 = a;
    if (func_0014CAA0() >= 0 && func_001BB690(0x10) >= 0) {
        Params_0005F2C0 params;
        memset(&params, 0, sizeof(params));
        params.size = 0x38;
        params.window = b;
        params.width = 640;
        params.height = 480;
        params.bpp = 16;
        params.buffers = 2;
        params.unknown_18 = 0;
        params.unknown_1c = 1;
        params.unknown_20 = 1;
        params.unknown_24 = 1;
        params.unknown_28 = 500;
        params.unknown_2c = 0x1000;
        params.unknown_30 = func_0014CAF0();
        params.unknown_34 = func_001BB750();
        if (func_0005F2C0(&params, &data_00251D6C) >= 0 && func_0005F250() >= 0) {
            long fontResult = data_00251D6C->slot61(-1, "D:\\Media\\Font\\TNRoman.bin", 2, &data_00251D68);
            data_00251D68->slot3(0x10, -1);
            if (fontResult >= 0 && func_00156DF0((Interface_00265110 *)data_00251D6C, (void **)&data_00251D74) >= 0 &&
                data_00251D74->slot9(0x10, 0, &data_00251D78) >= 0) {
                func_000696B0();
                for (unsigned int i = 0; i < 4; i++) {
                    (&data_00251D44)[i] = 2;
                    data_00251D6C->slot82(i, 2);
                    (&data_00251D54)[i] = -1;
                }
                data_00251D6C->slot78(0);
                data_00251D84 = 0;
                data_00251D6C->slot113(1);
                data_00251D6C->slot88(0, 1);
            }
        }
    }
    long result = data_00251D6C->slot60(&data_00251D70);
    if (result < 0) {
        return result;
    }
    data_00251D70->slot4();
    result = func_001680D0(0, (FirstInterface **)&data_002589F4, 0);
    if (result < 0) {
        return result;
    }
    result = func_00116EC0();
    if (result < 0) {
        return result;
    }
    result = data_00251D6C->slot54(2, 1, 0, 0, &buffer_598);
    if (result < 0) {
        return result;
    }
    float *verts;
    if (buffer_598->Lock(&verts, 0) < 0) {
        return result;
    }
    verts[2] = -1.0f;
    verts[1] = -1.0f;
    verts[0] = -1.0f;
    buffer_598->Unlock();
    return result;
}
