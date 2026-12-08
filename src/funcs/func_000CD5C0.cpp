struct Vector3 { float x, y, z; };
struct Entry_000CD5C0 { Vector3 point; float value_0c, distance; int unknown_14; };
struct Object_000C1270 { char unknown_00[0x7c]; Vector3 point; };
extern Object_000C1270 *data_00257CE4;
float __fastcall func_0014C580(const Vector3 *, const Vector3 *);
float __fastcall func_0014C530(const Vector3 *, const Vector3 *);
struct Object_000CD1E0 {
    char unknown_00[0x34]; int direction; unsigned int nearest, index;
    char unknown_40[0x2c]; unsigned int count; Entry_000CD5C0 *entries;
    void func_000CD5C0();
};

// Finds the closest path point and chooses the shorter walk around the closed path to it.
void Object_000CD1E0::func_000CD5C0()
{
    Vector3 *point = &data_00257CE4->point;
    unsigned int closest = 0;
    float distance = func_0014C580(&entries[0].point, point);
    for (unsigned int i = 1; i < count; ++i) {
        float next = func_0014C580(&entries[i].point, point);
        if (next < distance) { distance = next; closest = i; }
    }
    nearest = closest;
    unsigned int before, after;
    if (direction >= 0) {
        after = index;
        if (after) before = after - 1;
        else before = count - 1;
    } else {
        before = index;
        if (before != count - 1) after = before + 1;
        else after = 0;
    }
    float back = func_0014C530(point, &entries[before].point);
    float forward = func_0014C530(point, &entries[after].point);
    unsigned int left = before, right = after;
    for (;;) {
        if (left != nearest) {
            if (!left) left = count;
            --left;
            back += entries[left].distance;
        } else if (back <= forward) {
            index = before;
            direction = -1;
            return;
        }
        if (right != nearest) {
            if (right != count - 1) ++right;
            else right = 0;
            forward += entries[right].distance;
        } else if (forward <= back) {
            index = after;
            direction = 1;
            return;
        }
    }
}
