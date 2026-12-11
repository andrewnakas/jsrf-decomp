struct Vector3 { float x, y, z; };
struct Rotation_000D2B90 { Vector3 axis; int angle; };
void __fastcall func_0014C4C0(Vector3 *, const Vector3 *, const Vector3 *);
float __fastcall func_0014C460(Vector3 *, const Vector3 *);
float __fastcall func_0014C800(const Vector3 *, const Vector3 *);
float func_0014C7F0(float);
int func_0014C7A0(float);
void __fastcall func_0014C3B0(Vector3 *, const Vector3 *, const Vector3 *);
void __fastcall func_0014C410(Vector3 *, const Vector3 *);
void __fastcall func_0014C730(Vector3 *, Vector3 *, float);
void __fastcall func_0014CD50(Vector3 *, const Vector3 *);
void __fastcall func_001BA9C0();
void __fastcall func_001BAC70(Rotation_000D2B90 *);
void __fastcall func_001BAC00(Vector3 *, const Vector3 *);
void __fastcall func_001BAA50();
struct Object_000C1440 { int func_000C1450(int, int, int); };
struct Object_00157F10 : Object_000C1440 {};
extern Object_00157F10 *data_00257CE8;
struct Game { void *func_000128C0(int); };
extern Game *data_0022FCE0;
struct Object_000607B0 {
    void func_000606C0(int, Vector3 *);
    void func_00060730(int, Vector3 *);
    inline void update(const int &key, Vector3 *point, Vector3 *direction) {
        if (point) func_000606C0(key, point);
        func_00060730(key, direction);
    }
};
struct Counter_000D0410 {
    char unknown_00[0x68]; unsigned int count;
    char unknown_6c[0x14]; Vector3 target;
};
struct Object_000CFB70 {
    char unknown_00[4]; Vector3 points[600]; Vector3 direction;
    int turn, angle, key; Counter_000D0410 *counter;
    void func_000CFFE0();
};

// Turns the trail toward the target and appends a point, updating its linked effect.
void Object_000CFB70::func_000CFFE0()
{
    float cosine;
    Vector3 toward;
    Rotation_000D2B90 rotation;
    unsigned int index = counter->count;
    Vector3 *previous = &points[index - 1];
    func_0014C4C0(&toward, &counter->target, previous);
    if (func_0014C460(&toward, &toward) > 0.0f) {
        cosine = func_0014C800(&toward, &direction);
        if (func_0014C7F0(cosine) < 0.999f) {
            func_0014C3B0(&rotation.axis, &direction, &toward);
            func_0014C410(&rotation.axis, &rotation.axis);
            int angle = func_0014C7A0(cosine) & 0xffff;
            rotation.angle = data_00257CE8->func_000C1450(0, angle, turn);
            func_001BA9C0();
            func_001BAC70(&rotation);
            func_001BAC00(&direction, &direction);
            func_001BAA50();
        }
    }
    Vector3 *next = &points[index];
    points[index] = points[index - 1];
    func_0014C730(next, &direction, 1.6203704f);
    func_0014CD50(&toward, &direction);
    Object_000607B0 *effect = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
    if (effect) {
        effect->update(key, next, &toward);
    }
}
