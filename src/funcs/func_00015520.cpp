struct Vector3 {
    float x;
    float y;
    float z;
};

struct Matrix_001BA950 {
    float m[4][4];
};

// An axis and an angle (func_001BAC70 reads the angle at 0xc).
struct Rotation_000D2B90 {
    Vector3 axis;
    int angle;
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BA950(Matrix_001BA950 *matrix);
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC70(Rotation_000D2B90 *rotation);
void __fastcall func_0014C300(Vector3 *out, const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C460(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *from, const Vector3 *to);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C5C0(Vector3 *out, const Vector3 *in, float scale);
float __fastcall func_0014C620(int angle);
unsigned int func_0014C690(float value);
float __fastcall func_0014C6B0(const Vector3 *vector);
void __fastcall func_0014C730(Vector3 *target, Vector3 *direction, float scale);
float func_0014C2D0();

// A vector in a 16-byte slot, as the engine's vector helpers keep them.
struct __declspec(align(16)) Vector4_00015520 {
    Vector3 xyz;
};

// A frame of the owner's model (0x6c bytes): its position at +0x14 and its radius at +0x60.
struct Frame_00015BA0 {
    char unknown_00[0x14];
    Vector3 position;
    char unknown_20[0x40];
    float radius;
    char unknown_64[8];
};

// The owner's model: its frames at +8 and their count at +0x1c.
struct Model_00015BA0 {
    char unknown_00[8];
    Frame_00015BA0 *frames;
    char unknown_0c[0x10];
    unsigned int count;
};

// A point of the effect (0x5c bytes): position, previous position, velocity, anchor, up vector, link length and
// rest length, and the way it bends.
struct Point_00015BA0 {
    Vector3 position;
    Vector3 previous;
    Vector3 velocity;
    Vector3 anchor;
    Vector3 up;
    Vector3 unknown_3c;
    float length;
    float rest;
    Vector3 bend;
};

// A sphere the points are pushed out of.
struct Sphere_00015520 {
    Vector3 centre;
    float radius;
};

// An effect (constructor 0x15420, size 0x118).
struct Object_00015D50 {
    void *vtable;
    float gravity;
    float drag;
    float stiffness;
    float wave;
    float pull;
    Vector3 top;
    float unknown_24;
    Vector3 bottom;
    float unknown_34;
    Model_00015BA0 *owner;
    int phase;
    char unknown_40[4];
    Matrix_001BA950 matrix;
    Point_00015BA0 *points;
    unsigned int sphereCount;
    Sphere_00015520 spheres[8];
    unsigned int columns;
    unsigned int rows;
    unsigned int flags;

    void func_00015520();
};

// Steps the points (a grid of rows by columns after the root point): places them in the matrix at +0x44 from the
// owner's frames (copying the anchors into the positions when flag 1 is set, which this clears), then lets each
// point fall, wave (+0x10) and be pulled back to its anchor (+0xc) and to the top or bottom (+0x14 on the first and
// last row), keeps the links along each row and between rows at their lengths, pushes the points out of the
// spheres at +0x8c and keeps each point's velocity.
void Object_00015D50::func_00015520()
{
    Vector4_00015520 way;
    Vector4_00015520 normal;
    __declspec(align(32)) Vector4_00015520 offset;
    Rotation_000D2B90 rotation;
    Vector4_00015520 ends[2];
    unsigned int j;
    unsigned int i;
    func_001BA950(&matrix);
    for (i = 0; i < owner->count; i++) {
        func_001BA9C0();
        func_001BAAA0(&owner->frames[i].position.x);
        func_001BAB20(&points[i].anchor, 0);
        func_001BAC00(&points[i].up, &points[i].unknown_3c);
        func_001BAC00(&ends[0].xyz, &top);
        func_001BAC00(&ends[1].xyz, &bottom);
        func_001BAA50();
        if (flags & 1) {
            points[i].position.x = points[i].anchor.x;
            points[i].position.y = points[i].anchor.y;
            points[i].position.z = points[i].anchor.z;
            points[i].previous.x = points[i].anchor.x;
            points[i].previous.y = points[i].anchor.y;
            points[i].previous.z = points[i].anchor.z;
        }
    }
    if (!(flags & 1)) {
        Point_00015BA0 *point = points;
        point->position.x = point->anchor.x;
        point->position.y = point->anchor.y;
        point->position.z = point->anchor.z;
        point++;
        phase += 0x800;
        int angle = phase;
        for (j = 0; j < rows; j++) {
            point->position.x = point->anchor.x;
            point->position.y = point->anchor.y;
            point->position.z = point->anchor.z;
            point++;
            for (unsigned int i = 1; i < columns; point++, i++) {
                point->velocity.y -= gravity;
                func_0014C730(&point->position, &point->velocity, drag);
                float length = func_0014C6B0(&point->velocity);
                angle += func_0014C690(func_0014C2D0() * 16384.0f);
                float amount = func_0014C620(angle) * i * wave * length * length;
                if (rows > 1) {
                    func_001BAC00(&normal.xyz, &point->bend);
                } else {
                    // FAKEMATCH: a dead store the compiler removes. It steers the order and registers of the copy
                    // of `up` below; retail loads z into edx, x into eax and y into ecx (0x15736-0x1573C) and
                    // stores x before y (0x15747, 0x15751). Without it x and z trade registers and y is stored
                    // first. About 270 forms without a dead store were tried.
                    way.xyz.z = 0.0f;
                    way.xyz.x = point->up.x;
                    way.xyz.y = point->up.y;
                    way.xyz.z = point->up.z;
                    if (way.xyz.z != 0.0f) {
                        normal.xyz.x = 1.0f;
                        normal.xyz.y = 1.0f;
                        normal.xyz.z = -(way.xyz.y + way.xyz.x) / way.xyz.z;
                    } else if (way.xyz.y != 0.0f) {
                        normal.xyz.z = 1.0f;
                        normal.xyz.x = 1.0f;
                        normal.xyz.y = -(way.xyz.x + way.xyz.z) / way.xyz.y;
                    } else {
                        normal.xyz.z = 1.0f;
                        normal.xyz.y = 1.0f;
                        normal.xyz.x = -(way.xyz.y + way.xyz.z) / way.xyz.x;
                    }
                    func_0014C410(&normal.xyz, &normal.xyz);
                    rotation.axis.x = way.xyz.x;
                    rotation.axis.y = way.xyz.y;
                    rotation.axis.z = way.xyz.z;
                    rotation.angle = func_0014C690(func_0014C2D0() * 32768.0f);
                    func_001BAA00();
                    func_001BAC70(&rotation);
                    func_001BAC00(&normal.xyz, &normal.xyz);
                    func_001BAA50();
                }
                func_0014C730(&point->position, &normal.xyz, amount);
                func_0014C4C0(&offset.xyz, &point->anchor, &point->position);
                func_0014C730(&point->position, &offset.xyz, stiffness);
                if (j == 0)
                    func_0014C730(&point->position, &ends[0].xyz, length * pull);
                else if (j == rows - 1)
                    func_0014C730(&point->position, &ends[1].xyz, length * pull);
            }
        }
        point = &points[1];
        for (j = 0; j < rows; j++) {
            for (unsigned int i = 0; i < columns - 1; point++, i++) {
                func_0014C4C0(&offset.xyz, &point[1].position, &point->position);
                float length = point[1].length;
                func_0014C5C0(&offset.xyz, &offset.xyz, length);
                func_0014C300(&point[1].position, &point->position, &offset.xyz);
            }
            point++;
        }
        point = &points[1];
        for (j = 0; j < rows - 1; j++) {
            point++;
            for (unsigned int i = 1; i < columns; point++, i++) {
                func_0014C4C0(&offset.xyz, &point[columns].position, &point->position);
                float distance = func_0014C460(&offset.xyz, &offset.xyz);
                if (distance != 0.0f) {
                    float half = (distance - point->rest) * 0.5f;
                    func_0014C730(&point->position, &offset.xyz, half);
                    func_0014C730(&point[columns].position, &offset.xyz, -half);
                }
            }
        }
        for (unsigned int k = 0; k < sphereCount; k++) {
            Frame_00015BA0 *frame = &owner->frames[1];
            point = &points[1];
            for (j = 0; j < rows; j++) {
                point++;
                frame++;
                for (unsigned int i = 1; i < columns; point++, frame++, i++) {
                    float reach = frame->radius + spheres[k].radius;
                    if (func_0014C530(&point->position, &spheres[k].centre) < reach) {
                        func_0014C4C0(&offset.xyz, &point->position, &spheres[k].centre);
                        func_0014C5C0(&offset.xyz, &offset.xyz, reach);
                        func_0014C300(&point->position, &spheres[k].centre, &offset.xyz);
                    }
                }
            }
        }
        point = points;
        for (i = 0; i < owner->count; point++, i++) {
            func_0014C4C0(&point->velocity, &point->position, &point->previous);
            point->previous.x = point->position.x;
            point->previous.y = point->position.y;
            point->previous.z = point->position.z;
        }
    } else {
        flags &= ~1;
    }
    sphereCount = 0;
}
