/* sym: ?func_000D77D0@Object_000EDC30@@UAEXXZ = 0x000EFB20 */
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

struct Object_00157F10 {
    void func_000C1300(Angles_000C1300 *angles, Vector3 *direction);
    void func_000C1EA0(int key);
};

extern Object_00157F10 *data_00257CE8;

struct Object_000C1270 {
    char unknown_00[0x7c];
    Vector3 position;
};

extern Object_000C1270 *data_00257CE4;

struct Object_0003E750 {
    void func_0003F410(int key, int value);
};

extern Object_0003E750 data_002314B0;

// Object 0xe8.
struct Object_000607B0 {
    void func_000606C0(int key, Vector3 *value);
    void func_00060810(int key);
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

extern Vector3 data_0021A98C;
extern Vector3 data_0021A998;

struct Object_00047470 {
    void func_00047970(void *data, int argument);
};

struct Holder_000EDC30 {
    Object_00047470 *model;
};

// The behaviour's limits: its range at 0x8.
struct Limit_000F02F0 {
    int count;
    int unknown_04;
    float range;
    int unknown_0c;
    int interval;
};

// The object a behaviour serves (at 0x4): its position at 0x44, angles at 0x50, height at 0x70 and flags at 0xa4.
struct Object_000C5B50 {
    char unknown_00[0x44];
    Vector3 position;
    Angles_000C1300 angles;
    char unknown_5c[0x14];
    float value_70;
    char unknown_74[0x30];
    unsigned int flags;

    int func_000C5B10(int message, void *data);
    void func_000C5B40(int id, void *position);
    void func_000C5B50(int *handle);
    int func_000C5B70(int handle);
};

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *from, const Vector3 *to);
float __fastcall func_0014C460(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);

// The base with a pure slot 0 (table 0x1CE304).
struct Object_000CC600 {
    virtual void func_000CD1E0() = 0;
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C80_1(int argument);
    virtual ~Object_000CC600();
};

struct Object_000CD1E0 : Object_000CC600 {
    virtual void func_000CD1E0();
    virtual void func_00011C90();
    virtual ~Object_000CD1E0();
    virtual void func_000CD210();
    virtual void func_000CD800();
    virtual void func_000CD850();
    virtual void func_000D77D0() = 0;
    virtual void func_000D7880() = 0;

    Object_000C5B50 *owner;
    int state;
    char unknown_0c[8];
    Vector3 position;
    char unknown_20[0x4c];
};

// The class whose table is at 0x1CEFAC (constructor func_000EDC30).
struct Object_000EDC30 : Object_000CD1E0 {
    virtual void func_00011C80(int argument);
    virtual void func_00011C80_1(int argument);
    virtual ~Object_000EDC30();
    virtual void func_000CD210();
    virtual void func_000CD800();
    virtual void func_000CD850();
    virtual void func_000D77D0();
    virtual void func_000D7880();

    char unknown_06c[0x68];
    Limit_000F02F0 *limit;
    char unknown_0d8[4];
    int mode_0dc;
    int turn;
    char unknown_0e4[0x10];
    Holder_000EDC30 *holder;
    char unknown_0f8[4];
    int handle_0fc;
    char unknown_100[0x254];
    int effect_354;
    int effect_358;
    int effect_35c;
    char unknown_360[0x1c];
    Vector3 point_37c;
    Angles_000C1300 angles_388;
    char unknown_394[8];
    int key_39c;
    int key_3a0;
    char unknown_3a4[0x10];
    int value_3b4;
    int value_3b8;
    int value_3bc;

    void func_000EEED0();
    void func_000F0690();
};

// The modes' handlers (0x21a92c), by the mode at 0xdc.
extern void (Object_000EDC30::*data_0021A92C[])();

