struct Vector3 {
    float x;
    float y;
    float z;
};

struct Point_000D1700 {
    Vector3 position;
    char unknown_0c[0xc];
};

// The class (constructor func_000D27F0) whose slot 0 runs the member-function table at 0x2169e0.
struct Object_000D27F0 {
    char unknown_000[0x8];
    int state;
    char unknown_00c[0x28];
    Point_000D1700 *points;
    int point;
    char unknown_03c[0x4c];
    int value_88;
    char unknown_08c[0xea4];
    int value_f30;

    int func_000D2120(Point_000D1700 *point, int range);
    void func_000D34B0();
    void func_000D3B30();
};

// Unless 0x88 is 1, turns toward the current point by at most 0x222 (func_000D2120); when 0x88 is 1 or the turn
// is done, goes to state 3 with 2 at 0xf30. Then func_000D34B0.
void Object_000D27F0::func_000D3B30()
{
    if (value_88 == 1) {
        state = 3;
        value_f30 = 2;
    } else {
        Point_000D1700 *p = &points[point];
        if (func_000D2120(p, 0x222)) {
            state = 3;
            value_f30 = 2;
        }
    }
    func_000D34B0();
}
