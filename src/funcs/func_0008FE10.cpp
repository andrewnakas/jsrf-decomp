struct Vector3 {
    float x;
    float y;
    float z;
};

// A point of a rail path as func_0007EF10 reads it.
struct Point_0007EF10 {
    Vector3 unknown_00;
    Vector3 position;
};

// An entry of the hash table at +0x890 of data_0022FCE8: its rail paths (+0x4, picked by +0xc) and their point
// count (+0x28), active while +0x34 is set.
struct Entry_000179B0 {
    int unknown_00;
    Point_0007EF10 *paths[2];
    int path;
    char unknown_10[0x18];
    int count;
    char unknown_2c[8];
    int active;
};

struct Object_00016200 {
    Entry_000179B0 *func_000179B0(int key);
    void func_000179E0(int key, int id, int index, float fraction, float speed, int reverse);
};

extern Object_00016200 data_0022FCE8;

// The rail the player is on when +0xaec is set (+0xb5c).
struct Rail_0008FE10 {
    Point_0007EF10 *points;
    int count;
};

// The player's settings at 0xc90 (an int at 4).
struct Settings_0008FE10 {
    int unknown_00;
    int value_04;
};

// The table at 0x2a8: five points from 0xcc.
struct Table_0008FE10 {
    char unknown_000[0xcc];
    Vector3 points[5];
};

struct Object_0007EF60 {
    int func_0007EF60(const Vector3 *vector);
};

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);
float func_0014C7F0(float value);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);

struct Object_000A1C50 {
    char unknown_000[8];
    int id;
    char unknown_00c[0x130];
    Vector3 points_13c[5];
    char unknown_178[0x18];
    int value_190;
    int value_194;
    int value_198;
    int value_19c;
    char unknown_1a0[0xc];
    Vector3 value_1ac;
    char unknown_1b8[0xf0];
    Table_0008FE10 *table_2a8;
    char unknown_2ac[0x840];
    int onRail_aec;
    int key_af0;
    int index_af4;
    float fraction_af8;
    int reverse_afc;
    char unknown_b00[0x18];
    int value_b18;
    Vector3 point_b1c;
    Vector3 direction_b28;
    char unknown_b34[0x28];
    Rail_0008FE10 *rail_b5c;
    char unknown_b60[0x130];
    Settings_0008FE10 *settings_c90;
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
    char unknown_e00[4];
    int value_e04;
    int value_e08;
    char unknown_e0c[0x314];
    int value_1120;

    void func_0007EDC0(Vector3 *out, int path, int index, int count);
    void func_0007EF10(Vector3 *out, Point_0007EF10 *points, int index, int count);
    int func_0007EF80(const Vector3 *vector);
    void func_00084E80(Vector3 *position, Vector3 *dir, int a, int b, int c, float d, int e);
    int func_0008C360(Vector3 *from, Vector3 *to, int *angles);
    int func_0008EAA0(int *result, Vector3 *target);
    int func_0008FE10(int *result);
};