// Slot 8. In mode 0 it watches the object at data_00257CE4: closer than 60 it goes to mode 4; inside the limit's
// range it goes to mode 1 when that object lies ahead of its heading (turned by 0xe0) by more than 0.7, or to mode 6
// ahead of the angle at 0x38c with the owner's flag 0x2000000. Other modes run their handler. Then it moves
// (func_000F0690), poses the model at the position with the owner's angles (func_000EEED0), keeps the effects at
// 0x354/0x358 (and 0x35c at 0x37c in the flag 0x2000000 state) live below a height of 200, places the keys at
// 0x39c/0x3a0 for node 0xe8 at data_0021A98C/data_0021A998 and runs one of the owner's handles 0x3b4/0x3b8 below a
// height of 300 (state 2 the first, else the second); with the flag 0x2000000 the keys are dropped and the three
// handles stopped.
void Object_000EDC30::func_000D77D0()
{
    if (mode_0dc == 0) {
        Vector3 way;
        float ahead[4];
        func_0014C4C0(&way, &data_00257CE4->position, &owner->position);
        float distance = func_0014C460(&way, &way);
        if (!(owner->flags & 0x2000000)) {
            if (60.0f > distance) {
                mode_0dc = 4;
            } else if (distance < limit->range) {
                Angles_000C1300 angles;
                angles.x = 0;
                angles.y = owner->angles.y + turn;
                angles.z = 0;
                data_00257CE8->func_000C1300(&angles, (Vector3 *)ahead);
                if (func_0014C800(&way, (Vector3 *)ahead) > 0.7f) {
                    mode_0dc = 1;
                }
            }
        } else if (distance < limit->range) {
            Angles_000C1300 angles;
            angles.y = angles_388.y;
            angles.x = 0;
            angles.z = 0;
            data_00257CE8->func_000C1300(&angles, (Vector3 *)ahead);
            if (func_0014C800(&way, (Vector3 *)ahead) > 0.7f) {
                mode_0dc = 6;
            }
        }
    } else {
        (this->*data_0021A92C[mode_0dc])();
    }
    func_000F0690();
    func_001BAA00();
    func_001BAAA0(&position.x);
    func_001BB330(owner->angles.y + 0x8000);
    func_001BB2E0(owner->angles.x);
    func_001BB380(owner->angles.z);
    holder->model->func_00047970((void *)handle_0fc, 0);
    func_000EEED0();
    if (!(owner->flags & 1) && (owner->flags & 0x4000)) {
        if (effect_354 != -1) {
            if (owner->value_70 < 200.0f) {
                data_002314B0.func_0003F410(effect_354, 1);
                data_00257CE8->func_000C1EA0(effect_354);
            } else {
                data_002314B0.func_0003F410(effect_354, 0);
            }
        }
        if (effect_358 != -1) {
            if (owner->value_70 < 200.0f) {
                data_002314B0.func_0003F410(effect_358, 1);
                data_00257CE8->func_000C1EA0(effect_358);
            } else {
                data_002314B0.func_0003F410(effect_358, 0);
            }
        }
        if ((owner->flags & 0x2000000) && !(owner->flags & 0x1000) && effect_35c != -1) {
            func_001BAA00();
            func_001BAAA0(&point_37c.x);
            func_001BB330(angles_388.y + 0x8000);
            func_001BB2E0(angles_388.x);
            func_001BB380(angles_388.z);
            if (owner->value_70 < 200.0f) {
                data_002314B0.func_0003F410(effect_35c, 1);
                data_00257CE8->func_000C1EA0(effect_35c);
            } else {
                data_002314B0.func_0003F410(effect_35c, 0);
            }
            func_001BAA50();
        }
    }
    if (!(owner->flags & 0x2000000)) {
        float point[4];
        func_001BAB20((Vector3 *)point, &data_0021A98C);
        Object_000607B0 *object = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
        if (object) {
            object->func_000606C0(key_39c, (Vector3 *)point);
        }
        func_001BAB20((Vector3 *)point, &data_0021A998);
        object = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
        if (object) {
            object->func_000606C0(key_3a0, (Vector3 *)point);
        }
        if (owner->value_70 < 300.0f) {
            if (state != 2) {
                owner->func_000C5B50(&value_3b4);
                if (owner->func_000C5B70(value_3b8)) {
                    owner->func_000C5B40(value_3b8, &owner->position);
                } else {
                    value_3b8 = owner->func_000C5B10(0, &owner->position);
                }
            } else {
                owner->func_000C5B50(&value_3b8);
                if (owner->func_000C5B70(value_3b4)) {
                    owner->func_000C5B40(value_3b4, &owner->position);
                } else {
                    value_3b4 = owner->func_000C5B10(0, &owner->position);
                }
            }
        } else {
            owner->func_000C5B50(&value_3b4);
            owner->func_000C5B50(&value_3b8);
        }
    } else {
        Object_000607B0 *object = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
        if (object) {
            object->func_00060810(key_39c);
        }
        object = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
        if (object) {
            object->func_00060810(key_3a0);
        }
        owner->func_000C5B50(&value_3b4);
        owner->func_000C5B50(&value_3b8);
        owner->func_000C5B50(&value_3bc);
    }
    func_001BAA50();
}
