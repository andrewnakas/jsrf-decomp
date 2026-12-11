#define ABS(x) ((x) < 0 ? -(x) : (x))

struct Vector3 {
    float x;
    float y;
    float z;
};

int func_0004A7F0(int first, int second);
void __fastcall func_0014C3B0(Vector3 *out, const Vector3 *a, const Vector3 *b);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);
int func_0014C7D0(float x, float z);
float func_0014C820(float value);
void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);
void func_001BB460();

extern Vector3 data_00215430;

struct Node {
    Node *func_00011BD0();
};

struct Object_000A1C50 {
    char unknown_0000[0xca4];
    Vector3 position;
    char unknown_0cb0[0x4a0];
    int yaw;
    int pitch;
    int unknown_1158;
    int heading;
};

struct Object_000A4D80 {
    char unknown_000[0xf8];
    int yaw;
    int pitch;
    int turnFrom;
    int turnTo;
    float distanceFrom;
    float distanceTo;
    float time;
    char unknown_114[0xf8];
    Vector3 eye;

    void func_000A4100();
};

// Handler in table data_00215550: evaluates two candidate camera targets offset by +/-0x3555 around the player's
// heading, computes the orbital plane and turn arc for each from the current eye, and picks the shorter turn.
void Object_000A4D80::func_000A4100()
{
    Object_000A1C50 *player = (Object_000A1C50 *)((Node *)this)->func_00011BD0();
    Vector3 posA;
    Vector3 posB;
    func_001BAA00();
    func_001BAAA0(&player->position.x);
    func_001BB2E0(player->yaw);
    func_001BB380(player->pitch);
    func_001BA9C0();
    func_001BB330(player->heading + 0x3555);
    func_001BAB20(&posA, &data_00215430);
    func_001BAA50();
    func_001BA9C0();
    func_001BB330(player->heading - 0x3555);
    func_001BAB20(&posB, &data_00215430);
    func_001BAA50();
    func_001BAA50();

    Vector3 toA;
    toA.x = posA.x - player->position.x;
    toA.y = posA.y - player->position.y;
    toA.z = posA.z - player->position.z;

    Vector3 toB;
    toB.x = posB.x - player->position.x;
    toB.y = posB.y - player->position.y;
    toB.z = posB.z - player->position.z;

    Vector3 toEye;
    toEye.x = eye.x - player->position.x;
    toEye.y = eye.y - player->position.y;
    toEye.z = eye.z - player->position.z;

    Vector3 crossA;
    Vector3 crossB;
    func_0014C3B0(&crossA, &toA, &toEye);
    func_0014C3B0(&crossB, &toB, &toEye);

    int yawA = -func_0014C7D0(-crossA.z, crossA.y);
    int pitchA = func_0014C7D0(-crossA.x, func_0014C820(crossA.z * crossA.z + crossA.y * crossA.y));
    int yawB = -func_0014C7D0(-crossB.z, crossB.y);
    int pitchB = func_0014C7D0(-crossB.x, func_0014C820(crossB.z * crossB.z + crossB.y * crossB.y));

    Vector3 localEyeA;
    Vector3 localPosA;
    func_001BAA00();
    func_001BAAA0(&player->position.x);
    func_001BB2E0(yawA);
    func_001BB380(pitchA);
    func_001BB460();
    func_001BAB20(&localEyeA, &eye);
    func_001BAB20(&localPosA, &posA);
    func_001BAA50();

    Vector3 localEyeB;
    Vector3 localPosB;
    func_001BAA00();
    func_001BAAA0(&player->position.x);
    func_001BB2E0(yawB);
    func_001BB380(pitchB);
    func_001BB460();
    func_001BAB20(&localEyeB, &eye);
    func_001BAB20(&localPosB, &posB);
    func_001BAA50();

    int turnFromA = func_0014C7D0(localEyeA.x, localEyeA.z);
    int turnFromB = func_0014C7D0(localEyeB.x, localEyeB.z);
    float distFrom = func_0014C530(&player->position, &eye);
    int turnToA = func_0014C7D0(localPosA.x, localPosA.z);
    int turnToB = func_0014C7D0(localPosB.x, localPosB.z);

    if (ABS(func_0004A7F0(turnFromA, turnToA)) < ABS(func_0004A7F0(turnFromB, turnToB))) {
        yaw = yawA;
        pitch = pitchA;
        turnFrom = turnFromA;
        turnTo = turnToA;
        distanceFrom = distFrom;
        distanceTo = func_0014C530(&player->position, &posA);
    } else {
        yaw = yawB;
        pitch = pitchB;
        turnFrom = turnFromB;
        distanceFrom = distFrom;
        turnTo = turnToB;
        distanceTo = func_0014C530(&player->position, &posB);
    }
    time = 0.0f;
}
