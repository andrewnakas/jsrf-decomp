#define ABS(x) ((x) < 0 ? -(x) : (x))

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Entry_000989D0 {
    char unknown_00[0x0c];
    float highSpeed;
    char unknown_10[8];
    float lowSpeed;
    char unknown_1c[0x58];
    float lowBase;
    float lowRange;
    float highBase;
    float highRange;
    char unknown_84[0x14];
};

struct Table_000989D0 {
    char unknown_00[0xa0];
    Entry_000989D0 entries[1];
};

float __fastcall func_0014C620(int angle);
float __fastcall func_0014C640(int angle);
float __fastcall func_0014C6B0(const Vector3 *vector);
int func_0014C7D0(float x, float z);
int func_0004A7F0(int first, int second);
int func_0004A820(int from, int to, int step);
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB380(int angle);
void func_001BB5E0();

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0x464];
    int flag_464;
    char unknown_468[0x744];
    int baseHeading;
    int side;
    char unknown_bb4[8];
    unsigned int counter;
    char unknown_bc0[0xd0];
    Table_000989D0 *table;
    char unknown_c94[0x28];
    int pitch;
    int heading;
    int roll;
    char unknown_cc8[0xc];
    float speed;
    char unknown_cd8[0x188];
    unsigned int boost;
    char unknown_e64[0x2c4];
    int targetHeading;
    char unknown_112c[0x3c];
    int character;

    float func_0007F820();
    int func_0007F850();
    int func_0008A1D0(int heading);
    void func_000989D0();
};

// Steers the player's heading at 0xcc0 toward the projected stick direction (func_0007F850 / func_0008A1D0) at a
// speed-dependent turn rate from the character table at 0xc90, clamping past a quarter turn from 0x1128, and steps
// the counter at 0xbbc modulo 120.
void Object_000A1C50::func_000989D0()
{
    if (func_0007F820() != 0.0f) {
        float rate;
        if (boost > 0) {
            rate = (1.0f - (speed < 0.0f ? -speed : speed) / table->entries[character].highSpeed) *
                       table->entries[character].highRange +
                   table->entries[character].highBase;
        } else {
            rate = (1.0f - (speed < 0.0f ? -speed : speed) / table->entries[character].lowSpeed) *
                       table->entries[character].lowRange +
                   table->entries[character].lowBase;
        }
        int wanted = func_0007F850();
        if (flag_464) {
            wanted = func_0008A1D0(heading);
        }
        Vector3 input;
        input.x = func_0014C620(wanted) * 10.0f;
        input.y = 0.0f;
        input.z = func_0014C640(wanted) * 10.0f;
        Vector3 projected;
        func_001BAA00();
        func_001BB2E0(pitch);
        func_001BB380(roll);
        func_001BB5E0();
        func_001BAC00(&projected, &input);
        func_001BAA50();
        if (func_0014C6B0(&projected) > 0.1f) {
            int angle = func_0014C7D0(projected.x, projected.z);
            heading = func_0004A820(heading, angle, (int)(rate * 1820.0f));
        }
        if (ABS(func_0004A7F0(heading, targetHeading)) > 0x4000) {
            switch (side) {
            case 1:
                if (func_0004A7F0(heading, baseHeading) > 0) {
                    heading = baseHeading + 0x222;
                }
                break;
            case 2:
                if (func_0004A7F0(heading, baseHeading) < 0) {
                    heading = baseHeading - 0x222;
                }
                break;
            }
        }
    }
    counter = (counter + 1) % 120;
}
