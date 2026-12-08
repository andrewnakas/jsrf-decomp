struct Vector3 { float x, y, z; };
struct Angles { int x, y, z; };
struct Object_000C1440 { int func_000C1440(int, int); int func_000C1450(int, int, int); };
struct Object_00157F10 : Object_000C1440 {};
extern Object_00157F10 *data_00257CE8;
int func_0014C7D0(float, float);
int __fastcall func_0014C840(int, int);
struct Owner { char unknown_00[0xa4]; unsigned char flags; };
struct Limits { char unknown_00[0x18]; float distance; int maximum; char unknown_20[4]; int step; };
struct Object_000CD1E0 {
    virtual int func_000CD390(Vector3 *, float, Vector3 *);
    Owner *owner;
    char unknown_08[0x28]; Limits *limits;
    char unknown_34[0x30]; int turn;
};
// Turns toward the direction, increasing the turn limit up to the configured maximum.
int Object_000CD1E0::func_000CD390(Vector3 *angleStorage, float distance, Vector3 *direction)
{
    if (distance < limits->distance) return 1;
    if (!(owner->flags & 0x80)) {
        Angles *angles = (Angles *)angleStorage;
        int heading = func_0014C7D0(direction->x, direction->z);
        int difference = data_00257CE8->func_000C1440(angles->y, heading);
        difference = func_0014C840(difference, -difference);
        if (turn < difference) {
            int maximum = limits->maximum;
            if (difference > maximum) difference = maximum;
            turn = data_00257CE8->func_000C1450(turn, difference, limits->step);
        } else turn = difference;
        angles->y = data_00257CE8->func_000C1450(angles->y, heading, turn);
    }
    return 0;
}
