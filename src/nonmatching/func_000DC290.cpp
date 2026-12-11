/* fuzzy: 51.0 */
/* sym: ?func_000CD390@Object_000DB8F0@@UAEHPAUVector3@@M0@Z = 0x000DC290 */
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

struct Object_000C1440 {
    int func_000C1440(int from, int to);
    int func_000C1450(int current, int target, int step);
};

// The object in data_00257CE8; it also answers func_000C1440 and func_000C1450.
struct Object_00157F10 : Object_000C1440 {
    void func_000C1F20(Angles_000C1300 *angles, Vector3 *direction, int step);
};

extern Object_00157F10 *data_00257CE8;

int __fastcall func_0014C840(int first, int second);

struct Limits_000CC020 {
    char unknown_00[0x18];
    float reach;
    int turn;
    char unknown_20[4];
    int step;
};

// The class whose table is at 0x1CE780 (constructor func_000DB8F0).
struct Object_000DB8F0 {
    virtual int func_000CD390(Vector3 *position, float value, Vector3 *direction);

    char unknown_04[0x2c];
    Limits_000CC020 *limits;
    char unknown_34[0x30];
    int speed;
};

// Slot 12: 1 when `value` is within the limits' reach (0x18); else turns the angles at `position` toward
// `direction` (func_000C1F20) at a turning speed (0x64) that grows by the limits' step (0x24) toward the angle left,
// at most the limits' 0x1c, levels the third angle and gives 0.
int Object_000DB8F0::func_000CD390(Vector3 *position, float value, Vector3 *direction)
{
    if (value < limits->reach) {
        return 1;
    }
    Angles_000C1300 *angles = (Angles_000C1300 *)position;
    Angles_000C1300 target;
    data_00257CE8->func_000C1F20(&target, direction, 0x8000);
    int difference = data_00257CE8->func_000C1440(angles->y, target.y);
    int turn = func_0014C840(difference, -difference);
    int current = speed;
    if (current < turn) {
        int limit = limits->turn;
        if (turn > limit) {
            turn = limit;
        }
        turn = data_00257CE8->func_000C1450(current, turn, limits->step);
    }
    speed = turn;
    angles->x = data_00257CE8->func_000C1450(angles->x, target.x, speed);
    angles->y = data_00257CE8->func_000C1450(angles->y, target.y, speed);
    angles->z = 0;
    return 0;
}
