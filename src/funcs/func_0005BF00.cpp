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
    virtual void __stdcall slot18(int colour);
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
    virtual void __stdcall slot83(int first, int second);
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

struct Vector3 {
    float x;
    float y;
    float z;
};

// A row of the texture transform: func_0014C370 scales the first three.
struct Row_00049E80 {
    Vector3 xyz;
    float w;
};

struct Pass_0005BF00 {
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
};

struct Context_00251D7C {
    char unknown_000[0x578];
    Row_00049E80 rows[2];
    Pass_0005BF00 *pass;
};

extern Context_00251D7C *data_00251D7C;

struct Game {
    char unknown_0000[0x87e4];
    unsigned int frame;
};

extern Game *data_0022FCE0;

void __fastcall func_0014C370(Vector3 *out, const Vector3 *in, float scale);

// Source and destination blend of each blend mode.
struct Blend_001CAEF8 {
    int source;
    int destination;
};

extern Blend_001CAEF8 data_001CAEF8[];
// The render state 1 value of each blend mode.
extern int data_001CAEC0[];
// The texture operation of each mode.
extern int data_001CAEDC[];
// Frames per step of each blend mode's animation.
extern unsigned int data_001CAF30[];

extern int data_001FA1CC;
extern int data_00251D40;
extern int data_00251D44;
extern int data_00251D48;
extern int data_00251D54;
extern int data_00251D58;
extern int data_00251D84;

// One part of a frame (0x20 bytes): two draw arguments, its texture slot and the colour id at +0x10.
struct Part_0005BE50 {
    int first;
    int second;
    int unknown_08;
    unsigned int texture;
    int colour;
    char unknown_14[0xc];
};

struct Frame_000479D0 {
    int data;
    char unknown_04[8];
    Part_0005BE50 *parts;
    unsigned int count;
    char unknown_14[0x58];
};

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
    virtual void __stdcall slot12(int stage, int operation);
    virtual void __stdcall slot13(int stage);
    virtual void __stdcall slot14(int stage, const void *transform);
    virtual void __stdcall slot15();
    virtual void __stdcall slot16();
    virtual void __stdcall slot17();
    virtual void __stdcall slot18();
    virtual void __stdcall slot19();
    virtual void __stdcall slot20();
    virtual void __stdcall slot21();
    virtual void __stdcall slot22(int data, int first, int second);
};

struct Object_00047470 {
    virtual ~Object_00047470();

    Surface_0005BE50 *surface;
    char unknown_08[0x1c];
    unsigned int flags;
    char unknown_28[0x1c];
    int texture;
    char unknown_48[0x14];
    float raise;

    int func_000476C0(unsigned int texture);
};

int func_0005BCE0(unsigned int flags, Frame_000479D0 *frame);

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

