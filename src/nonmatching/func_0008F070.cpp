/* fuzzy: 90.6 */
struct Vector3 {
    float x;
    float y;
    float z;
};

// A face: a point on it, its distance and its normal (+0x10).
struct Plane_0007F030 {
    Vector3 point;
    float distance;
    Vector3 normal;
};

// A plane as the walls keep it (0x20 bytes).
struct Triangle_0006F8C0 {
    Vector3 point;
    float distance;
    Vector3 normal;
    float unknown_1c;
};

// One wall a move touches (0x124 bytes): its plane, how deep the move went into it, its corners and kind (+0x120).
struct Wall_00082FB0 {
    Triangle_0006F8C0 plane;
    float depth;
    Vector3 points[20];
    unsigned int count;
    unsigned int flags;
    int unknown_11c;
    int kind;
};

// The walls func_00088620 / func_00088F30 gather for a move (up to 20).
struct Move_0007F110 {
    Wall_00082FB0 walls[20];
};

struct Contact_00088550 {
    char unknown_00[0x10];
    Vector3 normal;
    char unknown_1c[0x108];
};

// What func_00018260 tests a segment against: counted parts at +4, +0xc, +0x14 and +0x1c.
struct Model_00018260 {
    void *unknown_00;
    unsigned int count_04;
    void *unknown_08;
    unsigned int count_0c;
    void *unknown_10;
    unsigned int count_14;
    void *unknown_18;
    unsigned int count_1c;
    int unknown_20;
};

// What func_00018260 reports: two lists.
struct Hit_00018260 {
    int count0;
    void *list0;
    int count1;
    void *list1;
};

struct Hits_000C4C60;
struct Contact_000C4A90;

// A face contact (0x58 bytes).
struct FaceContact_0008F070 {
    Vector3 corners[3];
    int flags;
    int attr;
    Vector3 point;
    char unknown_38[0x10];
    Vector3 normal;
};

// An edge contact (0x84 bytes).
struct EdgeContact_0008F070 {
    Vector3 start;
    char unknown_0c[0x18];
    Vector3 corners[3];
    int flags;
    int attr;
    Vector3 point;
    char unknown_5c[0x10];
    Vector3 normal;
};

struct Object_00016200 {
    int func_00018260(Model_00018260 *model, Vector3 *from, Vector3 *to, Hit_00018260 *hit, int mask, int flags);
    int func_000194B0(Hits_000C4C60 *hits, Contact_000C4A90 **nearest);
};

extern Object_00016200 data_0022FCE8;
extern Vector3 data_0020DAA0;

// The player's model: its five probe points (+0x24), the centre (+0x60), five sweep points (+0x6c) and the wall
// probe offset (+0x108).
struct Model_0008F070 {
    char unknown_00[0x24];
    Vector3 points[5];
    Vector3 centre;
    Vector3 sweeps[5];
    char unknown_a8[0x60];
    Vector3 probe;
};

// The player's settings at +0x2a0: the wall angle limit at +0xf8.
struct Settings_0008F070 {
    char unknown_00[0xf8];
    int limit;
};

