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
    virtual void __stdcall slot33(float bias);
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
    virtual void __stdcall slot73(int value);
    virtual void __stdcall slot74(int source, int destination);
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
};

struct Game {
    void *func_000128C0(int id);
};

// What a model draws with (at +0x60): the kind and its value.
struct Settings_00125DF0 {
    int kind;
    int first;
};

// The part of a model that draws its texture: slot 12 sets a stage, slot 13 ends it, slot 14 sets its transform.
struct Texture_00125DF0 {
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
    virtual void __stdcall slot12(int first, int second);
    virtual void __stdcall slot13(int value);
    virtual void __stdcall slot14(int stage, void *transform);
};

// A motion: its frame count at +2.
struct Motion_00125DF0 {
    short unknown_00;
    short frames;
};

struct Model_00133370 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(Motion_00125DF0 *motion, float frame);

    Texture_00125DF0 *texture;
    char unknown_08[8];
    int mode;
    char unknown_14[0x10];
    unsigned int flags;
    char unknown_28[0x30];
    float alpha;
    char unknown_5c[4];
    Settings_00125DF0 *settings;

    void func_00047F40(int colour);
};

// A 2 by 3 texture transform; +8 and +0x14 move it.
struct Transform_00227510 {
    float m[6];
};

struct Offset_00125DF0 {
    float x;
    float y;
};

// Object 0x1de2 (the stage).
struct Object_00126AC0 {
    char unknown_0000[0x1d8];
    float fade;
    char unknown_01dc[8];
    unsigned int kind;
    int kinds[0x9c];
    float place_458[3];
    float place_464[3];
    char unknown_0470[0x1c];
    float spin;
    char unknown_0490[0x478];
    int value_908;
    char unknown_090c[0x234];
    int frame_b40;
    int pattern;
    int column;
    int row;
    char unknown_0b50[0x1b50];
    Motion_00125DF0 *motion;
    char unknown_26a4[4];
    Motion_00125DF0 *motion_26a8;
    char unknown_26ac[0x378];
    Model_00133370 *sources[0x95];
    Model_00133370 *models[0x89];
    char unknown_2e9c[0x352];
    unsigned char shown[0x74];
    unsigned char locked;
    char unknown_3263[0xef5];
    float time;
};

struct Object_00120420 {
    void func_00125DF0(int pass);
};

extern Game *data_0022FCE0;
extern Device_00251D6C *data_00251D6C;
extern int data_001FA1CC;
extern int data_001FA1D0;
extern int data_00251D44;
extern int data_00251D48;
extern int data_00251D54;
extern int data_00258F88;
// File-static in retail (only this function refers to these two): the highlight level and the motion frame.
static unsigned int data_00227550 = 0xff;
static float data_00258F8C;
extern Offset_00125DF0 data_00227528[];
extern Offset_00125DF0 data_00227558[];
extern Offset_00125DF0 data_00227638[];
extern Transform_00227510 data_00227510;

void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void func_001BB630(float x);
void func_001BB650(float y);
void func_001BB670(float z);

// Hands `value` to the device slot when the cached state differs.
#define SET_STATE(cache, slot, value) \
    if (cache != (value)) { \
        cache = (value); \
        data_00251D6C->slot(value); \
    }

