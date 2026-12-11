/* const: 0x100000 */
/* const: 0x200000 */
struct Vector3 { float x, y, z; };
struct Angles_000C1300 { int x, y, z; };
struct Object_000C1440 { int func_000C1450(int, int, int); };
struct Object_00157F10 : Object_000C1440 {
    void func_000C1F20(Angles_000C1300 *, Vector3 *, int);
    int func_000C1630();
};
extern Object_00157F10 *data_00257CE8;
struct Game { void *func_000128C0(int); };
extern Game *data_0022FCE0;
struct Object_000C1270 {
    char unknown_00[0xac]; int state, lastState; char unknown_b4[4];
    Vector3 direction; float speed;
};
extern Object_000C1270 *data_00257CE4;
struct Rider_000C7E90 {
    char unknown_00[0xe60]; unsigned int count;
    char unknown_e64[0x188]; int slots[3]; Vector3 points[3];
};
struct Object_00047470 {
    void func_00047970(void *, int);
    void func_000480C0(unsigned int);
};
struct Object_0006DB80 { void func_0006DEB0(int, int); };
extern Object_0006DB80 data_00251F78;
void __fastcall func_001BA9C0();
void __fastcall func_001BAAA0(float *);
void __fastcall func_001BB330(int);
void __fastcall func_001BB2E0(int);
void __fastcall func_001BB380(int);
void __fastcall func_001BAB20(Vector3 *, const Vector3 *);
void __fastcall func_001BAA50();
struct Object_000C7910 {
    char unknown_04[0x44]; Vector3 original; Angles_000C1300 angles;
    float speed, lift;
    char unknown_68[0x28]; unsigned int flags;
    char unknown_94[4]; int handle;
    char unknown_9c[0x20]; int state;
    char unknown_c0[0x10]; Vector3 position;
    char unknown_dc[0x5c]; float travel; int slot, timer;
    char unknown_144[0x40]; Object_00047470 *model;
    char unknown_188[0x14]; void *motion;
    char unknown_1a0[0x14]; float blend;
    char unknown_1b8[4]; int mode;
    char unknown_1c0[0x7c]; unsigned int itemFlags;
    virtual void func_000C7E90();
};

// Follows a rider attachment, then releases into a transformed model position.
void Object_000C7910::func_000C7E90()
{
    Rider_000C7E90 *rider = (Rider_000C7E90 *)data_0022FCE0->func_000128C0(0x2c);
    if (rider) position = rider->points[slot];
    if (mode == 20) {
        float rest = 1.0f - blend;
        position.x = original.x * blend + rest * position.x;
        position.y = original.y * blend + rest * position.y;
        position.z = original.z * blend + rest * position.z;
        return;
    }
    travel = data_00257CE4->speed + travel;
    if (data_00257CE4->speed > 0.0f) {
        Angles_000C1300 facing = angles;
        data_00257CE8->func_000C1F20(&facing, &data_00257CE4->direction, 0x38e);
        angles.x = facing.x;
        angles.y = facing.y;
    } else {
        angles.x = data_00257CE8->func_000C1450(angles.x, 0, 0x38e);
    }
    if (data_00257CE4->lastState != 2 && data_00257CE4->state == 2) --timer;
    if (travel > 400.0f || !data_00257CE8->func_000C1630() || (flags & 0x10) || timer <= 0) {
        Vector3 origin = {0.0f};
        func_001BA9C0();
        func_001BAAA0(&position.x);
        func_001BB330(angles.y + 0x8000);
        func_001BB2E0(angles.x);
        func_001BB380(angles.z);
        model->func_00047970(motion, 0);
        if (slot == 0) {
            model->func_000480C0(4);
            func_001BAB20(&position, &origin);
            state = 25;
        } else {
            model->func_000480C0(8);
            func_001BAB20(&position, &origin);
            state = 24;
        }
        func_001BAA50();
        if (rider) {
            rider->slots[slot] = 0;
            if (rider->count > 0) flags |= 0x100000;
        }
        slot = -1;
        flags = (flags & 0xfbfffff9) | 0x200000;
        lift = -0.01f;
        data_00251F78.func_0006DEB0(handle, 1);
        itemFlags &= 0xfffffbe4;
    }
}
