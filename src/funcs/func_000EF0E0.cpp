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

// A face func_000CD720 finds (0x58 bytes): the point on it at 0x3c.
struct Face_000EF0E0 {
    char unknown_00[0x3c];
    Vector3 point;
    char unknown_48[0x10];
};

// A wall func_000CD720 finds (0x84 bytes): the point on it at 0x60.
struct Wall_000EF0E0 {
    char unknown_00[0x60];
    Vector3 point;
    char unknown_6c[0x18];
};

// What a sweep found: the faces of each kind and their counts.
struct Hits_000CD720 {
    Face_000EF0E0 *faces;
    unsigned int faceCount;
    Wall_000EF0E0 *walls;
    unsigned int wallCount;
};

// The shape a sphere is swept against (0x44 bytes): it has anything to test when either count is above 0.
struct Shape_000EC910 {
    int unknown_00;
    unsigned int first;
    char unknown_08[0xc];
    unsigned int second;
    char unknown_18[0x2c];
};

struct Sphere_000EC910;

struct Object_00016200 {
    int func_0001B5C0(Shape_000EC910 *shape, Sphere_000EC910 *sphere, int radius, int *hit, int mask, int limit);
};

extern Object_00016200 data_0022FCE8;

struct Object_00157F10 {
    void func_000C1F20(Angles_000C1300 *angles, Vector3 *direction, int step);
};

extern Object_00157F10 *data_00257CE8;

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C300(Vector3 *out, const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C340(Vector3 *vector, const Vector3 *offset);
void __fastcall func_0014C370(Vector3 *out, const Vector3 *in, float scale);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *from, const Vector3 *to);
void __fastcall func_0014C500(Vector3 *vector, const Vector3 *other);
void __fastcall func_0014C5C0(Vector3 *out, const Vector3 *in, float scale);
float __fastcall func_0014C6B0(const Vector3 *vector);
void __fastcall func_0014C8B0(Vector3 *out, const Vector3 *from, const Vector3 *to, float amount);
int func_0014C7D0(float x, float z);

// Called with the behaviour itself in ecx; it does not use it.
struct Object_000CD720 {
    int func_000CD720(Hits_000CD720 *hits, void **nearest, unsigned int mask);
};

// The object a behaviour serves (at 0x4): its position at 0x44, angles at 0x50, speed at 0x5c and lift at 0x60.
struct Object_000C5B50 {
    char unknown_00[0x44];
    Vector3 position;
    Angles_000C1300 angles;
    float speed;
    float lift;
};

// The behaviour's settings (at 0x30): the highest a foot may stand at 0x8 and the turn step at 0x1c.
struct Settings_000EF0E0 {
    char unknown_00[8];
    float height;
    char unknown_0c[0x10];
    int step;
};

// The class whose table is at 0x1CEFAC (constructor func_000EDC30).
struct Object_000EDC30 {
    virtual void func_000CD1E0();

    Object_000C5B50 *owner;
    char unknown_008[0xc];
    Vector3 position;
    Vector3 velocity;
    char unknown_02c[4];
    Settings_000EF0E0 *settings;
    char unknown_034[0x74];
    float heights[4];
    char unknown_0b8[0x8c];
    Shape_000EC910 shapes[4];
    char unknown_254[0x94];
    Vector3 spheres[4];
    Vector3 feet[4];

    void func_000EF0E0();
};

