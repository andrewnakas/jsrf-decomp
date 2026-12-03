struct Vector3 { float x, y, z; };
struct Angles_000C1300 { int x, y, z; };
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BB2E0(int);
void __fastcall func_001BB330(int);
void __fastcall func_001BB380(int);
void __fastcall func_001BAC00(Vector3 *, const Vector3 *);
float func_0014C7F0(float);
int func_0014C7D0(float, float);
extern Vector3 data_00215DDC;
struct Object_00157F10 {
    void func_000C1F20(Angles_000C1300 *, Vector3 *, int);
    void func_000C1530(Vector3 *, Angles_000C1300 *, int);
};

inline int turnAngle(int current, int target, int step)
{
    int difference = (short)(target - current);
    if (difference > step) return current + step;
    if (difference < -step) return current - step;
    return target;
}

// Turns the angles toward a direction by a bounded signed 16-bit step.
void Object_00157F10::func_000C1F20(Angles_000C1300 *angles, Vector3 *direction, int step)
{
    Vector3 turned;
    if (!(func_0014C7F0(direction->x) < 0.001f && func_0014C7F0(direction->z) < 0.001f)) {
    func_001BAA00();
    int y = func_0014C7D0(direction->x, direction->z);
    func_001BB330(-y);
    func_001BAC00(&turned, direction);
    int x = func_0014C7D0(turned.y, func_0014C7F0(turned.z));
    x = turnAngle(angles->x, x, step);
    int currentY = angles->y;
    angles->x = x;
    angles->y = turnAngle(currentY, y, step);
    angles->z = 0;
    func_001BAA50();
    }
}
