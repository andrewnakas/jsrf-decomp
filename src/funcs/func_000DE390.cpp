struct Owner_000DCBC0 {
    char unknown_00[0x5c];
    float speed;
    float climb;
    char unknown_64[0x40];
    unsigned int flags;
};

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Object_000DCBC0 {
    char unknown_000[0x4];
    Owner_000DCBC0 *owner;
    int value_08;
    char unknown_00c[0x8];
    Vector3 position;
    float forward[3];
    char unknown_02c[0xf8];
    float direction[3];
    char unknown_130[0x90];
    unsigned int value_1c0;

    void func_000DDEF0();
    void func_000DE390();
};

// Runs func_000DDEF0, sets +0x8 to 0x20 and +0x1c0 to 0x1a when it was 0xd to 0x12, else 0x18.
// Retail keeps `this` in ecx across the call to func_000DDEF0 and reads and stores the fields through it afterwards:
// it was compiled seeing that the callee leaves ecx alone. With func_000DDEF0's body in this file (it rides along
// below) the compiler knows that too; with a plain declaration it reloads `this`.
void Object_000DCBC0::func_000DE390()
{
    func_000DDEF0();
    value_08 = 0x20;
    if (value_1c0 >= 0xd && value_1c0 <= 0x12) {
        value_1c0 = 0x1a;
    } else {
        value_1c0 = 0x18;
    }
}

// Rides along: the body of src/funcs/func_000DDEF0.cpp. Moves the position at 0x14 by the owner's speed along the
// direction at 0x124 (with the owner's flag 0x200000) or the one at 0x20, and lifts it by the owner's climb.
void Object_000DCBC0::func_000DDEF0()
{
    Owner_000DCBC0 *current = owner;
    if (current->flags & 0x200000) {
        position.x += direction[0] * current->speed;
        position.y += current->climb;
        position.z += direction[2] * current->speed;
    } else {
        position.x += forward[0] * current->speed;
        position.y += current->climb;
        position.z += forward[2] * current->speed;
    }
}
