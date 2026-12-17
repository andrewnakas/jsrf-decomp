/* fuzzy: 90.3 */
struct Vector3 {
    float x;
    float y;
    float z;
};

// Three angles (x, y, z).
struct Angles_000C1300 {
    int x;
    int y;
    int z;
};

struct Rotation_000D2B90 {
    Vector3 axis;
    int angle;
};

struct Frame_000C1490 {
    int kind;
    char unknown_04[0x34];
    Frame_000C1490 *next;
};

// The object at data_00257CE8 (func_00157F10 is the engine's).
struct Object_00157F10 {
    void func_000C1300(Angles_000C1300 *angles, Vector3 *direction);
    void func_000C1490(Vector3 *out, Frame_000C1490 *frame, float first, float second);
};

extern Object_00157F10 *data_00257CE8;

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0xe60];
    unsigned int value_e60;
};

struct Object_00047470 {
    void func_00047970(void *data, int argument);
    void func_000480C0(unsigned int index);
};

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC70(Rotation_000D2B90 *rotation);
void __fastcall func_001BB330(int angle);
void __fastcall func_0014C3B0(Vector3 *out, const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);

// The object a behaviour serves (at 0x4).
struct Object_000C5B50 {
    int func_000C5B10(int message, void *data);

    char unknown_00[0x44];
    Vector3 position;
    Angles_000C1300 angles;
    float speed;
    float climb;
    char unknown_64[0x10];
    Vector3 value_74;
    char unknown_80[0x24];
    unsigned int flags;
};

// The class (constructor func_000D27F0) whose slot 0 runs the member-function table at 0x2169e0.
struct Object_000D27F0 {
    char unknown_000[0x4];
    Object_000C5B50 *owner;
    int state;
    char unknown_00c[0x8];
    Vector3 position;
    char unknown_020[0x20];
    Vector3 direction;
    char unknown_04c[0x3c];
    int value_88;
    char unknown_08c[0xe38];
    Rotation_000D2B90 rotation;
    char unknown_ed4[0x20];
    Object_00047470 **models;
    char unknown_ef8[0x18];
    void *data_f10;
    char unknown_f14[0x1c];
    int value_f30;
    char unknown_f34[0x5c];
    Frame_000C1490 *frames;

    void func_000D27A0();
    void func_000D34B0();
};

// Finds the first kind-0 frame of the list at 0xf90. With 0x88 clear: the direction at 0x40 comes from the frame
// (func_000C1490, flattened and normalised unless zero); when the player (object 0x2c) counts at 0xe60, the owner
// stops and climbs at 0.9259259 (25/27), state 0x15 / 0x30 at 0xf30 0x10 when the player's side of the direction
// is ahead, else 0x17 / 0x12; its flags change (0x6008000 off, 0x1000000 on), func_000D27A0 runs and it gets
// message 0x10. With 0x88 set: the direction is the owner's heading, it climbs at 0.1 (state 0x19, 0x14 at 0xf30),
// and the model poses at the owner turned a half turn (data at 0xf10, frame 9) to place the position at 0x14.
void Object_000D27F0::func_000D34B0()
{
    int back = 0;
    for (Frame_000C1490 *frame = frames; frame; frame = frame->next) {
        if (frame->kind == 0) {
            if (value_88 == 0) {
                data_00257CE8->func_000C1490(&direction, frame, 0.0f, 1.0f);
                if (direction.x != 0.0f || direction.z != 0.0f) {
                    direction.y = 0.0f;
                    func_0014C410(&direction, &direction);
                }
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(0x2c);
                if (!(player && player->value_e60 > 0)) {
                    return;
                }
                owner->speed = 0.0f;
                Vector3 side;
                func_0014C3B0(&side, &owner->value_74, &direction);
                if (side.y >= 0.0f) {
                    owner->climb = 0.9259259f;
                    state = 0x15;
                    value_f30 = 0x10;
                    owner->flags &= 0xf9ff7fff;
                    owner->flags |= 0x1000000;
                    func_000D27A0();
                    owner->func_000C5B10(0x10, &owner->position);
                    return;
                } else {
                    back = 1;
                    break;
                }
            } else {
                data_00257CE8->func_000C1300(&owner->angles, &direction);
                owner->flags |= 0x1000000;
                owner->climb = 0.1f;
                state = 0x19;
                value_f30 = 0x14;
                func_001BAA00();
                func_001BAAA0(&owner->position.x);
                func_001BAC70(&rotation);
                func_001BB330(owner->angles.y + 0x8000);
                models[0]->func_00047970(data_f10, 0);
                models[0]->func_000480C0(9);
                func_001BAB20(&position, 0);
                func_001BAA50();
                return;
            }
        }
    }
    if (back) {
        owner->climb = 0.9259259f;
        state = 0x17;
        value_f30 = 0x12;
        owner->flags &= 0xf9ff7fff;
        owner->flags |= 0x1000000;
        func_000D27A0();
        owner->func_000C5B10(0x10, &owner->position);
    }
}
