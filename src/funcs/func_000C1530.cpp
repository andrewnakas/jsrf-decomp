struct Vector3 {
    float x;
    float y;
    float z;
};

struct Angles_000C1300 {
    int x;
    int y;
    int z;
};

struct Object_00157F10 {
    void func_000C1530(Vector3 *vector, Angles_000C1300 *angles, int flag);
};

extern Vector3 data_00215DDC;

int func_0014C7D0(float x, float z);
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);

// Rotates data_00215DDC by angles to find its yaw, compares it against the yaw of vector, and sets angles->y
// +/- 0x4000 (sign chosen by flag and the shortest-arc side), or adds +/- 0x4000 to angles->y if either vector
// has zero horizontal projection.
void Object_00157F10::func_000C1530(Vector3 *vector, Angles_000C1300 *angles, int flag)
{
    int degenerate = 0;
    int turn = flag ? 0x4000 : -0x4000;
    Vector3 forward;
    int yaw;

    func_001BAA00();
    func_001BB330(angles->y);
    func_001BB2E0(-angles->x);
    func_001BB380(angles->z);
    func_001BAC00(&forward, &data_00215DDC);
    func_001BAA50();

    if (forward.z == 0.0f && forward.x == 0.0f) {
        degenerate = 1;
    } else {
        yaw = func_0014C7D0(forward.x, forward.z);
    }

    if (vector->z == 0.0f && vector->x == 0.0f) {
        angles->y += turn;
        return;
    }

    int target = func_0014C7D0(vector->x, vector->z);
    if (degenerate) {
        angles->y += turn;
        return;
    }

    if ((short)(yaw - target) >= 0) {
        angles->y = target + turn;
    } else {
        angles->y = target - turn;
    }
}
