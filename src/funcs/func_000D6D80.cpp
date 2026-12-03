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

// What func_000C1B30 finds: a face with its point at 0x2c, an edge with its point at 0x50.
struct Contact_000C4A90 {
    char unknown_00[0x2c];
    Vector3 point;
};

struct Edge_000D1D30 {
    char unknown_00[0x50];
    Vector3 point;
};

// A face func_000CD720 finds (0x58 bytes): the point on it at 0x3c.
struct Face_000D6D80 {
    char unknown_00[0x3c];
    Vector3 point;
    char unknown_48[0x10];
};

// A wall func_000CD720 finds (0x84 bytes): the point on it at 0x60.
struct Wall_000D6D80 {
    char unknown_00[0x60];
    Vector3 point;
    char unknown_6c[0x18];
};

// What a sweep found: the faces of each kind and their counts.
struct Hits_000CD720 {
    Face_000D6D80 *faces;
    unsigned int faceCount;
    Wall_000D6D80 *walls;
    unsigned int wallCount;
};

// The shape a sphere is swept against (0x44 bytes): it has anything to test when either count is above 0. The word
// at 0x30 of the last shape is what the behaviour reads at 0x22c.
struct Shape_000EC910 {
    int unknown_00;
    unsigned int first;
    char unknown_08[0xc];
    unsigned int second;
    char unknown_18[0x18];
    int value_30;
    char unknown_34[0x10];
};

extern "C" void *memset(void *destination, int value, unsigned int size);

struct Sphere_000EC910;

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// Object 0xe8.
struct Object_000607B0 {
    int func_000651E0(int kind, void *data, Vector3 *direction);
    void func_000606C0(int key, Vector3 *value);
    void func_00060810(int key);
};

struct Object_00016200 {
    int func_0001B5C0(Shape_000EC910 *shape, Sphere_000EC910 *sphere, int radius, int *hit, int mask, int limit);
};

extern Object_00016200 data_0022FCE8;

struct Object_00157F10 {
    int func_000C1B30(Vector3 *push, Hits_000CD720 *hits, void **nearest, unsigned int mask);
    void func_000C1E60();
    void func_000C1F20(Angles_000C1300 *angles, Vector3 *direction, int step);
};

extern Object_00157F10 *data_00257CE8;

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C460(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C730(Vector3 *target, Vector3 *direction, float scale);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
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

// The node part of the object a behaviour serves.
struct Node {
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);

    char unknown_00[0x28];
    Node *child;
};

// The object a behaviour serves (at 0x4): its position at 0x44, angles at 0x50, speed at 0x5c, lift at 0x60 and flags
// at 0xa4.
struct Object_000C5B50 {
    char unknown_00[0x44];
    Vector3 position;
    Angles_000C1300 angles;
    float speed;
    float lift;
    char unknown_64[0x40];
    unsigned int flags;

    int func_000C5B10(int message, void *data);
    void func_000C5B40(int id, void *position);
    void func_000C5B50(int *handle);
    int func_000C5B70(int handle);
    void func_000C5AD0(int amount);
};

// The behaviour's settings (at 0x30): the highest a foot may stand at 0x8 and the turn step at 0x1c.
struct Settings_000D6D80 {
    char unknown_00[8];
    float height;
    char unknown_0c[0x10];
    int step;
};

// The base of the behaviours the factories of the table at 0x215D68 build.
struct Object_000CD1E0 {
    virtual void func_000D7880() = 0;

    Object_000C5B50 *owner;
    int state;
};

// The behaviour func_000D6350 builds.
struct Object_000D6350 : Object_000CD1E0 {
    virtual void func_000D7880();

    char unknown_00c[4];
    int value_10;
    Vector3 position;
    Vector3 velocity;
    char unknown_02c[4];
    Settings_000D6D80 *settings;
    char unknown_034[0x74];
    float heights[4];
    char unknown_0b8[0x30];
    float fall;
    char unknown_0ec[0x44];
    Shape_000EC910 shapes[4];
    char unknown_240[4];
    Vector3 spheres[4];
    Vector3 feet[4];
    char unknown_2a4[0x18];
    int keys[4];
    char unknown_2cc[4];
    int handles[4];

    void func_000D6D80();
};

