struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *a, const Vector3 *b);
int func_0014C7D0(float x, float z);
int func_0004A7F0(int a, int b);

struct Rail_00087530 {
    int unknown_00;
    int a;
    char unknown_08[0x20];
    int b;
    unsigned int flags;
};

struct Object_000A1C50 {
    char unknown_0000[0x1b8];
    unsigned int unknown_1b8;
    char unknown_01bc[0x938];
    int unknown_af4;
    int unknown_af8;
    int unknown_afc;
    char unknown_0b00[0x58];
    unsigned int unknown_b58;
    int unknown_b5c;
    Rail_00087530 *rail;
    char unknown_0b64[0x15c];
    int yaw;
    char unknown_0cc4[0x484];
    int unknown_1148;

    void func_0007EDC0(Vector3 *out, int a, int b, int c);
    void func_00087530();
};

// Evaluates the tangent direction along rail (+0xb60) around segment unknown_af4, sets unknown_1148 by comparing
// against yaw (+0xcc0), and copies rail flags to +0x1b8 (bit 0) and +0xb58.
void Object_000A1C50::func_00087530()
{
    Vector3 diff;
    Vector3 p1;
    Vector3 p0;
    if (unknown_afc) {
        func_0007EDC0(&p0, rail->a, unknown_af4, rail->b);
        func_0007EDC0(&p1, rail->a, unknown_af4 - 1, rail->b);
        func_0014C4C0(&diff, &p1, &p0);
    } else {
        func_0007EDC0(&p0, rail->a, unknown_af4 - 1, rail->b);
        func_0007EDC0(&p1, rail->a, unknown_af4, rail->b);
        func_0014C4C0(&diff, &p1, &p0);
    }
    int dir = func_0014C7D0(diff.x, diff.z);
    unknown_1148 = (func_0004A7F0(dir, yaw) < 0) ? 1 : 0;
    if (rail->flags & 1) {
        unknown_1b8 = 1;
    } else {
        unknown_1b8 = 0;
    }
    unknown_b58 = rail->flags;
}
