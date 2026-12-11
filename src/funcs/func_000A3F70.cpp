struct Vector3 {
    float x;
    float y;
    float z;
};

int func_0004A7F0(int first, int second);
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);
void func_001BB670(float angle);

extern Vector3 data_00215424;

struct Node {
    Node *func_00011BD0();
};

struct Object_000A1C50 {
    char unknown_0000[0xca4];
    Vector3 position;
    char unknown_0cb0[0xc];
    int angles[3];
};

struct Object_000A4D80 {
    char unknown_000[0x114];
    int angleFrom;
    int angleTo;
    float heightFrom;
    float heightTo;
    float distanceFrom;
    float distanceTo;
    float time;
    char unknown_130[0xb4];
    Vector3 target;
    Vector3 anchor;
    char unknown_1fc[0x10];
    Vector3 eye;
    Vector3 focus;

    void func_000A3F70();
};

// Handler in table data_002155C4: eases turn (0x114->0x118), height (0x11c->0x120), and distance (0x124->0x128)
// using 1 - (1 - t)^2 over time at 0x12c, positions focus from data_00215424 and eye around the player, and copies
// eye/focus to 0x1e4/0x1f0.
void Object_000A4D80::func_000A3F70()
{
    Object_000A1C50 *player = (Object_000A1C50 *)((Node *)this)->func_00011BD0();
    // Retail keeps three separate ease slots on the stack (0x000A3FA4-0x000A3FAC), read at 0x000A3FC0/3FDF/3FF9.
    float turnEase = 1.0f - (1.0f - time) * (1.0f - time);
    float distanceEase = 1.0f - (1.0f - time) * (1.0f - time);
    float heightEase = 1.0f - (1.0f - time) * (1.0f - time);
    int turn = (int)(func_0004A7F0(angleFrom, angleTo) * turnEase) + angleFrom;
    float distance = (distanceTo - distanceFrom) * distanceEase + distanceFrom;
    float height = (heightTo - heightFrom) * heightEase + heightFrom;

    func_001BAA00();
    func_001BAAA0(&player->position.x);
    func_001BB2E0(player->angles[0]);
    func_001BB380(player->angles[2]);
    func_001BAB20(&focus, &data_00215424);
    func_001BAA50();

    Vector3 origin = player->position;
    origin.y += height;
    func_001BAA00();
    func_001BAAA0(&origin.x);
    func_001BB330(turn);
    func_001BB670(distance);
    func_001BAB20(&eye, 0);
    func_001BAA50();

    time += 0.016666668f;
    if (time > 1.0f) {
        time = 1.0f;
    }
    target = eye;
    anchor = focus;
}