// While the owner moves, lifts or has flag 0x1000000: sweeps the four foot spheres (radius 5) and stands each foot
// that finds ground (mask 0x413) on it, between 0 and the settings' height up. A foot touching a wall (mask 0x2c,
// func_000C1B30) keeps its key 0x35 effect of object 0xe8 and its owner handle there, and collects the push out of
// it; others drop both. Feet that find nothing fall from their resting point (by up to 2.31). The pairs (0, 1) and
// (2, 3) are levelled against each other; with no foot down the owner starts falling (flag 0x80, from the height kept
// at 0xe8) and after a fall of 50 lands hard (flag 0x2000). The body goes half way between the pairs' middles, pushed
// by the longest push (the others added by how little they agree with it); with 0x22c set it goes to state 4. The
// owner is moved there, turned toward the pairs' axis and rolled by the slope across the back pair.
void Object_000D6350::func_000D6D80()
{
    if (owner->speed != 0.0f || owner->lift != 0.0f || (owner->flags & 0x1000000)) {
        Vector3 pushes[4];
        unsigned int count = 0;
        Vector3 points[4];
        int found[4];
        for (unsigned int i = 0; i < 4; i++) {
            found[i] = 0;
            void *nearest;
            Hits_000CD720 hits;
            if ((shapes[i].first > 0 || shapes[i].second > 0)
                && data_0022FCE8.func_0001B5C0(&shapes[i], (Sphere_000EC910 *)&spheres[i], 0x40a00000, (int *)&hits,
                                               0xffff, -1)) {
                int wall = ((Object_000CD720 *)this)->func_000CD720(&hits, &nearest, 0x413);
                if (nearest) {
                    float height;
                    if (!wall) {
                        Face_000D6D80 *face = (Face_000D6D80 *)nearest;
                        func_0014C300(&points[i], &feet[i], &face->point);
                        height = face->point.y;
                    } else {
                        Wall_000D6D80 *other = (Wall_000D6D80 *)nearest;
                        func_0014C300(&points[i], &feet[i], &other->point);
                        height = other->point.y;
                    }
                    found[i] = 1;
                    if (height >= 0.0f) {
                        heights[i] = height;
                    } else {
                        heights[i] = 0.0f;
                    }
                    if (heights[i] > settings->height) {
                        heights[i] = settings->height;
                    }
                }
                wall = data_00257CE8->func_000C1B30(&pushes[count], &hits, &nearest, 0x2c);
                if (nearest) {
                    Vector3 *point = &((Contact_000C4A90 *)nearest)->point;
                    if (wall) {
                        point = &((Edge_000D1D30 *)nearest)->point;
                    }
                    if (keys[i] >= 0) {
                        Object_000607B0 *object = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
                        if (object && point) {
                            object->func_000606C0(keys[i], point);
                        }
                    } else {
                        Object_000607B0 *object = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
                        if (object) {
                            keys[i] = object->func_000651E0(0x35, point, 0);
                        }
                    }
                    if (owner->func_000C5B70(handles[i])) {
                        owner->func_000C5B40(handles[i], point);
                    } else {
                        handles[i] = owner->func_000C5B10(0x1f, point);
                    }
                    count++;
                } else {
                    if (keys[i] >= 0) {
                        Object_000607B0 *object = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
                        if (object) {
                            object->func_00060810(keys[i]);
                        }
                        keys[i] = 0;
                    }
                    owner->func_000C5B50(&handles[i]);
                }
            }
            if (!found[i]) {
                points[i] = feet[i];
                points[i].y = points[i].y + heights[i];
                heights[i] -= settings->height;
                if (heights[i] < -2.3148148f) {
                    heights[i] = -2.3148148f;
                }
                if (keys[i] >= 0) {
                    Object_000607B0 *object = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
                    if (object) {
                        object->func_00060810(keys[i]);
                    }
                    keys[i] = 0;
                }
                owner->func_000C5B50(&handles[i]);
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
            owner->flags &= ~0x80;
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
            owner->flags &= ~0x80;
        } else if (!found[2] && !found[3]) {
            if (!found[0] && !found[1]) {
                float middle = (points[0].y + points[1].y) * 0.5f;
                double half = (points[2].y - points[3].y) * 0.5f;
                points[0].y = middle + half;
                points[1].y = middle - half;
                if (owner->flags & 0x80) {
                    if (fall - points[0].y > 50.0f) {
                        owner->flags |= 0x2000;
                        owner->func_000C5AD0(1);
                        data_00257CE8->func_000C1E60();
                        Node *node = (Node *)owner;
                        if (node) {
                            node->func_00011BE0(node);
                            node->func_00011C20(node->child);
                        }
                    }
                } else {
                    owner->flags |= 0x80;
                    fall = points[0].y;
                }
            } else {
                float middle = (points[3].y + points[2].y) * 0.5f;
                double half = (points[0].y - points[1].y) * 0.5f;
                points[2].y = middle + half;
                points[3].y = middle - half;
                owner->flags &= ~0x80;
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
            owner->flags &= ~0x80;
        }
        Vector3 back;
        Vector3 front;
        func_0014C8B0(&back, &points[2], &points[3], 0.5f);
        func_0014C8B0(&front, &points[0], &points[1], 0.5f);
        func_0014C8B0(&position, &front, &back, 0.5f);
        func_0014C500(&front, &back);
        if (count > 0) {
            float longest = 0.0f;
            unsigned int best = 0;
            unsigned int j;
            for (j = 0; j < count; j++) {
                float length = func_0014C6B0(&pushes[j]);
                if (length > longest) {
                    longest = length;
                    best = j;
                }
            }
            Vector3 *main = &pushes[best];
            Vector3 axis;
            func_0014C410(&axis, main);
            for (j = 0; j < count; j++) {
                if (j != best) {
                    Vector3 other;
                    func_0014C410(&other, &pushes[j]);
                    float dot = func_0014C800(&other, &axis);
                    float scale;
                    if (dot > 0.0f) {
                        scale = 1.0f - dot;
                    } else {
                        scale = 1.0f;
                    }
                    func_0014C730(main, &pushes[j], scale);
                }
            }
            func_0014C340(&position, main);
        }
        if (shapes[3].value_30 && state != 4) {
            state = 4;
            value_10 = 0;
        }
        func_0014C4C0(&velocity, &position, &owner->position);
        if (func_0014C460(&velocity, &velocity) <= 0.0f) {
            memset(&velocity, 0, sizeof velocity);
        }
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
