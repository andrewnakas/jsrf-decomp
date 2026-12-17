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

struct Triangle_0006F8C0 {
    Vector3 point;
    float distance;
    Vector3 normal;
    float unknown_1c;
};

// One wall a move touches (0x124 bytes): its plane and how deep the move went into it.
struct Wall_00082FB0 {
    Triangle_0006F8C0 plane;
    float depth;
    char unknown_24[0x100];
};

// The walls func_00088620 / func_00088F30 gather for a move (up to 20).
struct Move_0007F110 {
    Wall_00082FB0 walls[20];
};

struct Object_00016200 {
    void func_00017940(int key, int value, const Vector3 *position, float extra);
};

extern Object_00016200 data_0022FCE8;

// The player's model: a target point and, from +0x24, its five probe points.
struct Model_0008EAA0 {
    Vector3 target;
    char unknown_0c[0x18];
    Vector3 points[5];
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);
void func_001BB670(float angle);
void __fastcall func_0014C300(Vector3 *out, const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C340(Vector3 *vector, const Vector3 *offset);

// The player.
struct Object_000A1C50 {
    char unknown_000[8];
    int id;
    char unknown_00c[0x130];
    Vector3 points_13c[5];
    char unknown_178[0x18];
    float vec_190[4];
    char unknown_1a0[0xc];
    Vector3 value_1ac;
    char unknown_1b8[0x2c];
    unsigned int value_1e4;
    char unknown_1e8[4];
    unsigned int value_1ec;
    char unknown_1f0[4];
    unsigned int value_1f4;
    char unknown_1f8[4];
    unsigned int value_1fc;
    char unknown_200[0xa8];
    Model_0008EAA0 *model;
    char unknown_2ac[0x7cc];
    int value_a78;
    char unknown_a7c[0x10];
    int value_a8c;
    char unknown_a90[0x200];
    char *table_c90;
    char unknown_c94[0x10];
    Vector3 position_ca4;
    char unknown_cb0[0xc];
    int angle_cbc;
    int angle_cc0;
    int angle_cc4;
    char unknown_cc8[0xc];
    float speed_cd4;
    char unknown_cd8[0x124];
    float height_dfc;
    char unknown_e00[0x84];
    Plane_0007F030 plane_e84;
    char unknown_ea0[0x2c8];
    int index_1168;

    int func_0007F5B0(Vector3 *to, Vector3 *from);
    void func_000870B0(float *position, int *angles);
    unsigned int func_00088620(Vector3 *from, Vector3 *to, int argument, Wall_00082FB0 *walls, unsigned int count,
                               int mask, float radius);
    unsigned int func_00088F30(Vector3 *to, Vector3 *from, Wall_00082FB0 *walls, unsigned int count, int mask,
                               float radius);
    void func_00089950(Vector3 *out, Move_0007F110 *move, int kind, const Plane_0007F030 *plane);
    int func_0008B3E0(Vector3 *position, int *angles, Vector3 *target, Plane_0007F030 *plane);
    void func_0008BB60(Vector3 *position, int *angles);
    int func_0008EAA0(int *result, Vector3 *target);

    // Clears the push and the wall step.
    __forceinline void clearPush()
    {
        vec_190[0] = 0;
        vec_190[1] = 0;
        vec_190[2] = 0;
        vec_190[3] = 0;
        value_1ac.x = 0;
        value_1ac.y = 0;
        value_1ac.z = 0;
    }
};

// Moves the player off a rail: rebuilds the matrix from the position (+0xca4) and angles, and the start point from
// the speed (+0xcd4). When any of 0x1e4/0x1ec/0x1f4/0x1fc is set, func_0008B3E0 probes the ground (2: take its
// position and stop; 0: no face), the five model points are swept (func_00088620, entry index_1168 + 2 of the
// table at +0xc90 as the radius) and the step laid on the face (func_00089950) moves them and the position; if
// func_00088F30 then finds more contacts, the step is taken again from the start point. func_0007F5B0 gives
// *result towards `target` (or the start point). Bit 0x200 of +0xa78 runs func_0008BB60 instead of func_000870B0
// (state 1), then the matrix, position and five points are stored, and state 1 records the position for +0xa8c.
int Object_000A1C50::func_0008EAA0(int *result, Vector3 *target)
{
    Vector3 position;
    int angles[3];
    Vector3 origin;
    Vector3 step;
    Vector3 from[5];
    Vector3 probe;
    Vector3 extra;
    Vector3 to[5];
    Move_0007F110 move;
    Plane_0007F030 *plane;
    unsigned int count;
    unsigned int more;
    int state = 0;

    func_001BAA00();
    func_001BAAA0(&position_ca4.x);
    func_001BA9C0();
    func_001BB2E0(angle_cbc);
    func_001BB380(angle_cc4);
    func_001BB330(angle_cc0);
    func_001BAB20(&probe, &model->target);
    func_001BAA50();
    func_001BAAA0(vec_190);
    func_001BAAA0(&value_1ac.x);
    func_001BB2E0(angle_cbc);
    func_001BB380(angle_cc4);
    func_001BB330(angle_cc0);
    func_001BB670(speed_cd4);
    func_001BAB20(&origin, 0);
    func_001BAA50();
    clearPush();
    position = origin;
    angles[0] = angle_cbc;
    angles[1] = angle_cc0;
    angles[2] = angle_cc4;
    if (value_1e4 > 0 || value_1f4 > 0 || value_1ec > 0 || value_1fc > 0) {
        state = func_0008B3E0(&position, angles, &probe, &plane_e84);
        if (state) {
            if (state == 2) {
                position_ca4 = position;
                return state;
            }
            plane = &plane_e84;
        } else {
            plane = 0;
            state = 0;
        }
        func_001BAA00();
        func_001BAAA0(&position.x);
        func_001BB2E0(angles[0]);
        func_001BB380(angles[2]);
        func_001BB330(angles[1]);
        func_001BAB20(&from[0], &model->points[0]);
        func_001BAB20(&from[1], &model->points[1]);
        func_001BAB20(&from[2], &model->points[2]);
        func_001BAB20(&from[3], &model->points[3]);
        func_001BAB20(&from[4], &model->points[4]);
        func_001BAA50();
        count = func_00088620(&points_13c[0], &from[0], 0, move.walls, 0, 0x1124,
                              *(float *)(table_c90 + (index_1168 + 2) * 0x98));
        count = func_00088620(&points_13c[1], &from[1], 0, move.walls, count, 0x1124,
                              *(float *)(table_c90 + (index_1168 + 2) * 0x98));
        count = func_00088620(&points_13c[2], &from[2], 0, move.walls, count, 0x1124,
                              *(float *)(table_c90 + (index_1168 + 2) * 0x98));
        count = func_00088620(&points_13c[3], &from[3], 0, move.walls, count, 0x1124,
                              *(float *)(table_c90 + (index_1168 + 2) * 0x98));
        count = func_00088620(&points_13c[4], &from[4], 0, move.walls, count, 0x1124,
                              *(float *)(table_c90 + (index_1168 + 2) * 0x98));
        if (count > 0) {
            func_00089950(&step, &move, count, plane);
            func_0014C300(&to[0], &from[0], &step);
            func_0014C300(&to[1], &from[1], &step);
            func_0014C300(&to[2], &from[2], &step);
            func_0014C300(&to[3], &from[3], &step);
            func_0014C300(&to[4], &from[4], &step);
            func_0014C340(&position, &step);
            more = func_00088F30(to, from, move.walls, count, 0x1124,
                                 *(float *)(table_c90 + (index_1168 + 2) * 0x98));
            if (more > count) {
                position = origin;
                func_00089950(&extra, &move, more, plane);
                func_0014C340(&position, &extra);
            }
            if (target) {
                *result = func_0007F5B0(target, &position);
            } else {
                *result = func_0007F5B0(&origin, &position);
            }
        }
    }
    if (value_a78 & 0x200) {
        func_0008BB60(&position, angles);
        state = 0;
    } else if (state == 1) {
        func_000870B0(&position.x, angles);
    }
    angle_cbc = angles[0];
    angle_cc0 = angles[1];
    angle_cc4 = angles[2];
    func_001BAA00();
    func_001BAAA0(&position.x);
    func_001BB2E0(angle_cbc);
    func_001BB380(angle_cc4);
    func_001BB330(angle_cc0);
    func_001BAB20(&position_ca4, 0);
    func_001BAB20(&points_13c[0], &model->points[0]);
    func_001BAB20(&points_13c[1], &model->points[1]);
    func_001BAB20(&points_13c[2], &model->points[2]);
    func_001BAB20(&points_13c[3], &model->points[3]);
    func_001BAB20(&points_13c[4], &model->points[4]);
    func_001BAA50();
    height_dfc = position_ca4.y;
    if (state == 1) {
        data_0022FCE8.func_00017940(value_a8c, id, &position_ca4, (float)*(int *)(table_c90 + 4));
    }
    return state;
}