void func_001BAA00();
void __fastcall func_001BAA50();
void func_001BAA60(float x, float y, float z);
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_0014C300(Vector3 *out, const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C340(Vector3 *vector, const Vector3 *offset);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
float __fastcall func_0014BD00(Vector3 *out, const Vector3 *point, const Plane_0007F030 *plane);
void func_0014BD80(Plane_0007F030 *plane, const Vector3 *a, const Vector3 *b, const Vector3 *c);
int func_0014C7D0(float x, float z);
int func_0004A7F0(int first, int second);

// The player.
struct Object_000A1C50 {
    char unknown_000[0x13c];
    Vector3 points_13c[5];
    Vector3 value_178;
    Vector3 value_184;
    int value_190;
    int value_194;
    int value_198;
    int value_19c;
    Vector3 value_1a0;
    Vector3 value_1ac;
    char unknown_1b8[0x28];
    Model_00018260 model_1e0;
    char unknown_204[0x9c];
    Settings_0008F070 *settings_2a0;
    char unknown_2a4[4];
    Model_0008F070 *model_2a8;
    char unknown_2ac[0x814];
    int angle_ac0;
    char unknown_ac4[0x40];
    int value_b04;
    char unknown_b08[0x2c];
    int value_b34;
    int value_b38;
    char unknown_b3c[0x2c];
    int angle_b68;
    Triangle_0006F8C0 *wall_b6c;
    Triangle_0006F8C0 plane_b70;
    char unknown_b90[0x100];
    char *table_c90;
    char unknown_c94[0x10];
    Vector3 position_ca4;
    char unknown_cb0[0xc];
    int angle_cbc;
    int angle_cc0;
    int angle_cc4;
    char unknown_cc8[0xc];
    float speed_cd4;
    char unknown_cd8[4];
    float value_cdc;
    char unknown_ce0[0x120];
    int value_e00;
    char unknown_e04[0xa0];
    Triangle_0006F8C0 plane_ea4;
    char unknown_ec4[0x288];
    int attr_114c;
    char unknown_1150[0x18];
    int index_1168;

    int func_0007EFC0(const Plane_0007F030 *plane);
    int func_0007F6F0(Vector3 *from, Vector3 *to, int pitch);
    int func_00087200(Vector3 *to, int *angles, Vector3 *from);
    unsigned int func_00088550(Contact_00088550 *contacts, unsigned int count);
    unsigned int func_00088620(Vector3 *from, Vector3 *to, int argument, Wall_00082FB0 *walls, unsigned int count,
                               int mask, float radius);
    unsigned int func_00088F30(Vector3 *to, Vector3 *from, Wall_00082FB0 *walls, unsigned int count, int mask,
                               float radius);
    void func_00089950(Vector3 *out, Move_0007F110 *move, int kind, const Plane_0007F030 *plane);
    int func_0008BF30(Vector3 *to, int *angles, Vector3 *from);
    int func_0008EAA0(int *result, Vector3 *target);
    int func_0008F070(int *result, Vector3 *target);

    // Clears the push and the wall step.
    __forceinline void clearPush()
    {
        value_190 = 0;
        value_194 = 0;
        value_198 = 0;
        value_19c = 0;
        value_1ac.x = 0;
        value_1ac.y = 0;
        value_1ac.z = 0;
    }
};

// Moves the player in the air: the start point is the position (+0xca4) lifted by +0xcdc and moved by the speed
// (+0xcd4). Unless +0xb04, func_0008BF30 against +0x178 or +0x184 can end it (2). With any part of the model
// (+0x1e0) counted, the five model points are swept (func_00088620, radius from entry index_1168 + 2 of +0xc90), the
// step laid on the walls (func_00089950) and taken again when func_00088F30 finds more; a drop is swept down the same
// way, func_00088550 keeps the floors, and with any the step also lies on a floor under the fifth point. *result comes
// from func_0007F6F0 towards `target` (or the start point). func_00087200 against +0x178 / +0x184 giving 1 lands the
// player (func_0008EAA0 with no speed). Else a first wall flagged 0x20 within the angle limit (+0x2a0 +0xf8) of the
// heading is probed left and right (func_00018260, mask 0x20); the nearest face or edge becomes the wall plane
// (+0xea4, kept at +0xb70 and pointed to by +0xb6c) and the player is put against it (state 3) unless the old wall
// faces the same way and the new point is on the old wall's back. Last the matrix, +0x184 and the points are stored.
// Not matching: retail keeps 0 in ebp and the wall pointers and old count in esi, ours the other way round.
int Object_000A1C50::func_0008F070(int *result, Vector3 *target)
{
    int state = 0;
    Vector3 position;
    Vector3 origin;
    Vector3 to[5];
    Move_0007F110 move;
    unsigned int count = 0;

    func_001BAA00();
    func_001BAAA0(&position_ca4.x);
    func_001BAAA0(&value_1a0.x);
    func_001BAAA0(&value_1ac.x);
    func_001BB330(angle_cc0);
    func_001BB2E0(-angle_ac0);
    func_001BAA60(0.0f, value_cdc, speed_cd4);
    func_001BAB20(&origin, &model_2a8->centre);
    func_001BAA50();
    clearPush();
    position = origin;
    if (value_b04 == 0) {
        if (func_0008BF30(&position, &angle_cbc, &value_178) || func_0008BF30(&position, &angle_cbc, &value_184)) {
            return 2;
        }
    }
    if (model_1e0.count_04 > 0 || model_1e0.count_14 > 0 || model_1e0.count_0c > 0 || model_1e0.count_1c > 0) {
        func_001BAA00();
        func_001BAAA0(&position.x);
        func_001BB330(angle_cc0);
        func_001BB2E0(-angle_ac0);
        func_001BAA60(-model_2a8->centre.x, -model_2a8->centre.y, -model_2a8->centre.z);
        func_001BAB20(&to[0], &model_2a8->sweeps[0]);
        func_001BAB20(&to[1], &model_2a8->sweeps[1]);
        func_001BAB20(&to[2], &model_2a8->sweeps[2]);
        func_001BAB20(&to[3], &model_2a8->sweeps[3]);
        func_001BAB20(&to[4], &model_2a8->sweeps[4]);
        func_001BAA50();
        count = func_00088620(&points_13c[0], &to[0], 0, move.walls, 0, 0x1124,
                              *(float *)(table_c90 + (index_1168 + 2) * 0x98));
        count = func_00088620(&points_13c[1], &to[1], 0, move.walls, count, 0x1124,
                              *(float *)(table_c90 + (index_1168 + 2) * 0x98));
        count = func_00088620(&points_13c[2], &to[2], 0, move.walls, count, 0x1124,
                              *(float *)(table_c90 + (index_1168 + 2) * 0x98));
        count = func_00088620(&points_13c[3], &to[3], 0, move.walls, count, 0x1124,
                              *(float *)(table_c90 + (index_1168 + 2) * 0x98));
        count = func_00088620(&points_13c[4], &to[4], 0, move.walls, count, 0x1124,
                              *(float *)(table_c90 + (index_1168 + 2) * 0x98));
        if (count > 0) {
            Vector3 step;
            Vector3 up;
            Vector3 low[5];
            Vector3 high[5];
            Vector3 moved[5];
            Move_0007F110 floors;
            unsigned int before;
            func_00089950(&step, &move, count, 0);
            func_0014C300(&moved[0], &to[0], &step);
            func_0014C300(&moved[1], &to[1], &step);
            func_0014C300(&moved[2], &to[2], &step);
            func_0014C300(&moved[3], &to[3], &step);
            func_0014C300(&moved[4], &to[4], &step);
            func_0014C340(&position, &step);
            before = count;
            count = func_00088F30(moved, to, move.walls, count, 0x1124,
                                 *(float *)(table_c90 + (index_1168 + 2) * 0x98));
            if (count > before) {
                position = origin;
                func_00089950(&step, &move, count, 0);
                func_0014C340(&position, &step);
            }
            up.x = 0.0f;
            up.y = origin.y - position.y;
            up.z = 0.0f;
            if (up.y < 0.0f) {
                unsigned int found;
                func_0014C300(&low[0], &to[0], &step);
                func_0014C300(&low[1], &to[1], &step);
                func_0014C300(&low[2], &to[2], &step);
                func_0014C300(&low[3], &to[3], &step);
                func_0014C300(&low[4], &to[4], &step);
                func_0014C300(&high[0], &low[0], &up);
                func_0014C300(&high[1], &low[1], &up);
                func_0014C300(&high[2], &low[2], &up);
                func_0014C300(&high[3], &low[3], &up);
                func_0014C300(&high[4], &low[4], &up);
                found = func_00088620(&low[0], &high[0], 0, floors.walls, 0, 0x1124,
                                      *(float *)(table_c90 + (index_1168 + 2) * 0x98));
                found = func_00088620(&low[1], &high[1], 0, floors.walls, found, 0x1124,
                                      *(float *)(table_c90 + (index_1168 + 2) * 0x98));
                found = func_00088620(&low[2], &high[2], 0, floors.walls, found, 0x1124,
                                      *(float *)(table_c90 + (index_1168 + 2) * 0x98));
                found = func_00088620(&low[3], &high[3], 0, floors.walls, found, 0x1124,
                                      *(float *)(table_c90 + (index_1168 + 2) * 0x98));
                found = func_00088620(&low[4], &high[4], 0, floors.walls, found, 0x1124,
                                      *(float *)(table_c90 + (index_1168 + 2) * 0x98));
                found = func_00088550((Contact_00088550 *)floors.walls, found);
                if (found > 0) {
                    func_00089950(&step, &floors, found, 0);
                    floors.walls[found].plane.point.x = high[4].x;
                    floors.walls[found].kind = 0;
                    floors.walls[found].plane.point.y = high[4].y + *(float *)(table_c90 + (index_1168 + 2) * 0x98);
                    floors.walls[found].plane.normal.x = 0.0f;
                    floors.walls[found].plane.normal.y = -1.0f;
                    floors.walls[found].plane.normal.z = 0.0f;
                    floors.walls[found].plane.point.z = high[4].z;
                    floors.walls[found].plane.distance =
                        func_0014C800(&floors.walls[found].plane.point, &floors.walls[found].plane.normal);
                    floors.walls[found].plane.unknown_1c = 0;
                    floors.walls[found].depth = 0;
                    found++;
                    func_00089950(&step, &floors, found, 0);
                    func_0014C340(&position, &step);
                    position.y = origin.y;
                } else {
                    position.y = origin.y;
                }
            }
            if (target) {
                *result = func_0007F6F0(target, &position, -angle_ac0);
            } else {
                *result = func_0007F6F0(&origin, &position, -angle_ac0);
            }
        }
        state = func_00087200(&position, &angle_cbc, &value_178);
        if (state == 0) {
            state = func_00087200(&position, &angle_cbc, &value_184);
        }
        if (state == 1) {
            float speed;
            int landed;
            func_001BAA00();
            func_001BAAA0(&position.x);
            func_001BAB20(&position_ca4, 0);
            func_001BAB20(&points_13c[0], &model_2a8->points[0]);
            func_001BAB20(&points_13c[1], &model_2a8->points[1]);
            func_001BAB20(&points_13c[2], &model_2a8->points[2]);
            func_001BAB20(&points_13c[3], &model_2a8->points[3]);
            func_001BAB20(&points_13c[4], &model_2a8->points[4]);
            func_001BAA50();
            speed = speed_cd4;
            speed_cd4 = 0;
            landed = func_0008EAA0(result, 0);
            speed_cd4 = speed;
            return landed;
        }
    }
    if ((move.walls[0].flags & 0x20) && count > 0 && value_b04 == 0) {
        int heading = func_0007EFC0((Plane_0007F030 *)&move.walls[0].plane);
        int turn = func_0004A7F0(angle_cc0, heading);
        int limit = settings_2a0->limit;
        if (turn < limit && turn > -limit) {
            Hit_00018260 hit;
            Vector3 left;
            func_0014C7D0(move.walls[0].plane.point.x, move.walls[0].plane.point.z);
            func_001BAA00();
            func_001BAAA0(&position.x);
            func_001BB330(heading);
            func_001BB2E0(-angle_ac0);
            func_001BAAA0(&model_2a8->probe.x);
            func_001BAB20(&to[0], 0);
            left.x = *(float *)(table_c90 + (index_1168 + 2) * 0x98 + 4);
            left.y = 0;
            left.z = 0;
            func_001BAB20(&to[1], &left);
            left.x = -*(float *)(table_c90 + (index_1168 + 2) * 0x98 + 4);
            left.y = 0;
            left.z = 0;
            func_001BAB20(&to[2], &left);
            func_001BAA50();
            int found = 0;
            if (data_0022FCE8.func_00018260(&model_1e0, &to[0], &to[1], &hit, 0x20, -1)) {
                value_e00 = 0;
                found = 1;
            } else if (data_0022FCE8.func_00018260(&model_1e0, &to[0], &to[2], &hit, 0x20, -1)) {
                value_e00 = 1;
                found = 1;
            }
            if (found) {
                Vector3 point;
                Vector3 side;
                Vector3 foot;
                Vector3 back;
                Contact_000C4A90 *nearest;
                if (data_0022FCE8.func_000194B0((Hits_000C4C60 *)&hit, &nearest)) {
                    EdgeContact_0008F070 *edge = (EdgeContact_0008F070 *)nearest;
                    point = edge->point;
                    side = edge->normal;
                    attr_114c = edge->attr;
                    func_0014BD80((Plane_0007F030 *)&plane_ea4, &edge->start, &edge->corners[1], &edge->corners[2]);
                } else {
                    FaceContact_0008F070 *face = (FaceContact_0008F070 *)nearest;
                    point = face->point;
                    side = face->normal;
                    attr_114c = face->attr;
                    func_0014BD80((Plane_0007F030 *)&plane_ea4, &face->corners[0], &face->corners[1], &face->corners[2]);
                }
                side.y = 0;
                func_0014C410(&side, &side);
                back.x = side.x * *(float *)(table_c90 + (index_1168 + 2) * 0x98 + 8) + point.x;
                back.y = side.y * *(float *)(table_c90 + (index_1168 + 2) * 0x98 + 8) + point.y;
                back.z = side.z * *(float *)(table_c90 + (index_1168 + 2) * 0x98 + 8) + point.z;
                int behind = 0;
                if (wall_b6c && func_0014C800(&wall_b6c->normal, &plane_ea4.normal) > 0.0f) {
                    if (func_0014BD00(&foot, &point, (Plane_0007F030 *)wall_b6c) < 1.0f) {
                        behind = 1;
                    } else {
                        Vector3 offset;
                        offset.x = point.x - foot.x;
                        offset.y = point.y - foot.y;
                        offset.z = point.z - foot.z;
                        if (func_0014C800(&offset, &wall_b6c->normal) < 0.0f) {
                            behind = 1;
                        }
                    }
                }
                if (!behind) {
                    angle_cc0 = heading;
                    position = back;
                    angle_b68 = angle_ac0;
                    plane_b70 = plane_ea4;
                    wall_b6c = &plane_b70;
                    state = 3;
                }
            }
        }
    }
    value_178 = position;
    func_001BAA00();
    func_001BAAA0(&position.x);
    func_001BB330(angle_cc0);
    func_001BB2E0(-angle_ac0);
    func_001BAB20(&value_184, &data_0020DAA0);
    func_001BAA60(-model_2a8->centre.x, -model_2a8->centre.y, -model_2a8->centre.z);
    func_001BAB20(&position_ca4, 0);
    func_001BAB20(&points_13c[0], &model_2a8->sweeps[0]);
    func_001BAB20(&points_13c[1], &model_2a8->sweeps[1]);
    func_001BAB20(&points_13c[2], &model_2a8->sweeps[2]);
    func_001BAB20(&points_13c[3], &model_2a8->sweeps[3]);
    func_001BAB20(&points_13c[4], &model_2a8->sweeps[4]);
    func_001BAA50();
    value_b34 = 0;
    value_b38 = 0;
    return state;
}
