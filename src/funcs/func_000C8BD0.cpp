struct Vector3 {
    float x;
    float y;
    float z;
};

// The child of Node whose table is at 0x1CE1C8 (destructor func_000C7240).
struct Object_000C7910 {
    // A slot of the class's table (src/funcs/func_000C7240.cpp declares the whole class).
    virtual void func_000C8BD0();

    char unknown_04[0x5c];
    float speed;
    float lift;
    char unknown_68[0x28];
    unsigned int flags;
    char unknown_94[0x28];
    int state;
    char unknown_c0[0x4];
    Vector3 heading;
    Vector3 position;
    char unknown_dc[0x50];
    Vector3 slide;
    char unknown_138[0x84];
    unsigned int value_1bc;

    void func_000C8600();
};

// Runs func_000C8600, sets the state at +0xbc to 0x1c and +0x1bc to 0x1c when it was 0xc to 0x11, else 0x1a.
// Retail keeps `this` in ecx across the call to func_000C8600 and reads and stores the fields through it afterwards:
// it was compiled seeing that the callee leaves ecx alone. With func_000C8600's body in this file (it rides along
// below) the compiler knows that too; with a plain declaration it reloads `this`.
void Object_000C7910::func_000C8BD0()
{
    func_000C8600();
    state = 0x1c;
    if (value_1bc >= 0xc && value_1bc <= 0x11) {
        value_1bc = 0x1c;
    } else {
        value_1bc = 0x1a;
    }
}

// Rides along: the body of src/funcs/func_000C8600.cpp. Moves the position at 0xd0: x and z by the speed at 0x60
// along the heading at 0xc4 (along 0x12c under flag 0x200000), y by the lift at 0x64.
void Object_000C7910::func_000C8600()
{
    if (flags & 0x200000) {
        position.x += slide.x * speed;
        position.y += lift;
        position.z += slide.z * speed;
    } else {
        position.x += heading.x * speed;
        position.y += lift;
        position.z += heading.z * speed;
    }
}