// Draws the 0x89 models of object 0x1de2 that are shown (+0x31ee): advances the motion frame data_00258F8C (wrapping
// at the motion's frame count), sets the blend states and pulses the highlight level data_00227550 between 0x60 and
// 0xff, then draws each model by its index; the screen models (0 to 6) always, the rest only when `pass` is 0.
// Does not use `this`.
void Object_00120420::func_00125DF0(int pass)
{
    Settings_00125DF0 settings;
    settings.kind = 1;
    settings.first = 0;
    Object_00126AC0 *stage = (Object_00126AC0 *)data_0022FCE0->func_000128C0(0x1de2);
    Motion_00125DF0 *motion = stage->motion;
    if (motion != 0) {
        data_00258F8C += 1.0f;
        if (data_00258F8C >= motion->frames) {
            data_00258F8C = 0.0f;
        }
    }
    SET_STATE(data_001FA1D0, slot73, 1);
    SET_STATE(data_001FA1CC, slot71, 0);
    if (data_00251D44 != 2) {
        data_00251D44 = 2;
        data_00251D6C->slot82(0, 2);
    }
    if (data_00251D48 != 0) {
        data_00251D48 = 0;
        data_00251D6C->slot82(1, 0);
    }
    data_00251D6C->slot74(0x302, 0x303);
    if (data_00258F88 == 0) {
        data_00227550 -= 8;
        if (data_00227550 <= 0x60) {
            data_00258F88 = 1;
        }
    } else {
        data_00227550 += 8;
        if (data_00227550 >= 0xff) {
            data_00258F88 = 0;
        }
    }
    for (int i = 0; i < 0x89; i++) {
        if (!stage->shown[i]) {
            continue;
        }
        func_001BA9C0();
        stage->models[i]->mode = 0;
        stage->models[i]->func_00047F40(-1);
        stage->models[i]->flags &= ~1;
        Model_00133370 *model = stage->models[i];
        switch (i) {
        case 2: case 3: case 4: case 5: case 6:
            stage->sources[i]->texture->slot12(0, 0);
            data_00251D6C->slot85(0, 0);
            settings.first = stage->value_908;
            stage->models[i]->settings = &settings;
            stage->models[i]->flags &= ~1;
            stage->models[i]->flags |= 1;
            stage->models[i]->mode = 0;
            func_001BB670(stage->spin);
            stage->models[i]->slot5(0, 0);
            if (data_00251D54 != -1) {
                data_00251D54 = -1;
                data_00251D6C->slot81(0, -1);
            }
            data_00251D6C->slot85(0, 1);
            break;
        case 0: case 1:
            stage->sources[i]->texture->slot12(0, 0);
            stage->models[i]->flags &= ~1;
            stage->models[i]->flags |= 1;
            stage->models[i]->mode = 0;
            func_001BB670(stage->spin);
            stage->models[i]->slot5(0, 0);
            break;
        case 0x36:
            if (pass != 0) {
                break;
            }
            model->alpha = stage->time;
            data_00251D6C->slot33(-1.0f);
            if (stage->column >= 0 && !stage->locked) {
                int cell = stage->row * 7 + stage->column;
                func_001BB630(data_00227638[cell].x);
                func_001BB650(data_00227638[cell].y);
                func_001BB670(100.0f);
                stage->models[i]->slot5(0, 0);
            }
            data_00251D6C->slot33(0.0f);
            break;
        case 0x71:
            if (pass != 0) {
                break;
            }
            model->alpha = stage->time;
            data_00251D6C->slot33(-1.0f);
            if (stage->column >= 0 && !stage->locked) {
                int cell = stage->row * 7 + stage->column;
                func_001BB630(data_00227558[cell].x);
                func_001BB650(data_00227558[cell].y);
                func_001BB670(100.0f);
                stage->models[i]->mode = 0;
                stage->models[i]->flags &= ~1;
                stage->models[i]->slot5(0, 0);
            }
            data_00251D6C->slot33(0.0f);
            break;
        case 0x74:
            if (pass != 0) {
                break;
            }
            model->alpha = stage->time;
            data_00251D6C->slot33(-1.0f);
            if (stage->column < 0) {
                func_001BB630(11.96787f);
            } else {
                func_001BB630(26.28787f);
            }
            func_001BB650(-14.73419f);
            func_001BB670(100.0f);
            stage->models[i]->slot5(0, 0);
            data_00251D6C->slot33(0.0f);
            break;
        case 0x79:
            if (pass != 0) {
                break;
            }
            func_001BB670(100.0f);
            stage->models[i]->alpha = stage->time;
            stage->models[i]->mode = 0;
            stage->models[i]->flags &= ~1;
            stage->models[i]->slot5(0, 0);
            data_00251D6C->slot33(0.0f);
            break;
        case 7: case 8:
            if (pass != 0) {
                break;
            }
            func_001BB670(100.0f);
            stage->models[i]->alpha = stage->time;
            stage->models[i]->mode = 0;
            stage->models[i]->flags &= ~1;
            stage->models[i]->slot5(0, 0);
            break;
        case 9:
            if (pass != 0) {
                break;
            }
            func_001BB670(100.0f);
            stage->models[i]->alpha = stage->fade;
            stage->models[i]->mode = 0;
            stage->models[i]->flags &= ~1;
            stage->models[i]->slot5(0, 0);
            break;
        case 0x70:
            if (pass != 0) {
                break;
            }
            model->alpha = stage->time;
            stage->models[i]->mode = 0;
            func_001BB670(100.0f);
            if (stage->kinds[stage->kind] != 1) {
                stage->models[i]->flags &= ~1;
                stage->models[i]->func_00047F40(0xff5c5c5c);
            } else {
                stage->models[i]->flags &= ~1;
                stage->models[i]->func_00047F40(-1);
            }
            stage->models[i]->slot5(0, 0);
            break;
        case 0x72:
            if (pass != 0) {
                break;
            }
            model->alpha = stage->time;
            func_001BB670(100.0f);
            stage->models[i]->mode = 0;
            stage->models[i]->flags &= ~1;
            stage->models[i]->slot5(0, 0);
            break;
        case 0x7a:
            if (pass != 0) {
                break;
            }
            model->alpha = stage->time;
            if (stage->time >= 1.0f) {
                stage->models[i]->mode = 2;
                stage->models[i]->flags &= ~1;
                stage->models[i]->flags |= 1;
            } else {
                stage->models[i]->mode = 0;
                stage->models[i]->flags &= ~1;
            }
            func_001BB630(stage->place_458[0]);
            func_001BB650(stage->place_458[1]);
            func_001BB670(stage->place_458[2]);
            stage->models[i]->flags &= ~1;
            stage->models[i]->slot5(stage->motion, data_00258F8C);
            break;
        case 0x7b:
            if (pass != 0) {
                break;
            }
            model->alpha = stage->time;
            if (stage->time >= 1.0f) {
                stage->models[i]->mode = 2;
                stage->models[i]->flags &= ~1;
                stage->models[i]->flags |= 1;
            } else {
                stage->models[i]->mode = 0;
                stage->models[i]->flags &= ~1;
            }
            func_001BB630(stage->place_464[0]);
            func_001BB650(stage->place_464[1]);
            func_001BB670(stage->place_464[2]);
            stage->models[i]->slot5(stage->motion, data_00258F8C);
            break;
        case 0x77: case 0x78:
            if (pass != 0) {
                break;
            }
            model->alpha = stage->time;
            stage->models[i]->mode = 0;
            stage->models[i]->flags &= ~1;
            stage->models[i]->flags |= 1;
            stage->models[i]->func_00047F40((data_00227550 | 0xffff0000) << 8);
            func_001BB670(100.0f);
            stage->models[i]->slot5(0, 0);
            break;
        case 0x86:
            if (pass != 0) {
                break;
            }
            model->alpha = stage->time;
            if (stage->time >= 1.0f) {
                stage->models[i]->mode = 2;
            } else {
                stage->models[i]->mode = 0;
            }
            stage->models[i]->mode = 0;
            func_001BB670(100.0f);
            stage->models[i]->slot5(0, 0);
            break;
        case 0x87:
            if (pass != 0) {
                break;
            }
            model->alpha = stage->time;
            stage->models[i]->mode = 0;
            func_001BB670(100.0f);
            stage->models[i]->flags &= ~1;
            stage->models[i]->slot5(stage->motion_26a8, (float)stage->frame_b40);
            break;
        case 0xa: case 0xc: case 0x10: case 0x12: case 0x15: case 0x16: case 0x18:
            if (pass != 0) {
                break;
            }
            if (stage->time >= 1.0f) {
                model->mode = 2;
            } else {
                stage->models[i]->mode = 0;
            }
            func_001BB670(100.0f);
            stage->models[i]->flags &= ~1;
            stage->models[i]->slot5(0, 0);
            break;
        case 0x73:
            break;
        default:
            if (pass != 0) {
                break;
            }
            model->alpha = stage->time;
            if (i >= 0x19 && i <= 0x34) {
                data_00251D6C->slot33(-0.5f);
                data_00227510.m[2] = data_00227528[stage->pattern].x;
                data_00227510.m[5] = data_00227528[stage->pattern].y;
                stage->models[i]->texture->slot12(0, 7);
                stage->models[i]->texture->slot14(0, &data_00227510);
                func_001BB670(100.0f);
                stage->models[i]->flags &= ~1;
                stage->models[i]->slot5(0, 0);
                stage->models[i]->texture->slot13(0);
                data_00251D6C->slot33(0.0f);
            } else if (i == 0x75 || i == 0x76 || (i >= 0x53 && i <= 0x6e) || (i >= 0x37 && i <= 0x52)) {
                if ((stage->kind < 8 && i == stage->row * 7 + stage->column + 0x53)
                    || (stage->kind == 8 && stage->column < 7 && stage->column != -1
                        && i == stage->row * 7 + stage->column + 0x37)
                    || (stage->kind == 8 && stage->column == -1 && i == 0x75)
                    || (stage->kind == 8 && stage->column == 7 && i == 0x76)) {
                    stage->models[i]->mode = 0;
                    stage->models[i]->flags &= ~1;
                    stage->models[i]->func_00047F40(((data_00227550 | 0xffffff00) << 8 | data_00227550) << 8
                                                    | data_00227550);
                    func_001BB670(100.0f);
                    stage->models[i]->slot5(0, 0);
                } else {
                    stage->models[i]->mode = 0;
                    stage->models[i]->flags &= ~1;
                    stage->models[i]->func_00047F40(0xffc0c0c0);
                    func_001BB670(100.0f);
                    stage->models[i]->slot5(0, 0);
                }
            } else {
                stage->models[i]->mode = 0;
                func_001BB670(100.0f);
                stage->models[i]->flags &= ~1;
                stage->models[i]->slot5(0, 0);
            }
            break;
        }
        func_001BAA50();
    }
}
