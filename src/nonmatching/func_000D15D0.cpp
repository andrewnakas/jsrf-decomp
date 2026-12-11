/* fuzzy: 80.3 */
struct Vector3 {
    float x;
    float y;
    float z;
};

// Three angles (x, y, z).
struct Angles_000C1300 {
    int x;
    int y;
    int z;
};

// An axis and an angle (func_001BAC70 reads the angle at 0xc).
struct Rotation_000D2B90 {
    Vector3 axis;
    int angle;
};

extern "C" void *memset(void *destination, int value, unsigned int size);

struct Object_00046670 {
    float func_000466C0(Vector3 *position, int id);
};

extern Object_00046670 data_001F93C8;

// The object a behaviour serves (at 0x4): its start at 0x80 and 0x8c.
struct Object_000C5B50 {
    char unknown_00[0x44];
    Vector3 position;
    Angles_000C1300 angles;
    int value_5c;
    int value_60;
    char unknown_64[4];
    int value_68;
    char unknown_6c[0x14];
    Vector3 home;
    Angles_000C1300 homeAngles;
    char unknown_98[0xc];
    unsigned int flags;
};

// The base with a pure slot 0 (table 0x1CE304, destructor func_000E7EB0).
struct Object_000CC600 {
    virtual void func_000CD1E0() = 0;
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C80_1(int argument);
    virtual ~Object_000CC600() {}
};

// The class whose table is at 0x1CE450 (constructor func_000D27F0).
struct Object_000D27F0 : Object_000CC600 {
    virtual void func_000CD1E0();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C80_1(int argument);
    virtual ~Object_000D27F0();

    void func_000D15D0();

    Object_000C5B50 *owner;
    int state;
    char unknown_00c[4];
    int count;
    Vector3 position;
    char unknown_020[0xc];
    float height;
    char unknown_030[8];
    int value_38;
    int value_3c;
    char unknown_040[0xc];
    int heading;
    char unknown_050[0x1c];
    int value_6c;
    char unknown_070[4];
    int value_74;
    float value_78;
    float value_7c;
    int value_80;
    int value_84;
    int value_88;
    char unknown_08c[0xe38];
    Rotation_000D2B90 rotation;
    char unknown_ed4[0x5c];
    int mode;
    int previous;
    char unknown_f38[0xc0];
    int value_ff8;
};

// Entry 0 of the handlers at 0x2169E0: puts this and the owner back at the owner's start (0x80, angles 0x8c) at rest
// with its flags cleared, keeps the heading at 0x4c, state 1 with the counts, modes and the rotation at 0xec4
// cleared (its axis y 1), 0xe at 0x80, 1 at 0x38, 0x3c, 0x78 and 0x7c, and the height under the owner from
// data_001F93C8 at 0x2c.
void Object_000D27F0::func_000D15D0()
{
    position = owner->home;
    owner->position = owner->home;
    owner->value_60 = 0;
    owner->value_5c = 0;
    owner->angles = owner->homeAngles;
    owner->value_68 = 0;
    owner->flags = 0;
    value_88 = 0;
    heading = owner->angles.y;
    state = 1;
    value_6c = 0;
    count = 0;
    value_84 = 0;
    previous = 0;
    mode = 0;
    value_80 = 0xe;
    memset(&rotation, 0, sizeof(rotation));
    value_38 = 1;
    value_3c = 1;
    rotation.axis.y = 1.0f;
    value_78 = 1.0f;
    value_7c = 1.0f;
    value_ff8 = 0;
    value_74 = 0;
    height = data_001F93C8.func_000466C0(&owner->position, -1);
}
