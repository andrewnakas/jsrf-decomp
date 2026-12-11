struct Vector3 {
    float x;
    float y;
    float z;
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

struct Model_00018260;
struct Hit_00018260 {
    int count0;
    void *list0;
    int count1;
    void *list1;
};

struct Object_00016200 {
    int func_00018260(Model_00018260 *model, Vector3 *from, Vector3 *to, Hit_00018260 *hit, int mask, int flags);
};

extern Object_00016200 data_0022FCE8;
extern float data_001C43D0;

// The player's model: eight points (the last five are its probe points).
struct Model_0008BB60 {
    Vector3 points[8];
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

// The player.
struct Object_000A1C50 {
    char unknown_000[0x13c];
    Vector3 points_13c[5];
    char unknown_178[0x68];
    int shape;
    char unknown_1e4[0xc4];
    Model_0008BB60 *model;
    char unknown_2ac[0x7d0];
    int value_a7c;
    char unknown_a80[4];
    int value_a84;
    char unknown_a88[0x38];
    int value_ac0;
    char unknown_ac4[0x1cc];
    char *table_c90;
    char unknown_c94[0x40];
    float speed_cd4;
    char unknown_cd8[0x448];
    int value_1120;
    char unknown_1124[0x44];
    int index_1168;

    unsigned int func_00088620(Vector3 *from, Vector3 *to, int argument, Wall_00082FB0 *walls, unsigned int count,
                               int mask, float radius);
    void func_0008BB60(Vector3 *position, int *angles);
};

// Looks for a free place around the player at `position`/`angles`: the five probe points are placed there, then for
// up to eight headings (0, then +-0x2000 steps alternating) the model is turned, lowered by the level height (table
// +0xc90, entry index_1168 + 2; raised when the speed at 0xcd4 is below data_001C43D0), and taken when no ray
// between its second and third points hits (func_00018260, mask 0x200) and its probe points touch no wall
// (func_00088620): the position becomes the model's first point, 0x1120/0xa7c/0xa84/0xac0 and angles x and z clear.
void Object_000A1C50::func_0008BB60(Vector3 *position, int *angles)
{
    Vector3 points[8];
    Hit_00018260 hits;
    Wall_00082FB0 walls[20];
    unsigned int count;
    int angle;
    int i;
    int found;

    func_001BAA00();
    func_001BAAA0(&position->x);
    func_001BB2E0(angles[0]);
    func_001BB380(angles[2]);
    func_001BB330(angles[1]);
    func_001BAB20(&points_13c[0], &model->points[3]);
    func_001BAB20(&points_13c[1], &model->points[4]);
    func_001BAB20(&points_13c[2], &model->points[5]);
    func_001BAB20(&points_13c[3], &model->points[6]);
    func_001BAB20(&points_13c[4], &model->points[7]);
    found = 0;
    for (i = 0; i < 8; i++) {
        if (found) {
            break;
        }
        func_001BA9C0();
        if (i == 0) {
            angle = 0;
        } else if (i & 1) {
            angle = ((i - 1) / 2 + 1) << 13;
        } else {
            angle = -0x2000 - (((i - 1) / 2) << 13);
        }
        func_001BB330(angle);
        if (speed_cd4 < data_001C43D0) {
            func_001BB670(-*(float *)(table_c90 + (index_1168 + 2) * 0x98));
        } else {
            func_001BB670(*(float *)(table_c90 + (index_1168 + 2) * 0x98));
        }
        func_001BAB20(&points[0], &model->points[0]);
        func_001BAB20(&points[1], &model->points[1]);
        func_001BAB20(&points[2], &model->points[2]);
        func_001BAB20(&points[3], &model->points[3]);
        func_001BAB20(&points[4], &model->points[4]);
        func_001BAB20(&points[5], &model->points[5]);
        func_001BAB20(&points[6], &model->points[6]);
        func_001BAB20(&points[7], &model->points[7]);
        if (!data_0022FCE8.func_00018260((Model_00018260 *)&shape, &points[1], &points[2], &hits, 0x200, -1)) {
            func_001BAA00();
            func_001BAAA0(&points[0].x);
            func_001BB2E0(angles[0]);
            func_001BB380(angles[2]);
            func_001BB330(angles[1]);
            count = func_00088620(&points_13c[0], &points[3], 0, walls, 0, 0x1124,
                                  *(float *)(table_c90 + (index_1168 + 2) * 0x98));
            count = func_00088620(&points_13c[1], &points[4], 0, walls, count, 0x1124,
                                  *(float *)(table_c90 + (index_1168 + 2) * 0x98));
            count = func_00088620(&points_13c[2], &points[5], 0, walls, count, 0x1124,
                                  *(float *)(table_c90 + (index_1168 + 2) * 0x98));
            count = func_00088620(&points_13c[3], &points[6], 0, walls, count, 0x1124,
                                  *(float *)(table_c90 + (index_1168 + 2) * 0x98));
            count = func_00088620(&points_13c[4], &points[7], 0, walls, count, 0x1124,
                                  *(float *)(table_c90 + (index_1168 + 2) * 0x98));
            func_001BAA50();
            if (count == 0) {
                *position = points[0];
                value_1120 = 0;
                value_a7c = 0;
                value_a84 = 0;
                value_ac0 = 0;
                found = 1;
                angles[0] = 0;
                angles[2] = 0;
            }
        }
        func_001BAA50();
    }
    func_001BAA50();
}