// Moves the player along its rail by its speed (+0xcd4): the rail is +0xb5c or the entry of data_0022FCE8 under
// +0xaf0; the segment index +0xaf4 and fraction +0xaf8 advance forwards or (with +0xafc) backwards, the position,
// direction (+0xb28) and the side point (+0xb1c) follow, and running off either end ends the ride. On the rail the
// state is recorded (func_000179E0) and the player's matrix and its five points are rebuilt; off it func_0008C360
// gets a chance, else func_0008EAA0 decides.
int Object_000A1C50::func_0008FE10(int *result)
{
    Vector3 position;
    Vector3 origin;
    Vector3 up;
    Point_0007EF10 *points;
    int count;
    int state = 2;

    func_001BAA00();
    func_001BAAA0(&position_ca4.x);
    func_001BAAA0(&value_1ac.x);
    func_001BB2E0(angle_cbc);
    func_001BB380(angle_cc4);
    func_001BB330(angle_cc0);
    func_001BAB20(&origin, 0);
    func_001BAA50();
    value_190 = 0;
    value_194 = 0;
    value_198 = 0;
    value_19c = 0;
    value_1ac.x = 0;
    value_1ac.y = 0;
    value_1ac.z = 0;
    if (onRail_aec) {
        points = rail_b5c->points;
        count = rail_b5c->count;
    } else {
        Entry_000179B0 *entry = data_0022FCE8.func_000179B0(key_af0);
        if (entry && entry->active) {
            points = entry->paths[entry->path];
            count = entry->count;
        } else {
            points = 0;
            state = 0;
        }
    }
    position = origin;
    if (points) {
        int index;
        float length;
        float rest;
        int previous;
        Vector3 p[2];
        Vector3 q[2];
        if (reverse_afc) {
            index = index_af4;
            if (index > 0) {
                func_0007EDC0(&p[0], (int)points, index - 1, count);
                func_0007EDC0(&p[1], (int)points, index, count);
                length = func_0014C530(&p[0], &p[1]);
                rest = (1.0f - fraction_af8) * length + speed_cd4;
                previous = index - 1;
                do {
                    if (rest > length) {
                        rest -= length;
                        index--;
                        previous--;
                        func_0007EDC0(&p[0], (int)points, previous, count);
                        func_0007EDC0(&p[1], (int)points, index, count);
                        length = func_0014C530(&p[0], &p[1]);
                    } else if (rest < 0.0f) {
                        index++;
                        previous++;
                        func_0007EDC0(&p[0], (int)points, previous, count);
                        func_0007EDC0(&p[1], (int)points, index, count);
                        length = func_0014C530(&p[0], &p[1]);
                        rest += length;
                    }
                    if (length > 0.0f) {
                        fraction_af8 = 1.0f - rest / length;
                    } else {
                        fraction_af8 = 1.0f;
                    }
                    index_af4 = index;
                    func_0007EDC0(&p[0], (int)points, previous, count);
                    func_0007EDC0(&p[1], (int)points, index, count);
                    position.x = (p[1].x - p[0].x) * fraction_af8 + p[0].x;
                    position.y = (p[1].y - p[0].y) * fraction_af8 + p[0].y;
                    position.z = (p[1].z - p[0].z) * fraction_af8 + p[0].z;
                    direction_b28.x = p[0].x - p[1].x;
                    direction_b28.y = p[0].y - p[1].y;
                    direction_b28.z = p[0].z - p[1].z;
                    func_0007EF10(&q[0], points, previous, count);
                    func_0007EF10(&q[1], points, index, count);
                    point_b1c.x = (q[1].x - q[0].x) * fraction_af8 + q[0].x;
                    point_b1c.y = (q[1].y - q[0].y) * fraction_af8 + q[0].y;
                    point_b1c.z = (q[1].z - q[0].z) * fraction_af8 + q[0].z;
                    func_00084E80(&position, &direction_b28, (int)points, count, index, fraction_af8, 1);
                    value_1120 = func_0007EF80(&direction_b28);
                } while (rest > length || rest < 0.0f);
                if (index <= 0 || index >= count) {
                    state = 0;
                }
            }
        } else {
            index = index_af4;
            if (index < count) {
                func_0007EDC0(&p[0], (int)points, index - 1, count);
                func_0007EDC0(&p[1], (int)points, index, count);
                length = func_0014C530(&p[0], &p[1]);
                rest = length * fraction_af8 + speed_cd4;
                previous = index - 1;
                do {
                    if (rest > length) {
                        rest -= length;
                        index++;
                        previous++;
                        func_0007EDC0(&p[0], (int)points, previous, count);
                        func_0007EDC0(&p[1], (int)points, index, count);
                        length = func_0014C530(&p[0], &p[1]);
                    } else if (rest < 0.0f) {
                        index--;
                        previous--;
                        func_0007EDC0(&p[0], (int)points, previous, count);
                        func_0007EDC0(&p[1], (int)points, index, count);
                        length = func_0014C530(&p[0], &p[1]);
                        rest += length;
                    }
                    if (length > 0.0f) {
                        fraction_af8 = rest / length;
                    } else {
                        fraction_af8 = 0.0f;
                    }
                    index_af4 = index;
                    func_0007EDC0(&p[0], (int)points, previous, count);
                    func_0007EDC0(&p[1], (int)points, index, count);
                    float dx = p[1].x - p[0].x;
                    position.x = dx * fraction_af8 + p[0].x;
                    float dy = p[1].y - p[0].y;
                    position.y = dy * fraction_af8 + p[0].y;
                    float dz = p[1].z - p[0].z;
                    position.z = dz * fraction_af8 + p[0].z;
                    direction_b28.x = dx;
                    direction_b28.y = dy;
                    direction_b28.z = dz;
                    func_0007EF10(&q[0], points, previous, count);
                    func_0007EF10(&q[1], points, index, count);
                    point_b1c.x = (q[1].x - q[0].x) * fraction_af8 + q[0].x;
                    point_b1c.y = (q[1].y - q[0].y) * fraction_af8 + q[0].y;
                    point_b1c.z = (q[1].z - q[0].z) * fraction_af8 + q[0].z;
                    func_00084E80(&position, &direction_b28, (int)points, count, index, fraction_af8, 0);
                    value_1120 = func_0007EF80(&direction_b28);
                } while (rest > length || rest < 0.0f);
                if (index <= 0 || index >= count) {
                    state = 0;
                }
            }
        }
    }
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    func_0014C410(&direction_b28, &direction_b28);
    float slope = func_0014C800(&direction_b28, &up);
    int blocked = 0;
    if (state == 2) {
        if (!onRail_aec) {
            data_0022FCE8.func_000179E0(key_af0, id, index_af4, fraction_af8, (float)settings_c90->value_04,
                                        reverse_afc);
        }
        if (func_0014C7F0(slope) > 0.9f || point_b1c.y < 0.0f) {
            value_e04 = 1;
            if (slope > 0.0f) {
                value_b18 = 1;
            } else {
                value_b18 = 0;
            }
            value_e08 = ((Object_0007EF60 *)this)->func_0007EF60(&point_b1c);
        } else {
            value_e04 = 0;
        }
    } else if (!func_0008C360(&origin, &position, &angle_cbc)) {
        blocked = 1;
    }
    if (!blocked) {
        func_001BAA00();
        func_001BAAA0(&position.x);
        func_001BB2E0(angle_cbc);
        func_001BB380(angle_cc4);
        func_001BB330(angle_cc0);
        func_001BAB20(&position_ca4, 0);
        func_001BAB20(&points_13c[0], &table_2a8->points[0]);
        func_001BAB20(&points_13c[1], &table_2a8->points[1]);
        func_001BAB20(&points_13c[2], &table_2a8->points[2]);
        func_001BAB20(&points_13c[3], &table_2a8->points[3]);
        func_001BAB20(&points_13c[4], &table_2a8->points[4]);
        func_001BAA50();
        height_dfc = position_ca4.y;
        return 2;
    }
    return func_0008EAA0(result, &position);
}
