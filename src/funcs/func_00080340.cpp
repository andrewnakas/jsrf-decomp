/* const: 0x80000 */
/* const: 0x100000 */
/* sym: ?func_00011C90@Object_000A1C50@@UAEXXZ = 0x00080340 */
struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_0014C340(Vector3 *vector, const Vector3 *offset);
float __fastcall func_0014C6B0(const Vector3 *vector);
int func_00118710(int handle);
int func_00118BD0(int handle, Vector3 *position);
int func_001186D0(int handle);

struct Node {
    virtual ~Node();
    virtual void func_00011C90();

    Node *func_00011BD0();

    unsigned int flags;
    char unknown_08[0x10];
    Vector3 vector_18;
    char unknown_24[0x20];
};

struct Object_000121E0 : Node {
    int unknown_44[2];
};

// What func_00011BD0 returns for the player (its parent node).
struct Parent_00080340 {
    char unknown_000[0x8b4];
    int kind_8b4;
    char unknown_8b8[4];
    int value_8bc;
    float scale_8c0;
    unsigned int flags_8c4;
    float x_8c8;
    float y_8cc;
    char unknown_8d0[0xc];
    unsigned int flags_8dc;
};

// The object func_000128C0 hands back for the player's index at +0xc98.
struct Partner_00080340 {
    char unknown_000[4];
    unsigned int flags;
    char unknown_008[0x10];
    Vector3 vector_18;
    char unknown_024[0x20];
    Vector3 points_44[4];
    char unknown_074[0x170];
    Vector3 point_1e4;
    Vector3 point_1f0;
    char unknown_1fc[0xc];
    int state_208;
    Vector3 point_20c;
    Vector3 point_218;
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Segment_0014B910 {
    char unknown_00[0x38];
    int unknown_38;
};

// The ground segment the player rides on (+0x2d0): its movement this frame at +0x3c.
struct Ground_00080340 : Segment_0014B910 {
    Vector3 delta;
};

// The segment at +0x3c8: a mode and the values the player copies while it is set.
struct Rail_00080340 : Segment_0014B910 {
    int mode;
    Vector3 first;
    Vector3 second;
    int values[4];
};

struct Mark_00065ED0;
struct Entry_00015090;

struct Object_0001DEF0 {
    void func_0006F890(Segment_0014B910 *segment, const Vector3 *start, const Vector3 *end);
};

struct Object_00065730 {
    void func_000657E0(Segment_0014B910 *segment, const Vector3 *start, const Vector3 *end);
};

struct Object_00039A10 {
    void func_00066AB0(Vector3 *out, const Vector3 *in);
    void func_00065ED0(Mark_00065ED0 *mark, const Vector3 *from, const Vector3 *to);
};

struct Object_00015130 {
    void func_00015010(Entry_00015090 *entry, const Vector3 *position, int first, int second);
};

struct Object_0006DB80 {
    void func_0006DEB0(int key, int value);
    void func_0006DFC0(int key, const Vector3 *position);
};

extern Object_0001DEF0 data_0020CC58;
extern Object_0001DEF0 data_001EBABC;
extern Object_0001DEF0 data_001EC050;
extern Object_00015130 data_001EB994;
extern Object_00065730 data_001FB804;
extern Object_00065730 data_001FB8E8;
extern Object_00039A10 data_001FB8CC;
extern Object_00039A10 data_001EBAA8;
extern Object_00039A10 data_001EFC74;
extern Object_00039A10 data_001FB820;
extern Object_0006DB80 data_00251F78;

// The player (table 0x1CCFF8).
struct Object_000A1C50 : Object_000121E0 {
    virtual void func_00011C90();

