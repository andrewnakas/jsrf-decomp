struct Vector3 {
    float x;
    float y;
    float z;
};

// The object a behaviour serves (the owner type of the Object_000CC600 family).
struct Object_000C5B50 {
    char unknown_00[0x44];
    Vector3 position;
    char unknown_50[0x54];
    unsigned int flags;
};

// The object at 0x110: its value at 0x18.
struct Object_000E9E20 {
    char unknown_00[0x18];
    int value_18;
};

// File-static in retail: only this function refers to it.
static const Vector3 data_002191E8 = {133.568f, -42.0f, -784.7275f};

// The object func_000E7F50 builds; this is a handler of the member pointers at 0x2584C8 that slot 0 of
// Object_000EA3B0 (func_000EA6A0) runs, filled in by the dynamic initializer func_0018C000.
struct Object_000E7F50 {
    int unknown_000;
    Object_000C5B50 *owner;
    int state;
    char unknown_00c[4];
    int count;
    char unknown_014[0xfc];
    Object_000E9E20 *object_110;
    int value_114;
    char unknown_118[0x2c];
    int value_144;

    void func_000E9E20();
};

// A handler of the member pointers at 0x2584C8: after 60 frames gives the owner the flags 0x2020 and the position
// data_002191E8, takes 0x18 of the object at 0x110 into 0x114 and goes to state 9 with 6 at 0x144, counting again
// from 0.
void Object_000E7F50::func_000E9E20()
{
    if (++count > 60) {
        owner->flags |= 0x2020;
        owner->position = data_002191E8;
        value_114 = object_110->value_18;
        state = 9;
        value_144 = 6;
        count = 0;
    }
}
