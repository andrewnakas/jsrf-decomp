struct Part_0005BE50 {
    int unknown_00;
    int unknown_04;
    int unknown_08;
    unsigned int texture;
    int material;
    char unknown_14[0xc];
};

struct Frame_000479D0 {
    int unknown_00;
    char unknown_04[8];
    Part_0005BE50 *parts;
    unsigned int count;
    char unknown_14[0x58];
};

struct Shader_0005C990 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5(int reg, const float *values, int count);
};

struct Context_00251D7C {
    char unknown_000[0x520];
    Shader_0005C990 *shader;
};

extern Context_00251D7C *data_00251D7C;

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
    virtual void __stdcall slot82();
    virtual void __stdcall slot83();
    virtual void __stdcall slot84();
    virtual void __stdcall slot85();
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
    virtual void __stdcall slot111(int material, int kind, unsigned int *outColor);
};

extern Device_00251D6C *data_00251D6C;

struct Surface_0005BE50 {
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
    virtual void __stdcall slot22(int frame, int first, int second);
};

struct Object_00047470 {
    virtual ~Object_00047470();

    Surface_0005BE50 *surface;
    char unknown_08[0x1c];
    unsigned int flags;
    char unknown_28[0x30];
    float alpha;

    int func_000476C0(unsigned int texture);
};

int func_0005BCE0(unsigned int flags, Frame_000479D0 *frame);

extern int data_00251D40;
extern int data_00251D54;

// Frame draw handler: sets shader register 0xb, then draws each part with cached stage-0 texture and
// RGBA shader constant at register 1 (from material color + optional object alpha override, or white).
void func_0005C990(Object_00047470 *object, Frame_000479D0 *frame)
{
    if (func_0005BCE0(object->flags, frame)) {
        Part_0005BE50 *part = frame->parts;
        Shader_0005C990 *shader = data_00251D7C->shader;
        shader->slot5(0xb, 0, 2);
        for (unsigned int i = 0; i < frame->count; part++, i++) {
            data_00251D40++;
            if (data_00251D54 != object->func_000476C0(part->texture)) {
                data_00251D54 = object->func_000476C0(part->texture);
                data_00251D6C->slot81(0, object->func_000476C0(part->texture));
            }
            if (part->material != -1) {
                unsigned int color;
                data_00251D6C->slot111(part->material, 1, &color);
                float rgba[4];
                rgba[0] = (float)((color >> 16) & 0xff) * (1.0f / 255.0f);
                rgba[1] = (float)((color >> 8) & 0xff) * (1.0f / 255.0f);
                rgba[2] = (float)(color & 0xff) * (1.0f / 255.0f);
                rgba[3] = (float)(color >> 24) * (1.0f / 255.0f);
                if (object->alpha >= 0.0f) {
                    rgba[3] = object->alpha;
                }
                shader->slot5(1, rgba, 1);
            } else {
                float white[4];
                white[0] = 1.0f;
                white[1] = 1.0f;
                white[2] = 1.0f;
                white[3] = 1.0f;
                shader->slot5(1, white, 1);
            }
            object->surface->slot22(frame->unknown_00, part->unknown_00, part->unknown_04);
        }
    }
}
