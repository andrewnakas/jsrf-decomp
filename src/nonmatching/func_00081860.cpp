/* fuzzy: 97.2 */
// A point or direction.
struct Vector3 {
    float x;
    float y;
    float z;
};

// A point with a fourth (w) word.
struct Vector4_00081860 {
    Vector3 point;
    float w;
};

struct Matrix_001BA950 {
    float m[4][4];
};

int func_0004EA70();
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *from, const Vector3 *to);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
void __fastcall func_001BA8F0(Matrix_001BA950 *matrix);
void __fastcall func_001BA950(Matrix_001BA950 *matrix);
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);
void func_001BB5E0();

// The scene node base class (0x44 bytes).
struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();

    Node *func_00011BD0();

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    int sortKey;
    char unknown_18[0xc];
    Node *parent;
    Node *child;
    Node *previous;
    Node *next;
    char unknown_34[0x10];
};

// The class whose table is at 0x1C4418: two words at +0x44.
struct Object_000121E0 : Node {
    int unknown_44[2];
};

// The camera at +0x87ec of the game: four points.
struct Camera_00081860 {
    char unknown_00[0x44];
    Vector3 point_44;
    Vector3 point_50;
    Vector3 point_5c;
    Vector3 point_68;
};

// The game object at data_0022FCE0: the camera, the current frame and the view matrix.
struct Game {
    char unknown_0000[0x98];
    void *objects[0x1df4];
    char unknown_7868[0xf84];
    Camera_00081860 *camera;
    int frame;
    char unknown_87f4[4];
    Matrix_001BA950 view;

    int func_000127E0(int id);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_000265A0 {
};

extern void *(Object_000265A0::*data_001EC200[0x21])(int first, int second, int third);

void *func_00025700(unsigned int index, int first, int second, int third);

// What func_00011BD0 returns for the player (its parent node): a mode at +0x8b4.
struct Parent_00081860 {
    char unknown_000[0x8b4];
    int mode_8b4;
};

// The object the player follows (by the id at +0xc98): its frame at +8 and a distance at +0x230.
struct Target_00081860 {
    char unknown_000[8];
    int frame;
    char unknown_00c[0x224];
    float distance_230;
};

// The ground: the place under a position.
struct Object_0006A960 {
    int func_0006AAA0(Vector3 *position, int hint);
    int func_0006AC10(int key);
};

extern Object_0006A960 data_0020C6C0;

struct Object_000694A0 {
    float func_000694A0(unsigned int index);
};

extern Object_000694A0 data_00251F5C;

// The device at data_00251D6C: slot 73 sets the state cached in data_001FA1D0.
struct Device_00251D6C {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void slot70();
    virtual void slot71();
    virtual void slot72();
    virtual void __stdcall slot73(int value);
};

extern Device_00251D6C *data_00251D6C;
extern int data_001FA1D0;

struct Frame_000479D0;

// A model: its frame at +0xc, a fade at +0x58, a value at +0x5c, four colour words at +0x74 and a point at +0x84.
struct Object_00047470 {
    virtual ~Object_00047470();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void func_00047690(int first, int second);
    virtual void slot6(Object_00047470 *model);

    char unknown_04[8];
    Frame_000479D0 *frame;
    char unknown_10[0x48];
    float fade;
    int value_5c;
    char unknown_60[0x14];
    float colour[4];
    Vector3 point_84;

    void func_00047970(void *data, int argument);
    int func_00047EE0();
    void func_000480C0(unsigned int index);
};

// An effect (constructor 0x15420): its model at +0x38.
struct Object_00015D50 {
    char unknown_00[0x38];
    Object_00047470 *model;

    void func_00015F90();
};

// A trail node (table 0x1C4500).
struct Object_00014280 {
    void func_00013FF0();
    void func_00014840(int enabled);
};

// What func_00025700 returns: slot 5 draws it.
struct Object_00025700 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);
};

// The player's look data at +0x4c: model indices at +0xfc, +0x11c and +0x13c and a point at +0x130.
struct Look_00081860 {
    char unknown_000[0xfc];
    unsigned int index_fc;
    char unknown_100[0x1c];
    unsigned int index_11c;
    char unknown_120[0x10];
    float point_130[3];
    unsigned int index_13c;
};

// One of the ten 0x250-byte part records at +0x54: shown at +0x38, coloured at +0x40.
struct Part_00081860 {
    char unknown_000[0x38];
    int shown;
    char unknown_03c[4];
    int coloured;
    char unknown_044[0x20c];
};