// While the owner moves or lifts: sweeps the four foot spheres (radius 8) and stands each foot that finds ground
// (mask 0x413) on it, at most the settings' height up; summing the walls' and faces' points of mask 0x24. Feet that
// find nothing fall from their resting point (by up to 2.31). The pairs (0, 1) and (2, 3) are then levelled against
// each other, the body put 3/8 of the way between their middles (pushed by the mean of the sum, at most 2.78 long),
// the owner moved there, turned toward the pairs' axis and rolled by the slope across the back pair.
void Object_000EDC30::func_000EF0E0()
{
    if (owner->speed != 0.0f || owner->lift != 0.0f) {
        Vector3 sum = {0.0f};
        unsigned int count = 0;
        Vector3 points[4];
        int found[4];
        Hits_000CD720 hits;
        for (unsigned int i = 0; i < 4; i++) {
            found[i] = 0;
            void *nearest;
            if ((shapes[i].first > 0 || shapes[i].second > 0)
                && data_0022FCE8.func_0001B5C0(&shapes[i], (Sphere_000EC910 *)&spheres[i], 0x41000000, (int *)&hits,
                                               0xffff, -1)) {
                int wall = ((Object_000CD720 *)this)->func_000CD720(&hits, &nearest, 0x413);
                if (nearest) {
                    float height;
                    if (!wall) {
                        Face_000EF0E0 *face = (Face_000EF0E0 *)nearest;
                        func_0014C300(&points[i], &feet[i], &face->point);
                        height = face->point.y;
                    } else {
                        Wall_000EF0E0 *other = (Wall_000EF0E0 *)nearest;
                        func_0014C300(&points[i], &feet[i], &other->point);
                        height = other->point.y;
                    }
                    heights[i] = height;
                    found[i] = 1;
                    if (height > settings->height) {
                        heights[i] = settings->height;
                    }
                }
                wall = ((Object_000CD720 *)this)->func_000CD720(&hits, &nearest, 0x24);
                if (nearest) {
                    if (!wall) {
                        func_0014C340(&sum, &((Face_000EF0E0 *)nearest)->point);
                    } else {
                        func_0014C340(&sum, &((Wall_000EF0E0 *)nearest)->point);
                    }
                    count++;
                }
            }
            if (!found[i]) {
                points[i] = feet[i];
                points[i].y = heights[i] + points[i].y;
                heights[i] -= settings->height;
                if (heights[i] < -2.3148148f) {
                    heights[i] = -2.3148148f;
                }
            }
        }
        if (found[2] && found[3]) {
            float slope = points[2].y - points[3].y;
            if (found[0]) {
                if (found[1] && slope >= 0.0f) {
                    points[0].y = points[1].y + slope;
                } else {
                    points[1].y = points[0].y - slope;
                }
            } else if (found[1]) {
                points[0].y = points[1].y + slope;
            } else {
                float middle = (points[0].y + points[1].y) * 0.5f;
                double half = slope * 0.5f;
                points[0].y = middle + half;
                points[1].y = middle - half;
            }
        } else if (found[0] && found[1]) {
            float slope = points[0].y - points[1].y;
            if (found[2]) {
                points[3].y = points[2].y - slope;
            } else if (found[3]) {
                points[2].y = slope + points[3].y;
            } else {
                float middle = (points[3].y + points[2].y) * 0.5f;
                double half = slope * 0.5f;
                points[2].y = middle + half;
                points[3].y = middle - half;
            }
        } else if (!found[2] && !found[3]) {
            if (!found[0] && !found[1]) {
                float middle = (points[0].y + points[1].y) * 0.5f;
                double half = (points[2].y - points[3].y) * 0.5f;
                points[0].y = middle + half;
                points[1].y = middle - half;
            } else {
                float middle = (points[3].y + points[2].y) * 0.5f;
                double half = (points[0].y - points[1].y) * 0.5f;
                points[2].y = middle + half;
                points[3].y = middle - half;
            }
        } else {
            float slope = points[2].y - points[3].y;
            if (found[0]) {
                points[1].y = points[0].y - slope;
            } else if (found[1]) {
                points[0].y = slope + points[1].y;
            } else {
                float middle = (points[0].y + points[1].y) * 0.5f;
                double half = slope * 0.5f;
                points[0].y = middle + half;
                points[1].y = middle - half;
            }
        }
        Vector3 back;
        Vector3 front;
        func_0014C8B0(&back, &points[2], &points[3], 0.5f);
        func_0014C8B0(&front, &points[0], &points[1], 0.5f);
        func_0014C8B0(&position, &front, &back, 0.375f);
        func_0014C500(&front, &back);
        if (count > 0) {
            func_0014C370(&sum, &sum, 1.0f / count);
            if (func_0014C6B0(&sum) > 2.7777777f) {
                func_0014C5C0(&sum, &sum, 2.7777777f);
            }
            func_0014C340(&position, &sum);
        }
        func_0014C4C0(&velocity, &position, &owner->position);
        owner->lift = position.y - owner->position.y;
        if (owner->lift > 0.0f) {
            owner->lift = 0.0f;
        }
        if (owner->lift < -2.3148148f) {
            owner->lift = -2.3148148f;
        }
        owner->position = position;
        data_00257CE8->func_000C1F20(&owner->angles, &front, settings->step);
        Vector3 across;
        func_0014C4C0(&across, &points[2], &points[3]);
        func_001BAA00();
        func_001BB2E0(-owner->angles.x);
        func_001BB330(-owner->angles.y);
        func_001BAC00(&across, &across);
        func_001BAA50();
        owner->angles.z = -func_0014C7D0(across.y, across.x);
    }
}