    char unknown_04c[0x3c];
    float history_88[18];
    int history_d0[18];
    char unknown_118[0x24];
    Vector3 points_13c[5];
    Vector3 point_178;
    Vector3 point_184;
    char unknown_190[0x140];
    Ground_00080340 *ground_2d0;
    Segment_0014B910 *segment_2d4;
    Vector3 *point_2d8;
    char unknown_2dc[0x44];
    Mark_00065ED0 *mark_320;
    int key_324;
    char unknown_328[0x6c];
    Vector3 *point_394;
    char unknown_398[0x2c];
    Vector3 *point_3c4;
    Rail_00080340 *rail_3c8;
    int mode_3cc;
    Vector3 first_3d0;
    Vector3 second_3dc;
    char unknown_3e8[0xc];
    int values_3f4[4];
    char unknown_404[0x1c];
    Entry_00015090 *entry_420;
    char unknown_424[0x30];
    int unknown_454;
    char unknown_458[0x59c];
    int unknown_9f4;
    int unknown_9f8;
    int unknown_9fc;
    char unknown_a00[0x48];
    unsigned int timer_a48;
    char unknown_a4c[4];
    unsigned int count_a50;
    int unknown_a54;
    int unknown_a58;
    char unknown_a5c[4];
    unsigned int timer_a60;
    char unknown_a64[0x24];
    int unknown_a88;
    char unknown_a8c[0xc];
    float height_a98;
    char unknown_a9c[0xc];
    float height_aa8;
    char unknown_aac[8];
    float height_ab4;
    char unknown_ab8[0xb8];
    Vector3 point_b70;
    char unknown_b7c[0x104];
    int sound_c80;
    char unknown_c84[0x14];
    int index_c98;
    char unknown_c9c[8];
    Vector3 position_ca4;
    Vector3 previous_cb0;
    char unknown_cbc[4];
    int value_cc0;
    char unknown_cc4[0x1c];
    Vector3 points_ce0[21];
    char unknown_ddc[0x20];
    float height_dfc;
    char unknown_e00[0x50];
    unsigned int state_e50;
    char unknown_e54[8];
    int unknown_e5c;
    unsigned int timer_e60;
    char unknown_e64[4];
    int unknown_e68;
    char unknown_e6c[0x18];
    Vector3 point_e84;
    char unknown_e90[0x14];
    Vector3 point_ea4;
    char unknown_eb0[0x18];
    int unknown_ec8;
    int unknown_ecc;
    Vector3 target_ed0;
    char unknown_edc[0x24];
    Segment_0014B910 *segment_f00;
    int unknown_f04;
    Vector3 target_f08;
    char unknown_f14[4];
    int unknown_f18;
    int unknown_f1c;
    char unknown_f20[0xfc];
    Segment_0014B910 *segment_101c;
    int unknown_1020;
    char unknown_1024[0x148];
    int unknown_116c;
    int value_1170;
    int value_1174;