// The player (table 0x1CCFF8).
struct Object_000A1C50 : Object_000121E0 {
    Look_00081860 *look_4c;
    char unknown_050[4];
    Part_00081860 *parts_54;
    char unknown_058[0x3cc];
    int unknown_424;
    int id_428;
    int unknown_42c;
    int id_430;
    int id_434;
    char unknown_438[0x5bc];
    float scale_9f4[3];
    char unknown_a00[0x40];
    int hint_a40;
    unsigned int color_a44;
    char unknown_a48[0x1c8];
    int unknown_c10;
    char unknown_c14[0x2c];
    float fade_c40;
    char unknown_c44[0x54];
    int index_c98;
    char unknown_c9c[8];
    Vector3 position_ca4;
    char unknown_cb0[0x18];
    int angle_cc8;
    int angle_ccc;
    int angle_cd0;
    char unknown_cd4[0x114];
    Vector3 point_de8;
    char unknown_df4[4];
    float glow_df8;
    char unknown_dfc[0x14];
    float colour_e10[4];
    char unknown_e20[0x30];
    unsigned int state_e50;
    char unknown_e54[0x24];
    int shown_e78;
    void *motion_e7c;
    char unknown_e80[0xa0];
    Object_00047470 *models_f20[13];
    Object_00047470 *glow_f54;
    Object_00047470 *model_f58;
    Object_00015D50 *effects_f5c[10];
    int value_f84;
    int model_f88;
    int models_f8c[3];
    char unknown_f98[0x1c];
    int state_fb4;
    char unknown_fb8[0x15c];
    Object_00047470 *extras_1114[3];
    char unknown_1120[0x4c];
    int unknown_116c;

    void func_0007EA80(Frame_000479D0 *frame, unsigned int color);
    void func_00081860(int pass);
};