// Frame draw handler of the animated materials without vertex shaders: as func_0005CB90, but each mode sets the
// texture stage operation and transform on the surface (stage 0 when the mode is 8 or more), and draws by itself.
void func_0005BF00(Object_00047470 *object, Frame_000479D0 *frame)
{
    int saved = data_00251D84;
    int scrolled = 0;
    if (!func_0005BCE0(object->flags, frame))
        return;
    Part_0005BE50 *part = frame->parts;
    for (unsigned int i = 0; i < frame->count; i++, part++) {
        unsigned int value[5];
        data_00251D6C->slot111(part->colour, 0x20, value);
        unsigned int flags = ((unsigned char *)value)[6];
        unsigned int mode = flags & 0xf;
        unsigned int blend = (flags >> 4) & 0xf;
        float scroll[4];
        scroll[0] = (float)((value[1] >> 8) & 0xf) * (1.0f / 16.0f);
        scroll[1] = (float)((value[1] >> 12) & 0xf) * (1.0f / 16.0f);
        scroll[2] = (float)(value[1] & 0xf) * (1.0f / 16.0f);
        scroll[3] = (float)((value[1] >> 4) & 0xf) * (1.0f / 16.0f);
        SET_STAGE(data_00251D54, 0, object->func_000476C0(part->texture));
        value[1] &= 0xffffff;
        if (value[1] != 0xffffff && value[1] != 0xff0000) {
            unsigned int stage;
            switch (mode & 7) {
            case 7: {
                unsigned int step = data_001CAF30[blend];
                unsigned int tick = data_0022FCE0->frame % (((value[1] & 0xff) + 1) * step) / step;
                float speed = (float)((value[1] >> 8) & 0xff) * (1.0f / 256.0f);
                float transform[6];
                transform[0] = 1.0f;
                transform[1] = 0.0f;
                transform[2] = 0.0f;
                transform[3] = 0.0f;
                transform[4] = 1.0f;
                transform[5] = 0.0f;
                SET_STAGE(data_00251D58, 1, -1);
                scrolled = 1;
                if (mode == 7)
                    transform[2] = (float)tick * speed;
                else
                    transform[5] = (float)tick * speed;
                object->surface->slot12(0, 7);
                object->surface->slot14(0, transform);
                object->surface->slot22(frame->data, part->first, part->second);
                object->surface->slot13(0);
                break;
            }
            case 4:
                stage = 1;
                if (mode >= 8) {
                    SET_STATE(data_00251D44, 0, data_001CAEC0[blend]);
                    SET_STAGE(data_00251D58, 1, -1);
                    stage = 0;
                } else {
                    SET_STATE(data_00251D48, 1, data_001CAEC0[blend]);
                    SET_STAGE(data_00251D58, 1, data_00252790.func_0006E130(object->texture));
                }
                scroll[3] += object->raise;
                data_00251D6C->slot85(stage, 0);
                object->surface->slot12(stage, 4);
                object->surface->slot14(stage, scroll);
                object->surface->slot22(frame->data, part->first, part->second);
                object->surface->slot13(stage);
                data_00251D6C->slot85(stage, 1);
                SET_STATE(data_00251D44, 0, 2);
                break;
            case 1:
            case 2:
            case 3:
            case 5:
                stage = 1;
                if (mode >= 8) {
                    mode &= 7;
                    SET_STATE(data_00251D44, 0, data_001CAEC0[blend]);
                    SET_STAGE(data_00251D58, 1, -1);
                    stage = 0;
                } else {
                    SET_STATE(data_00251D48, 1, data_001CAEC0[blend]);
                    SET_STAGE(data_00251D58, 1, data_00252790.func_0006E130(object->texture));
                }
                object->surface->slot12(stage, data_001CAEDC[mode]);
                object->surface->slot14(stage, scroll);
                object->surface->slot22(frame->data, part->first, part->second);
                object->surface->slot13(stage);
                SET_STATE(data_00251D44, 0, 2);
                break;
            case 6: {
                stage = 1;
                if (mode >= 8) {
                    SET_STATE(data_00251D44, 0, data_001CAEC0[blend]);
                    SET_STAGE(data_00251D58, 1, -1);
                    stage = 0;
                } else {
                    SET_STATE(data_00251D48, 1, data_001CAEC0[blend]);
                    SET_STAGE(data_00251D58, 1, data_00252790.func_0006E130(object->texture));
                }
                Row_00049E80 rows[2];
                func_0014C370(&rows[0].xyz, &data_00251D7C->rows[0].xyz, scroll[0]);
                func_0014C370(&rows[1].xyz, &data_00251D7C->rows[1].xyz, scroll[2]);
                rows[0].w = scroll[1];
                rows[1].w = scroll[3];
                object->surface->slot12(stage, 6);
                object->surface->slot14(stage, rows);
                data_00251D6C->slot85(stage, 0);
                object->surface->slot22(frame->data, part->first, part->second);
                object->surface->slot13(stage);
                data_00251D6C->slot85(stage, 1);
                SET_STATE(data_00251D44, 0, 2);
                break;
            }
            case 0:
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
                object->surface->slot22(frame->data, part->first, part->second);
                if (blend > 0) {
                    data_00251D6C->slot74(0x302, 0x303);
                    if (blend == 2 || blend == 5) {
                        if (data_00251D84 != saved) {
                            data_00251D84 = saved;
                            data_00251D6C->slot78(saved);
                        }
                    }
                }
                break;
            }
        } else {
            SET_STAGE(data_00251D58, 1, -1);
            if (object->flags & 1) {
                if (data_001FA1CC != 1) {
                    data_001FA1CC = 1;
                    data_00251D6C->slot71(1);
                }
                data_00251D6C->slot18(part->colour);
            }
            object->surface->slot22(frame->data, part->first, part->second);
            if (data_001FA1CC != 0) {
                data_001FA1CC = 0;
                data_00251D6C->slot71(0);
            }
        }
        data_00251D40++;
    }
    if (scrolled) {
        data_00251D6C->slot83(0, 0);
        data_00251D7C->pass->slot18();
    }
}
