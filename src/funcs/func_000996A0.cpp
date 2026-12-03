struct Vector3 {
    float x;
    float y;
    float z;
};

struct Pose_00215D1C {
    int first;
    int second;
};

struct Stats_000996A0 {
    char unknown_00[0x5c];
    float jumpHeight;
    unsigned int jumpFrames;
    char unknown_64[0x14];
    float riseRatio;
    char unknown_7c[0x1c];
    float minTrickSpeed;
};

int func_0004A7F0(int first, int second);
float __fastcall func_0014C620(int angle);
float __fastcall func_0014C640(int angle);
int func_0014C7D0(float x, float z);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
float func_0014C820(float value);
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);

extern Pose_00215D1C data_00215D1C[];
extern unsigned int data_00215D44;

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0x11c];
    int value_11c;
    char unknown_120[0x58];
    Vector3 vec_178;
    Vector3 vec_184;
    Vector3 vec_190;
    int unknown_19c;
    Vector3 vec_1a0;
    char unknown_1ac[0x860];
    int value_a0c;
    char unknown_a10[0x58];
    Pose_00215D1C *pose;
    int value_a6c;
    char unknown_a70[0x2c];
    int value_a9c;
    int unknown_aa0;
    int ground;
    char unknown_aa8[8];
    int trickMotion;
    float value_ab4;
    int unknown_ab8;
    float value_abc;
    char unknown_ac0[0x1c];
    int value_adc;
    int value_ae0;
    int value_ae4;
    int value_ae8;
    char unknown_aec[0xd4];
    float value_bc0;
    Vector3 velocity;
    int value_bd0;
    int value_bd4;
    int value_bd8;
    char unknown_bdc[0xb4];
    Stats_000996A0 *stats;
    char unknown_c94[0x10];
    Vector3 position;
    char unknown_cb0[0xc];
    int angleX;
    int angleY;
    int angleZ;
    char unknown_cc8[0xc];
    float speed;
    int unknown_cd8;
    float jumpVelY;
    char unknown_ce0[0x170];
    int value_e50;
    int unknown_e54;
    int phase;
    char unknown_e5c[0x38];
    Vector3 wallNormal;
    char unknown_ea0[0x24];
    int value_ec4;
    char unknown_ec8[0x18c];
    unsigned int value_1054;
    int value_1058;
    char unknown_105c[0x4c];
    int trickCount;
    float maxSpeed;
    char unknown_10b0[8];
    int value_10b8;
    int unknown_10bc;
    int value_10c0;
    char unknown_10c4[0xc];
    int value_10d0;
    char unknown_10d4[0x54];
    int value_1128;
    char unknown_112c[0x34];
    int value_1160;
    int value_1164;

    unsigned int func_0007F9B0(unsigned int range);
    void func_00099E20(float total, int steps, unsigned int count);
    void func_0009C0C0(int index);
    void func_0009C130(int kind);
    int func_000A04F0();
    void func_000A1F50();
    void func_000996A0();
};

// Launches the player into a wall/ramp jump (phase 6 unless 9): initializes vertical arc via func_00099E20,
// transforms forward speed by current Euler angles, selects a trick or default jump motion (0x6a), projects
// horizontal velocity and tangent direction relative to the wall normal, resets landing pose and combo timers.
void Object_000A1C50::func_000996A0()
{
    if (phase != 9) {
        phase = 6;
    }
    func_00099E20(stats->jumpHeight, (int)((float)stats->jumpFrames * stats->riseRatio),
        (int)((float)stats->jumpFrames * (1.0f - stats->riseRatio)));
    value_abc *= 0.6f;
    value_bc0 = value_abc * 30.0f;

    Vector3 in, out;
    func_001BAA00();
    func_001BB2E0(angleX);
    func_001BB380(angleZ);
    func_001BB330(angleY);
    in.x = 0.0f;
    in.y = 0.0f;
    in.z = speed;
    func_001BAC00(&out, &in);
    func_001BAA50();

    jumpVelY = out.y * 1.2f;
    if (jumpVelY > 3.0092592f) {
        jumpVelY = 3.0092592f;
    }

    value_ec4 = 0;
    value_adc = 0;
    value_ae0 = 0;
    value_ae4 = 0;
    value_ae8 = 0;
    if (jumpVelY < value_bc0) {
        jumpVelY = value_bc0;
        trickMotion = 0x6a;
    } else if (jumpVelY < stats->minTrickSpeed) {
        trickMotion = 0x6a;
    } else {
        value_ec4 = 1;
        trickMotion = func_000A04F0();
        value_ae4 = 0x2d;
        value_ae8 = 0x44;
        func_0009C0C0(trickMotion);
        func_0009C130(1);
        trickCount++;
        value_adc = 1;
        if (maxSpeed < speed) {
            maxSpeed = speed;
        }
    }

    value_11c = trickMotion;
    velocity.x = out.x;
    velocity.y = 0.0f;
    velocity.z = out.z;
    value_1160 = angleY;
    value_1164 = value_1128 - func_0004A7F0(value_1128, angleY + 0x8000);
    speed = func_0014C820(velocity.x * velocity.x + velocity.z * velocity.z);

    int wallAngle = func_0014C7D0(wallNormal.x, wallNormal.z);
    int dirAngle = wallAngle + 0x4000;
    Vector3 dir;
    dir.x = func_0014C620(dirAngle);
    dir.y = 0.0f;
    dir.z = func_0014C640(dirAngle);
    if (func_0014C800(&dir, &velocity) > 0.0f) {
        value_bd0 = dirAngle;
    } else {
        value_bd0 = wallAngle - 0x4000;
    }

    value_ab4 = position.y;
    vec_1a0 = vec_190;
    vec_178 = position;
    vec_184 = position;
    value_a9c = 1;
    vec_1a0.y = 0.0f;
    value_bd4 = 0;
    value_bd8 = 0;
    func_000A1F50();
    value_a0c = 0;
    value_e50 = 6;
    pose = &data_00215D1C[func_0007F9B0(data_00215D44 << 8) >> 8];
    value_a6c = 0;
    ground = 0;
    if (value_1054 > 0) {
        value_1058++;
    }
    value_10b8 = 0;
    value_10c0 = 0;
    value_10d0 = 0;
    value_1054 = 30;
}
