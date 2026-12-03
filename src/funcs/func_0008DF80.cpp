struct Vector3 {
    float x;
    float y;
    float z;
};

float __fastcall func_0014C6B0(const Vector3 *vector);

// An entry of the player's list at +0x258: its kind, position (+0x8), value (+0x28), direction (+0x2c) and the next
// entry (+0x38).
struct Target_0008E380 {
    int kind;
    char unknown_04;
    unsigned char unknown_05;
    unsigned char unknown_06;
    unsigned char unknown_07;
    Vector3 position;
    char unknown_14[5];
    unsigned char unknown_19;
    char unknown_1a[0xe];
    float value;
    Vector3 direction;
    Target_0008E380 *next;
};

// The player.
struct Object_000A1C50 {
    char unknown_000[0x1ac];
    Vector3 unknown_1ac;
    char unknown_1b8[0xa0];
    Target_0008E380 *targets;
    char unknown_25c[0x3c];
    int unknown_298;
    int unknown_29c;
    char unknown_2a0[0xb80];
    int unknown_e20;

    int func_0008A730(Target_0008E380 *target);
    int func_0008DF80(int *result, float *length, float scale);
};

// Finds the entry of kind 0 with the largest value above 0 (also measuring every such entry's length into a maximum it
// never reads) and sets +0x1ac to its direction scaled by -value * scale (the y part no lower than 0). Returns 0 while
// +0xe20 is positive. Otherwise gives func_0008A730's answer for the entry and a length (its position's, or 1.62 for
// the kinds at +5 / +0x19 that ask for it) and copies its bytes at +6 / +7 to +0x298 / +0x29c; without an entry gives 0
// and 0. Returns 1, or 0, 9 or 10 by the kinds at +5 and +0x19.
int Object_000A1C50::func_0008DF80(int *result, float *length, float scale)
{
    float best = 0.0f;
    float farthest = 0.0f;
    Vector3 direction;
    Target_0008E380 *found = 0;
    int code = 1;
    Target_0008E380 *target;
    for (target = targets; target; target = target->next) {
        if (target->kind == 0) {
            if (target->value > best) {
                best = target->value;
                direction = target->direction;
                found = target;
            }
            float distance = func_0014C6B0(&target->position);
            if (distance > farthest)
                farthest = distance;
        }
    }
    if (found) {
        unknown_1ac.x = -(direction.x * best * scale);
        unknown_1ac.y = -(direction.y * best * scale);
        unknown_1ac.z = -(direction.z * best * scale);
        if (unknown_1ac.y < 0.0f)
            unknown_1ac.y = 0.0f;
    }
    if (unknown_e20 > 0)
        return 0;
    if (found) {
        *result = func_0008A730(found);
        switch (found->unknown_05) {
        case 1:
            code = 0;
            break;
        case 2:
            *length = 1.6203704f;
            break;
        case 3:
            switch (found->unknown_19) {
            case 0:
                code = 10;
                break;
            case 2:
                code = 0;
                break;
            case 3:
                *length = 1.6203704f;
                break;
            }
            break;
        default:
            *length = func_0014C6B0(&found->position);
            switch (found->unknown_19) {
            case 2:
                code = 0;
                break;
            case 3:
                code = 9;
                break;
            }
            break;
        }
        unknown_298 = found->unknown_06;
        unknown_29c = found->unknown_07;
    } else {
        *result = 0;
        *length = 0.0f;
    }
    return code;
}