    float func_0007F820()
    {
        Parent_00080340 *parent = (Parent_00080340 *)func_00011BD0();
        if (value_1170 <= 0 && value_1174 <= 0) {
            return parent->scale_8c0;
        }
        return 1.0f;
    }
    int func_0007F850()
    {
        Parent_00080340 *parent = (Parent_00080340 *)func_00011BD0();
        if (value_1170 <= 0 && value_1174 <= 0) {
            return parent->value_8bc;
        }
        return value_cc0;
    }
    int func_0007F500()
    {
        if (state_e50 >= 0x14 && state_e50 <= 0x1a) {
            return 0;
        }
        return 1;
    }
    unsigned int func_0007F880()
    {
        Parent_00080340 *parent = (Parent_00080340 *)func_00011BD0();
        if (value_1170 <= 0 && value_1174 <= 0) {
            return parent->flags_8c4;
        }
        return 0;
    }
    int func_000A21C0();
    void func_0008AEB0();
    int func_00092580();
    int func_00092690();
    int func_00092750();
};

// The player's state handlers, by state (+0xe50).
extern void (Object_000A1C50::*data_0020D838[])();

// Slot 1, the player's per-frame update. Outside states 0x14-0x1a (func_0007F500) counts the timer at +0xe60 down and
// keeps the handle at +0xc80 following the player's position (restarting it with func_000A21C0 when func_00118710
// says it is gone), or releases it once the timer is out. While the ground segment at +0x2d0 is active and moving,
// moves the player's points (and the partner object for +0xc98) by its movement; then updates the player's entries
// in the lists, copies the segment at +0x3c8 and runs its mode's function, shifts the two 18-entry histories, sets
// +0xa88 when an older scale below 0.5 follows one of 0.8 or more, counts +0xa48/+0xa50/+0xa60, runs the state's
// handler and, while +0xf1c is set, sets +0xf18 once the larger of the parent's |+0x8c8| and |+0x8cc| reaches 1 and
// the partner is in state 3. Ends with func_0008AEB0.
void Object_000A1C50::func_00011C90()
{
    if (func_0007F500()) {
        unknown_e68 = 0;
        if (timer_e60 > 0) {
            if (--timer_e60 == 0) {
                unknown_e68 = 1;
            }
            if (sound_c80 < 0) {
                sound_c80 = func_000A21C0();
            } else if (func_00118710(sound_c80)) {
                func_00118BD0(sound_c80, &position_ca4);
            } else {
                sound_c80 = func_000A21C0();
            }
        } else if (sound_c80 >= 0) {
            func_001186D0(sound_c80);
            sound_c80 = -1;
        }
    }
    if (func_0007F880() & 0x400000) {
        unknown_e5c = 1;
    }
    if (ground_2d0->unknown_38) {
        if (func_0014C6B0(&ground_2d0->delta) > 0.0f) {
            int i;
            func_0014C340(&previous_cb0, &ground_2d0->delta);
            func_0014C340(&position_ca4, &ground_2d0->delta);
            for (i = 0; i < 5; i++) {
                func_0014C340(&points_13c[i], &ground_2d0->delta);
            }
            func_0014C340(&point_178, &ground_2d0->delta);
            func_0014C340(&point_184, &ground_2d0->delta);
            for (i = 0; i < 21; i++) {
                func_0014C340(&points_ce0[i], &ground_2d0->delta);
            }
            func_0014C340(&point_e84, &ground_2d0->delta);
            func_0014C340(&point_ea4, &ground_2d0->delta);
            func_0014C340(&point_b70, &ground_2d0->delta);
            height_dfc += ground_2d0->delta.y;
            height_a98 += ground_2d0->delta.y;
            height_aa8 += ground_2d0->delta.y;
            height_ab4 += ground_2d0->delta.y;
            flags |= 0x80000;
            vector_18.x = -ground_2d0->delta.x;
            vector_18.y = -ground_2d0->delta.y;
            vector_18.z = -ground_2d0->delta.z;
            Partner_00080340 *partner = (Partner_00080340 *)data_0022FCE0->func_000128C0(index_c98);
            if (partner) {
                func_0014C340(&partner->points_44[0], &ground_2d0->delta);
                func_0014C340(&partner->points_44[1], &ground_2d0->delta);
                func_0014C340(&partner->points_44[2], &ground_2d0->delta);
                func_0014C340(&partner->points_44[3], &ground_2d0->delta);
                func_0014C340(&partner->point_1e4, &ground_2d0->delta);
                func_0014C340(&partner->point_1f0, &ground_2d0->delta);
                func_0014C340(&partner->point_20c, &ground_2d0->delta);
                func_0014C340(&partner->point_218, &ground_2d0->delta);
                partner->flags |= 0x100000;
                partner->vector_18.x = ground_2d0->delta.x;
                partner->vector_18.y = ground_2d0->delta.y;
                partner->vector_18.z = ground_2d0->delta.z;
            }
        } else {
            flags &= ~0x80000;
            Partner_00080340 *partner = (Partner_00080340 *)data_0022FCE0->func_000128C0(index_c98);
            if (partner) {
                partner->flags &= ~0x100000;
            }
        }
    }
    data_0020CC58.func_0006F890(ground_2d0, &previous_cb0, &position_ca4);
    if (!unknown_f04) {
        data_001EBABC.func_0006F890(segment_f00, &previous_cb0, &position_ca4);
    }
    Rail_00080340 *rail = rail_3c8;
    if (rail->unknown_38) {
        mode_3cc = rail->mode;
        first_3d0 = rail->first;
        second_3dc = rail->second;
        values_3f4[0] = rail->values[0];
        values_3f4[1] = rail->values[1];
        values_3f4[2] = rail->values[2];
        values_3f4[3] = rail->values[3];
        switch (mode_3cc) {
        case 0:
            func_00092580();
            break;
        case 1:
            func_00092690();
            break;
        case 2:
            func_00092750();
            break;
        }
    }
    data_001EC050.func_0006F890(rail_3c8, &previous_cb0, &position_ca4);
    data_001EB994.func_00015010(entry_420, &position_ca4, 0, 0);
    data_001FB804.func_000657E0(segment_2d4, &previous_cb0, &position_ca4);
    data_001FB8CC.func_00066AB0(point_2d8, &position_ca4);
    data_001EBAA8.func_00066AB0(point_394, &position_ca4);
    data_001FB8E8.func_000657E0(segment_101c, &previous_cb0, &position_ca4);
    data_001EFC74.func_00066AB0(point_3c4, &position_ca4);
    data_001FB820.func_00065ED0(mark_320, &previous_cb0, &position_ca4);
    data_00251F78.func_0006DFC0(key_324, &points_ce0[11]);
    if (func_0007F500()) {
        if (unknown_116c) {
            data_00251F78.func_0006DEB0(key_324, 0);
        } else {
            data_00251F78.func_0006DEB0(key_324, 1);
        }
    } else {
        data_00251F78.func_0006DEB0(key_324, 0);
    }
    previous_cb0 = position_ca4;
    if (unknown_f04 && func_0007F500()) {
        unknown_ecc = 0;
        target_ed0 = target_f08;
        unknown_ec8 = 1;
    }
    unsigned int i;
    for (i = 17; i > 0; i--) {
        history_88[i] = history_88[i - 1];
        history_d0[i] = history_d0[i - 1];
    }
    history_88[0] = func_0007F820();
    history_d0[0] = func_0007F850();
    unknown_a88 = 0;
    for (i = 0; i < 18; i++) {
        if (history_88[i] >= 0.8f) {
            break;
        }
    }
    for (; i < 18; i++) {
        if (history_88[i] < 0.5f) {
            unknown_a88 = 1;
            break;
        }
    }
    if (timer_a48 > 0) {
        timer_a48--;
    }
    if (unknown_1020 && ((Parent_00080340 *)func_00011BD0())->kind_8b4 == 4 &&
        (((Parent_00080340 *)func_00011BD0())->flags_8dc & 4)) {
        count_a50++;
        if (!unknown_a54 && count_a50 > 120) {
            unknown_a54 = 1;
        }
    } else {
        count_a50 = 0;
        unknown_a54 = 0;
    }
    if (unknown_454 && ((Parent_00080340 *)func_00011BD0())->kind_8b4 == 4 &&
        (((Parent_00080340 *)func_00011BD0())->flags_8dc & 0x10)) {
        unknown_a58 = 1;
    } else {
        unknown_a58 = 0;
    }
    if (timer_a60 > 0) {
        timer_a60--;
    }
    unknown_9f4 = 0;
    unknown_9f8 = 0;
    unknown_9fc = 0;
    unknown_f1c = 0;
    void (Object_000A1C50::*handler)() = data_0020D838[state_e50];
    if (handler) {
        (this->*handler)();
    }
    if (unknown_f1c) {
        if (!unknown_f18) {
            Parent_00080340 *parent = (Parent_00080340 *)func_00011BD0();
            float x = parent->x_8c8 < 0.0f ? -parent->x_8c8 : parent->x_8c8;
            float y = parent->y_8cc < 0.0f ? -parent->y_8cc : parent->y_8cc;
            float tilt = x > y ? x : y;
            if (tilt >= 1.0f) {
                Partner_00080340 *partner = (Partner_00080340 *)data_0022FCE0->func_000128C0(index_c98);
                if (partner && partner->state_208 == 3) {
                    unknown_f18 = 1;
                }
            }
        }
    } else if (unknown_f18) {
        unknown_f18 = 0;
    }
    func_0008AEB0();
}
