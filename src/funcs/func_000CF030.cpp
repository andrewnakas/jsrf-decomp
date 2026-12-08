struct Vector3 { float x, y, z; };
struct Angles_000C1300 { int x, y, z; };
struct Object_000C5B50 {
    char unknown_00[0x44]; Vector3 position; Angles_000C1300 angles;
    char unknown_5c[0x48]; unsigned int flags;
};
struct Object_000C1270 { char unknown_00[0x7c]; Vector3 point; };
extern Object_000C1270 *data_00257CE4;
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BB330(int);
void __fastcall func_001BAC00(Vector3 *, const Vector3 *);
void __fastcall func_0014C4C0(Vector3 *, const Vector3 *, const Vector3 *);
void __fastcall func_0014C410(Vector3 *, const Vector3 *);
float __fastcall func_0014C800(const Vector3 *, const Vector3 *);
struct Object_000CE220 {
    char unknown_00[4]; Object_000C5B50 *owner;
    int state, unknown_0c, timer;
    char unknown_14[0x2c]; int count, unknown_44, remaining;
    char unknown_4c[0x48]; int active;
    int func_000CE2D0();
    float func_000CE770(Vector3 *);
    void func_000CF030();
};

// Updates the approach state according to remaining hits, distance, and forward alignment.
void Object_000CE220::func_000CF030()
{
    Vector3 facing, offset;
    if (remaining <= 0) {
        ++count;
        state = 3;
        active = 0;
        timer = 0;
        func_000CE2D0();
        return;
    }
    if (owner->flags & 0x1000000) {
        float distance = func_000CE770(&data_00257CE4->point);
        if (distance < 30.0f) {
            if (distance > 10.0f) {
                facing.x = 0;
                facing.y = 0;
                facing.z = 1.0f;
                func_0014C4C0(&offset, &data_00257CE4->point, &owner->position);
                func_0014C410(&offset, &offset);
                func_001BAA00();
                func_001BB330(owner->angles.y);
                func_001BAC00(&facing, &facing);
                func_001BAA50();
                if (!(func_0014C800(&offset, &facing) > 0.8f)) goto done;
            }
            state = 5;
            active = 0;
            timer = 0;
        }
    } else {
        state = 2;
        active = 1;
    }
done:
    func_000CE2D0();
}
