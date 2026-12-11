struct Vector3 {
    float x;
    float y;
    float z;
};

struct Matrix_001BA950 {
    float m[16];
};

struct View_00050860 {
    Vector3 eye;
    Vector3 target;
    int unknown_18;
    int fov;
    char unknown_20[0x20];
};

struct Path_00050860 {
    int unknown_00;
    unsigned int count;
};

void func_0005DC90(const View_00050860 *view, Path_00050860 *path, float time, View_00050860 *out);
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BA8F0(Matrix_001BA950 *matrix);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_00066980 {
    float func_00066950();
};

extern Object_00066980 data_00251F28;

struct Camera_0006D4C0 {
    char unknown_000[0x44];
    Vector3 eye_44;
    Vector3 eye_50;
    Vector3 target_5c;
    Vector3 target_68;
    int fov_74;
    int fov_78;
    int roll_7c;
    int roll_80;
    char unknown_084[0x160];
    Vector3 eye_1e4;
    Vector3 target_1f0;
    int roll_1fc;
    char unknown_200[0xc];
    Vector3 eye_20c;
    Vector3 target_218;
    int roll_224;
    char unknown_228[4];
    int fov_22c;
};

struct Object_0006CEE0 {
    char unknown_000[0x80];
    Path_00050860 *paths[4];
    View_00050860 *views[4];
    Vector3 from;
    Vector3 to;
    float time;
    char unknown_0bc[8];
    int first;
    char unknown_0c8[0x10];
    Matrix_001BA950 matrices[2];
    int rollMode;

    void func_0006D4C0(int index);
};

// Samples the dialogue camera path at the current time (func_0005DC90), transforms the eye and target through the
// matrices at +0xd8/+0x118 into camera object 0x4c, applies the roll angle mode (+0x158), and advances time.
void Object_0006CEE0::func_0006D4C0(int index)
{
    float rollDeg = 0.0f;
    Camera_0006D4C0 *camera = (Camera_0006D4C0 *)data_0022FCE0->func_000128C0(0x4c);
    func_001BA9C0();
    int slot;
    if (first <= 1) {
        slot = index + first * 2;
    } else if (first >= 3) {
        slot = index + (first - 3) * 2;
    } else {
        slot = index;
    }
    View_00050860 view;
    func_0005DC90(views[slot], paths[slot], time, &view);
    Vector3 pos;
    pos.x = view.eye.x + from.x;
    pos.y = view.eye.y;
    if (first <= 1 || first >= 3) {
        pos.y = view.eye.y + from.y;
    }
    pos.z = view.eye.z + from.z;
    func_001BA8F0(&matrices[index]);
    func_001BAB20(&pos, &pos);
    camera->eye_20c = pos;
    camera->eye_1e4 = pos;
    camera->eye_44 = pos;
    camera->eye_50 = pos;

    pos.y = 0.0f;
    pos.x = to.x;
    if (first <= 1 || first >= 3) {
        pos.y = to.y;
    }
    pos.z = to.z;
    func_001BA8F0(&matrices[1]);
    func_001BAB20(&pos, &pos);
    camera->target_218 = pos;
    camera->target_1f0 = pos;
    camera->target_5c = pos;
    camera->target_68 = pos;
    func_001BAA50();

    switch (rollMode) {
    case 1:
        rollDeg = 30.0f;
        break;
    case 2:
        rollDeg = -30.0f;
        break;
    case 3:
        rollDeg = 30.0f;
        if (data_00251F28.func_00066950() < 0.5f) {
            rollDeg = -30.0f;
        }
        break;
    }
    int roll = (int)(rollDeg * 182.04445f);
    camera->roll_224 = roll;
    camera->roll_1fc = roll;
    camera->roll_7c = roll;
    camera->roll_80 = roll;

    time += 1.0f;
    float limit = (float)paths[slot]->count - 1.0f;
    if (time > limit) {
        time = limit;
    }
    camera->fov_22c = view.fov;
    camera->fov_74 = view.fov;
    camera->fov_78 = view.fov;
}
