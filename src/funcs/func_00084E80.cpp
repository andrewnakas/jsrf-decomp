struct Vector3 {
    float x;
    float y;
    float z;
};

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB380(int angle);
void func_001BB5E0();
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *from, const Vector3 *to);
int func_0014C7D0(float x, float z);
float func_0014C820(float value);

static __forceinline void CalcAngles_00084E80(const Vector3 &v, int &rx, int &rz)
{
    rx = -func_0014C7D0(-v.z, v.y);
    rz = func_0014C7D0(-v.x, func_0014C820(v.y * v.y + v.z * v.z));
}

struct Object_000A1C50 {
    char unknown_000[0x9ec];
    float value_9ec;
    float value_9f0;
    Vector3 offset_9f4;
    char unknown_a00[0x11c];
    Vector3 normal_b1c;
    char unknown_b28[0x194];
    int angle_cbc;
    int angle_cc0;
    int angle_cc4;
    int angle_cc8;
    int angle_ccc;
    int angle_cd0;

    void func_000A0580();
    int func_000827B0(Vector3 *a, Vector3 *b, int c, int d);
    void func_000828F0(Vector3 *out, int a, int b, int *c, float *d, int e, float f);
    void func_00082CA0(Vector3 *out, Vector3 *a, int b, int c, int d, float e, int f, float g);
    void func_00084E80(Vector3 *position, Vector3 *dir, int a, int b, int c, float d, int e);
};

// Computes the player's motion-aligned Euler angles (+0xcbc..+0xcd0) and interpolated displacement (+0x9f4) from the
// motion range (func_000A0580), surface normal (+0xb1c), and two path sample points (func_000828F0 / func_00082CA0).
void Object_000A1C50::func_00084E80(Vector3 *position, Vector3 *dir, int a, int b, int c, float d, int e)
{
    func_000A0580();
    func_001BAA00();
    int yaw = func_000827B0(dir, &normal_b1c, 0, 1);
    func_001BB5E0();
    Vector3 localNormal;
    func_001BAC00(&localNormal, &normal_b1c);
    int roll = func_0014C7D0(-localNormal.x, localNormal.y);
    func_001BAA50();

    Vector3 start;
    func_000828F0(&start, a, b, &c, &d, e, value_9ec);
    Vector3 end;
    func_00082CA0(&end, &start, a, b, c, d, e, value_9f0);

    Vector3 up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Vector3 forward;
    func_0014C4C0(&forward, &start, &end);

    func_001BAA00();
    func_000827B0(&forward, &normal_b1c, yaw, 0);
    func_001BB380(roll);
    Vector3 localUp;
    func_001BAC00(&localUp, &up);
    CalcAngles_00084E80(localUp, angle_cbc, angle_cc4);
    func_001BAA50();

    func_001BAA00();
    func_001BB2E0(angle_cbc);
    func_001BB380(angle_cc4);
    func_001BB5E0();
    Vector3 localForward;
    func_001BAC00(&localForward, &forward);
    angle_cc0 = func_0014C7D0(localForward.x, localForward.z);
    func_001BAA50();

    float t = value_9ec / value_9f0;
    angle_cc8 = angle_cbc;
    angle_ccc = angle_cc0;
    angle_cd0 = angle_cc4;
    offset_9f4.x = (end.x - start.x) * t + start.x - position->x;
    offset_9f4.y = (end.y - start.y) * t + start.y - position->y;
    offset_9f4.z = (end.z - start.z) * t + start.z - position->z;
}
