/* const: 0x10000 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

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
    virtual void __stdcall slot71(int texture);
};

extern Device_00251D6C *data_00251D6C;
extern int data_001FA1CC;

// Hands `value` to the device slot when the cached state differs.
#define SET_STATE(cache, slot, value) \
    if (cache != (value)) { \
        cache = (value); \
        data_00251D6C->slot(value); \
    }

// The model the particles are drawn with: flags at +0x24, alpha at +0x58, slot 5 draws it.
struct Model_000649D0 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);

    char unknown_04[0x20];
    unsigned int flags;
    char unknown_28[0x30];
    float alpha;
};

// One of the effect's particles: position, direction, two sets of angles, the trail count and length.
struct Particle_000649D0 {
    Vector3 position;
    Vector3 direction;
    char unknown_18[0x20];
    float turn[3];
    float tilt[3];
    char unknown_50[0x18];
    int yaw;
    int pitch;
    int trail;
    float length;
    char unknown_78[0xc];
    int value_84;
};

float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
int func_0014C7A0(float cosine);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
// The heading of `direction` about the y axis (16-bit angle, 65536 a turn): the angle between its level part and
// -z, taken the other way round when it points to +x. Static with its single caller func_000649D0 in view, so the
// compiler passes `direction` in eax.
static int func_00060BD0(const Vector3 *direction)
{
    Vector3 forward = { 0.0f, 0.0f, -1.0f };
    Vector3 level = *direction;
    level.y = 0.0f;
    func_0014C410(&level, &level);
    float cosine = func_0014C800(&level, &forward);
    int angle = func_0014C7A0(cosine);
    if (level.x > 0.0f) {
        return 0x10000 - angle;
    }
    return angle;
}
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
int func_0014C770(float y);
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAC50(int *angles, int zero);
void __fastcall func_001BADB0(Vector3 *vector);
void __fastcall func_001BB270(float *scale);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);

// The class whose table is at 0x1CB040.
struct Object_00062390 {
    char unknown_000[0x80];
    int *order;
    char unknown_084[0xc];
    int count;
    char unknown_094[0x40];
    Vector3 pivot;
    char unknown_0e0[0x2e8];
    int limit;
    char unknown_3cc[0xc];
    int steps;
    char unknown_3dc[0x38c];
    int facing;
    int pivoted;
    char unknown_770[0x10];
    int additive;
    char unknown_784[0xd50];
    Particle_000649D0 **particles;
    Vector3 *previous;
    char unknown_14dc[0x70];
    Model_000649D0 *model;
    int value_1550;

    unsigned int func_000613F0(int index);
    float func_000619D0(int index, int axis);
    void func_00061F10();
    void func_000649D0();
};

// Degrees to the 65536-a-turn angle units of func_001BAC50.
static inline int Angle(float degrees)
{
    return (int)(degrees * 182.04445f);
}

// The rest of drawing particle `index` once the matrix is at its position: turned to the pivot at +0xd4 in facing mode
// 1 (unless +0x76c did it first), along the direction in facing mode 2, then the two angle sets, the scale by age and
// the model.
#define DRAW_PARTICLE() \
    if (facing == 1 && !pivoted) { \
        func_001BADB0(&pivot); \
    } \
    if (facing == 2) { \
        particle->yaw = func_00060BD0(&particle->direction); \
        direction = particle->direction; \
        func_0014C410(&direction, &direction); \
        particle->pitch = func_0014C770(direction.y); \
        func_001BB330(particle->yaw); \
        func_001BB2E0(particle->pitch); \
    } \
    angles[0] = Angle(particle->tilt[0]); \
    angles[1] = Angle(particle->tilt[1]); \
    angles[2] = Angle(particle->tilt[2]); \
    func_001BAC50(angles, 0); \
    angles[0] = Angle(particle->turn[0]); \
    angles[1] = Angle(particle->turn[1]); \
    angles[2] = Angle(particle->turn[2]); \
    func_001BAC50(angles, 0); \
    for (i = 0; i <= 2; i++) { \
        scale[i] = func_000619D0(index, i); \
    } \
    func_001BB270(scale); \
    if (!value_1550) { \
        model->slot5(0, 0); \
    } else { \
        model->slot5(value_1550, particle->value_84); \
    } \
    func_001BAA50();

// Rides along: the body of src/funcs/func_000649D0.cpp, the only caller.
// Draws the live particles (the list at +0x80, +0x90 of them) with the model at +0x154c, alpha from each particle's
// colour; a particle with a trail (+0x70) is drawn again that many times back towards its previous position (+0x14d8)
// by +0x74 / +0x3d8 per step. Stops after +0x3c8 draws. The texture stage cache data_001FA1CC follows +0x780.
void Object_00062390::func_000649D0()
{
    data_0022FCE0->func_000128C0(7);
    func_00061F10();
    if (!count) {
        return;
    }
    model->flags &= ~8;
    if (additive) {
        SET_STATE(data_001FA1CC, slot71, 1);
    } else {
        SET_STATE(data_001FA1CC, slot71, 0);
    }
    int drawn = 0;
    for (int n = 0; n < count; n++) {
        int i;
        int angles[3];
        Vector3 direction;
        float scale[3];
        int index = order[n];
        Particle_000649D0 *particle = particles[index];
        model->alpha = (float)(int)(func_000613F0(index) >> 24) * (1.0f / 255.0f);
        func_001BA9C0();
        if (pivoted) {
            func_001BADB0(&pivot);
        }
        func_001BAAA0(&particle->position.x);
        DRAW_PARTICLE()
        if (++drawn >= limit) {
            return;
        }
        if (particle->trail) {
            float stepX = (particle->position.x - previous[index].x) * particle->length / steps;
            float stepY = (particle->position.y - previous[index].y) * particle->length / steps;
            float stepZ = (particle->position.z - previous[index].z) * particle->length / steps;
            for (i = 0; i < particle->trail; i++) {
                float k = (float)(i + 1);
                Vector3 at;
                at.x = particle->position.x - stepX * k;
                at.y = particle->position.y - stepY * k;
                at.z = particle->position.z - stepZ * k;
                func_001BA9C0();
                func_001BAAA0(&at.x);
                DRAW_PARTICLE()
                if (++drawn >= limit) {
                    break;
                }
            }
            if (i < particle->trail) {
                return;
            }
        }
    }
}