// Draws the player (slot 3 of the table at 0x1CCFF8 calls it). Returns early when +0x116c is set and the player is
// not the game's current one, when the ground under the view-space position has no key (func_0006AAA0 /
// func_0006AC10) or in state 0x17 while setting 0x197 is on. The fade drops to 0 within 3 units of the followed
// object (+0x230 of the object with id +0xc98) and ramps up to 15, except in states 0x14-0x16 and 0x1a, and is
// capped by +0xc40. Pass 5: the body model and the three extra models (or their default parts), the ten effect
// parts, the object from func_00025700(0xb, 0, 1, 0xf) when +0xfb4 is 10, and the glow model at +0xf54 scaled by
// three settings ramps (camera distance, view depth, camera angle). Pass 13: the three trails (else switches them
// off). Passes 15 / 16: the model at +0xf58.
void Object_000A1C50::func_00081860(int pass)
{
    if (unknown_116c != 0 &&
        (data_0022FCE0->frame != index_c98 || ((Parent_00081860 *)func_00011BD0())->mode_8b4 == 4)) {
        return;
    }

    Vector3 ground;
    Vector3 point;
    func_001BAB20(&point, &position_ca4);
    func_001BA9C0();
    Matrix_001BA950 view = data_0022FCE0->view;
    func_001BA8F0(&data_0022FCE0->view);
    func_001BB5E0();
    Matrix_001BA950 inverse;
    func_001BA950(&inverse);
    inverse.m[0][3] = 0.0f;
    inverse.m[1][3] = 0.0f;
    inverse.m[2][3] = 0.0f;
    inverse.m[3][3] = 1.0f;
    inverse.m[3][0] = -(view.m[3][0] * inverse.m[0][0] + view.m[3][1] * inverse.m[1][0] + view.m[3][2] * inverse.m[2][0]);
    inverse.m[3][1] = -(view.m[3][0] * inverse.m[0][1] + view.m[3][1] * inverse.m[1][1] + view.m[3][2] * inverse.m[2][1]);
    inverse.m[3][2] = -(view.m[3][0] * inverse.m[0][2] + view.m[3][1] * inverse.m[1][2] + view.m[3][2] * inverse.m[2][2]);
    func_001BA8F0(&inverse);
    func_001BAB20(&ground, &point);
    func_001BAA50();

    if (!data_0020C6C0.func_0006AC10(data_0020C6C0.func_0006AAA0(&ground, hint_a40))) {
        return;
    }
    if (state_e50 == 0x17 && data_0022FCE0->func_000127E0(0x197)) {
        return;
    }

    func_001BA9C0();
    func_001BAAA0(&position_ca4.x);
    func_001BAAA0(scale_9f4);
    func_001BB2E0(angle_cc8);
    func_001BB380(angle_cd0);
    func_001BB330(angle_ccc + 0x8000);
    models_f20[model_f88]->func_00047970(motion_e7c, 0);
    Vector4_00081860 centre;
    func_001BAB20(&centre.point, 0);
    depth = centre.point.z;
    shown_e78 = models_f20[model_f88]->func_00047EE0();
    func_001BAA50();

    float fade = 1.0f;
    Target_00081860 *target = (Target_00081860 *)data_0022FCE0->func_000128C0(index_c98);
    if (target && target->frame == data_0022FCE0->frame) {
        if (state_e50 < 0x14 || (state_e50 > 0x16 && state_e50 != 0x1a)) {
            if (target->distance_230 < 3.0f) {
                fade = 0.0f;
            } else if (target->distance_230 < 15.0f) {
                fade = (target->distance_230 - 3.0f) * 0.083333336f;
            }
        }
    }
    if (fade > fade_c40) {
        fade = fade_c40;
    }
    if (!(fade > 0.0f)) {
        return;
    }

    switch (pass) {
    case 5: {
        func_001BA9C0();
        func_001BAAA0(&position_ca4.x);
        func_001BAAA0(scale_9f4);
        func_001BB2E0(angle_cc8);
        func_001BB380(angle_cd0);
        func_001BB330(angle_ccc + 0x8000);
        if (shown_e78) {
            models_f20[model_f88]->fade = fade;
            func_0007EA80(models_f20[model_f88]->frame, color_a44);
            models_f20[model_f88]->colour[0] = colour_e10[0];
            models_f20[model_f88]->colour[1] = colour_e10[1];
            models_f20[model_f88]->colour[2] = colour_e10[2];
            models_f20[model_f88]->colour[3] = colour_e10[3];
            models_f20[model_f88]->value_5c = value_f84;
            models_f20[model_f88]->func_00047690((int)motion_e7c, 0);
            models_f20[model_f88]->fade = 1.0f;
            func_0007EA80(models_f20[model_f88]->frame, 0xffffffff);

            if (extras_1114[0]) {
                extras_1114[0]->fade = fade;
                extras_1114[0]->value_5c = value_f84;
                func_0007EA80(extras_1114[0]->frame, color_a44);
                extras_1114[0]->slot6(models_f20[0]);
                extras_1114[0]->fade = 1.0f;
                func_0007EA80(extras_1114[0]->frame, 0xffffffff);
            } else {
                models_f20[models_f8c[0]]->fade = fade;
                func_0007EA80(models_f20[models_f8c[0]]->frame, color_a44);
                models_f20[models_f8c[0]]->colour[0] = 0.0f;
                models_f20[models_f8c[0]]->colour[1] = 0.0f;
                models_f20[models_f8c[0]]->colour[2] = 1.75f;
                models_f20[models_f8c[0]]->colour[3] = 1.75f;
                models_f20[models_f8c[0]]->value_5c = value_f84;
                models_f20[models_f8c[0]]->slot6(models_f20[0]);
                models_f20[models_f8c[0]]->fade = 1.0f;
                func_0007EA80(models_f20[models_f8c[0]]->frame, 0xffffffff);
            }
            if (extras_1114[1]) {
                extras_1114[1]->fade = fade;
                extras_1114[1]->value_5c = value_f84;
                func_0007EA80(extras_1114[1]->frame, color_a44);
                extras_1114[1]->slot6(models_f20[0]);
                extras_1114[1]->fade = 1.0f;
                func_0007EA80(extras_1114[1]->frame, 0xffffffff);
            } else {
                models_f20[models_f8c[1]]->fade = fade;
                func_0007EA80(models_f20[models_f8c[1]]->frame, color_a44);
                models_f20[models_f8c[1]]->colour[0] = 0.0f;
                models_f20[models_f8c[1]]->colour[1] = 0.0f;
                models_f20[models_f8c[1]]->colour[2] = 1.75f;
                models_f20[models_f8c[1]]->colour[3] = 1.75f;
                models_f20[models_f8c[1]]->value_5c = value_f84;
                models_f20[models_f8c[1]]->slot6(models_f20[0]);
                models_f20[models_f8c[1]]->fade = 1.0f;
                func_0007EA80(models_f20[models_f8c[1]]->frame, 0xffffffff);
            }
            if (extras_1114[2]) {
                extras_1114[2]->fade = fade;
                extras_1114[2]->value_5c = value_f84;
                func_0007EA80(extras_1114[2]->frame, color_a44);
                extras_1114[2]->slot6(models_f20[0]);
                extras_1114[2]->fade = 1.0f;
                func_0007EA80(extras_1114[2]->frame, 0xffffffff);
            } else {
                models_f20[models_f8c[2]]->fade = fade;
                func_0007EA80(models_f20[models_f8c[2]]->frame, color_a44);
                models_f20[models_f8c[2]]->colour[0] = 0.0f;
                models_f20[models_f8c[2]]->colour[1] = 0.0f;
                models_f20[models_f8c[2]]->colour[2] = 1.75f;
                models_f20[models_f8c[2]]->colour[3] = 1.75f;
                models_f20[models_f8c[2]]->value_5c = value_f84;
                models_f20[models_f8c[2]]->slot6(models_f20[0]);
                models_f20[models_f8c[2]]->fade = 1.0f;
                func_0007EA80(models_f20[models_f8c[2]]->frame, 0xffffffff);
            }
        }
        func_001BAA50();

        if (shown_e78) {
            int saved = data_001FA1D0;
            if (saved != 1) {
                data_001FA1D0 = 1;
                data_00251D6C->slot73(1);
            }
            for (unsigned int i = 0; i < 10; i++) {
                if (effects_f5c[i] && parts_54[i].shown) {
                    Object_00047470 *model = effects_f5c[i]->model;
                    model->fade = fade;
                    func_0007EA80(model->frame, color_a44);
                    if (parts_54[i].coloured) {
                        model->colour[0] = colour_e10[0];
                        model->colour[1] = colour_e10[1];
                        model->colour[2] = colour_e10[2];
                        model->colour[3] = colour_e10[3];
                    } else {
                        model->colour[0] = 0.0f;
                        model->colour[1] = 0.0f;
                        model->colour[2] = 1.75f;
                        model->colour[3] = 1.75f;
                    }
                    model->value_5c = value_f84;
                    effects_f5c[i]->func_00015F90();
                    model->fade = 1.0f;
                    func_0007EA80(effects_f5c[i]->model->frame, 0xffffffff);
                }
            }
            if (data_001FA1D0 != saved) {
                data_001FA1D0 = saved;
                data_00251D6C->slot73(saved);
            }
        }

        if (!unknown_c10 && state_fb4 == 10) {
            func_001BA9C0();
            models_f20[0]->func_000480C0(look_4c->index_13c);
            func_001BAAA0(look_4c->point_130);
            ((Object_00025700 *)func_00025700(0xb, 0, 1, 0xf))->slot5(0, 0);
            func_001BAA50();
        }

        int saved = data_001FA1D0;
        if (saved != 1) {
            data_001FA1D0 = 1;
            data_00251D6C->slot73(1);
        }

        Vector3 eye;
        Vector3 unused;
        func_001BAB20(&eye, &data_0022FCE0->camera->point_68);
        // Retail transforms this never-written local in place and never reads the result (an uninitialised read).
        func_001BAB20(&unused, &unused);
        float closeness = func_0014C530(&eye, &data_0022FCE0->camera->point_5c);
        if (closeness < data_00251F5C.func_000694A0(0x3f)) {
            closeness = data_00251F5C.func_000694A0(0x41);
        } else if (closeness > data_00251F5C.func_000694A0(0x40)) {
            closeness = data_00251F5C.func_000694A0(0x42);
        } else {
            closeness = closeness - data_00251F5C.func_000694A0(0x3f);
            closeness /= data_00251F5C.func_000694A0(0x40) - data_00251F5C.func_000694A0(0x3f);
            closeness = (data_00251F5C.func_000694A0(0x42) - data_00251F5C.func_000694A0(0x41)) * closeness +
                   data_00251F5C.func_000694A0(0x41);
        }

        func_001BAB20(&centre.point, &position_ca4);
        if (centre.point.z < data_00251F5C.func_000694A0(0x3a)) {
            centre.point.z = data_00251F5C.func_000694A0(0x3c);
        } else if (centre.point.z > data_00251F5C.func_000694A0(0x3b)) {
            centre.point.z = data_00251F5C.func_000694A0(0x3d);
        } else {
            centre.point.z = centre.point.z - data_00251F5C.func_000694A0(0x3a);
            centre.point.z /= data_00251F5C.func_000694A0(0x3b) - data_00251F5C.func_000694A0(0x3a);
            centre.point.z = (data_00251F5C.func_000694A0(0x3d) - data_00251F5C.func_000694A0(0x3c)) * centre.point.z +
                       data_00251F5C.func_000694A0(0x3c);
        }

        Vector3 look;
        Vector3 facing;
        func_0014C4C0(&look, &data_0022FCE0->camera->point_68, &data_0022FCE0->camera->point_50);
        func_0014C4C0(&facing, &data_0022FCE0->camera->point_5c, &data_0022FCE0->camera->point_44);
        func_0014C410(&look, &look);
        func_0014C410(&facing, &facing);
        float angle = func_0014C800(&look, &facing);
        if (angle < data_00251F5C.func_000694A0(0x44)) {
            angle = data_00251F5C.func_000694A0(0x46);
        } else if (angle > data_00251F5C.func_000694A0(0x45)) {
            angle = data_00251F5C.func_000694A0(0x47);
        } else {
            angle = angle - data_00251F5C.func_000694A0(0x44);
            angle /= data_00251F5C.func_000694A0(0x45) - data_00251F5C.func_000694A0(0x44);
            angle = (data_00251F5C.func_000694A0(0x47) - data_00251F5C.func_000694A0(0x46)) * angle +
                    data_00251F5C.func_000694A0(0x46);
        }

        angle *= glow_df8;
        angle *= centre.point.z;
        angle *= closeness;
        if (shown_e78 && angle > 0.0f && (func_0004EA70() & 0x200)) {
            func_001BAC00(&glow_f54->point_84, &point_de8);
            glow_f54->colour[2] = angle;
            glow_f54->fade = fade;
            glow_f54->value_5c = value_f84;
            func_0007EA80(glow_f54->frame, color_a44);
            glow_f54->slot6(models_f20[0]);
            glow_f54->fade = 1.0f;
            func_0007EA80(glow_f54->frame, 0xffffffff);
        }

        if (data_001FA1D0 != saved) {
            data_001FA1D0 = saved;
            data_00251D6C->slot73(saved);
        }
        break;
    }
    case 13:
        if (shown_e78) {
            if (unknown_424) {
                func_001BA9C0();
                models_f20[0]->func_000480C0(look_4c->index_13c);
                Object_00014280 *trail = (Object_00014280 *)data_0022FCE0->func_000128C0(id_428);
                if (trail) {
                    trail->func_00013FF0();
                }
                func_001BAA50();
            }
            if (unknown_42c) {
                func_001BA9C0();
                models_f20[0]->func_000480C0(look_4c->index_fc);
                Object_00014280 *trail = (Object_00014280 *)data_0022FCE0->func_000128C0(id_430);
                if (trail) {
                    trail->func_00013FF0();
                }
                func_001BAA50();
                func_001BA9C0();
                models_f20[0]->func_000480C0(look_4c->index_11c);
                trail = (Object_00014280 *)data_0022FCE0->func_000128C0(id_434);
                if (trail) {
                    trail->func_00013FF0();
                }
                func_001BAA50();
            }
        } else {
            if (unknown_424) {
                Object_00014280 *trail = (Object_00014280 *)data_0022FCE0->func_000128C0(id_428);
                if (trail) {
                    trail->func_00014840(0);
                }
                unknown_424 = 0;
            }
            if (unknown_42c) {
                Object_00014280 *trail = (Object_00014280 *)data_0022FCE0->func_000128C0(id_430);
                if (trail) {
                    trail->func_00014840(0);
                }
                trail = (Object_00014280 *)data_0022FCE0->func_000128C0(id_434);
                if (trail) {
                    trail->func_00014840(0);
                }
                unknown_42c = 0;
            }
        }
        break;
    case 15:
    case 16:
        if (shown_e78 && model_f58) {
            model_f58->slot6(models_f20[0]);
        }
        break;
    }
}

// Asks object 7 through its third handler table; 0 when the action has no handler there.
void *func_00025700(unsigned int index, int first, int second, int third)
{
    Object_000265A0 *object = (Object_000265A0 *)data_0022FCE0->func_000128C0(7);
    if (index < 0x21 && data_001EC200[index]) {
        return (object->*data_001EC200[index])(first, second, third);
    }
    return 0;
}
