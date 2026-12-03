struct Vector3 {
    float x;
    float y;
    float z;
};

// An axis and an angle (func_001BAC70 reads the angle at 0xc).
struct Rotation_000D2B90 {
    Vector3 axis;
    int angle;
};

// What func_00018260 casts a ray through: two counts, at +0x4 and +0x14.
struct Model_00018260 {
    void *unknown_00;
    unsigned int count;
    char unknown_08[0xc];
    unsigned int unknown_14;
    char unknown_18[0xc];
};

// A contact func_000194B0 picks: a face's point at 0x2c and normal at 0x48, an edge's at 0x50 and 0x6c.
struct Contact_000C4A90 {
    char unknown_00[0x2c];
    Vector3 point;
    char unknown_38[0x10];
    Vector3 normal;
};

struct Edge_000D1D30 {
    char unknown_00[0x50];
    Vector3 point;
    char unknown_5c[0x10];
    Vector3 normal;
};

struct Hits_000C4C60;

struct Hit_00018260 {
    Contact_000C4A90 *faces;
    unsigned int faceCount;
    Contact_000C4A90 *edges;
    unsigned int edgeCount;
};

struct Object_00016200 {
    int func_00018260(Model_00018260 *model, Vector3 *from, Vector3 *to, Hit_00018260 *hit, int mask, int flags);
    int func_000194B0(Hits_000C4C60 *hits, Contact_000C4A90 **nearest);
    int func_0001BE50(Model_00018260 *model, Vector3 *from, Vector3 *to, float radius, Hit_00018260 *hit, int mask,
                      int argument, int flags);
};

extern Object_00016200 data_0022FCE8;

struct Object_000607B0 {
    int func_000651E0(int kind, void *data, Vector3 *direction);
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_00047470 {
    void func_00047970(void *data, int argument);
    void func_000480C0(unsigned int index);
};

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC70(Rotation_000D2B90 *rotation);
void __fastcall func_001BB330(int angle);
void __fastcall func_0014C730(Vector3 *target, Vector3 *direction, float scale);
float __fastcall func_0014C460(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);

extern Vector3 data_002168E8;
extern Vector3 data_00216900;

// The object a behaviour serves (at 0x4): its position at 0x44, heading at 0x54, speed at 0x5c, lift at 0x60 and
// flags at 0xa4.
struct Object_000C5B50 {
    char unknown_00[0x44];
    Vector3 position;
    int pitch;
    int heading;
    char unknown_58[4];
    float speed;
    float lift;
    char unknown_64[0x40];
    unsigned int flags;
};

// The class whose table is at 0x1CE450 (constructor func_000D27F0): the position at 0x14, the ground normal at 0x50,
// the path's points from 0x90 with the count at 0xeb8, the rotation at 0xec4, the contact at 0xed4, its models at
// 0xef4, the ray at 0xf60 and the throw's ends at 0xfcc and 0xfd8.
struct Object_000D27F0 {
    char unknown_000[4];
    Object_000C5B50 *owner;
    int state;
    char unknown_00c[8];
    Vector3 position;
    char unknown_020[0x30];
    Vector3 normal;
    char unknown_05c[0x24];
    unsigned int frame;
    char unknown_084[0xc];
    Vector3 points[300];
    Vector3 point_ea0;
    Vector3 point_eac;
    int count_eb8;
    char unknown_ebc[8];
    Rotation_000D2B90 rotation;
    Vector3 contact;
    char unknown_ee0[0x14];
    Object_00047470 **models;
    char unknown_ef8[0x18];
    void *data_f10;
    char unknown_f14[0x4c];
    Model_00018260 ray;
    char unknown_f84[0x48];
    Vector3 from_fcc;
    Vector3 to_fd8;

    void func_000D1D30();
};

// Run by slot 1 first. In states 4 and 14 a sphere of 4 swept from 0xfcc to 0xfd8 (func_0001BE50) that meets a face
// or edge puts the last point 5 off it along its normal, keeps the normal at 0x50 and the contact at 0xed4; then
// with the owner's flag 0x2000000 it sets 0x4000000 and tells node 0xe8 (kind 0x4a), else the direction at 0xea0 is
// mirrored off the normal while that leaves any length. Out of state 5, when the owner moves, lifts or falls, a ray
// from 2 above the owner to the position lands it on the nearest face or edge (the lift cleared unless flag
// 0x1000000, bit 0x80 cleared); without a hit the lift falls by 1/18 down to -25/18 with bit 0x80 set. The owner
// takes the position; with its flag 0x8000000 model 1 is posed at it and the first point and direction are set.
void Object_000D27F0::func_000D1D30()
{
    if (state == 4 || state == 0xe) {
        if (ray.count > 0 || ray.unknown_14 > 0) {
            Hit_00018260 hits;
            if (data_0022FCE8.func_0001BE50(&ray, &from_fcc, &to_fd8, 4.0f, &hits, 0xffff, 0, -1)) {
                Contact_000C4A90 *nearest;
                if (!data_0022FCE8.func_000194B0((Hits_000C4C60 *)&hits, &nearest)) {
                    Contact_000C4A90 *face = nearest;
                    points[count_eb8 - 1] = face->point;
                    func_0014C730(&points[count_eb8 - 1], &face->normal, 5.0f);
                    normal = face->normal;
                    contact = face->point;
                } else {
                    Edge_000D1D30 *edge = (Edge_000D1D30 *)nearest;
                    points[count_eb8 - 1] = edge->point;
                    func_0014C730(&points[count_eb8 - 1], &edge->normal, 5.0f);
                    normal = edge->normal;
                    contact = edge->point;
                }
                if (owner->flags & 0x2000000) {
                    owner->flags |= 0x4000000;
                    Object_000607B0 *object = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
                    if (object) {
                        object->func_000651E0(0x4a, &contact, 0);
                    }
                } else {
                    Vector3 way = point_ea0;
                    func_0014C730(&way, &normal, func_0014C800(&way, &normal) * -2.0f);
                    if (func_0014C460(&way, &way) > 0.0f) {
                        point_ea0.x = way.x;
                        point_ea0.y = way.y;
                        point_ea0.z = way.z;
                    }
                }
            }
        }
    } else if (state != 5) {
        if ((owner->flags & 0x80) || owner->speed != 0.0f || owner->lift != 0.0f) {
            int landed = 0;
            if (ray.count > 0 || ray.unknown_14 > 0) {
                Vector3 ends[2];
                ends[0] = owner->position;
                ends[0].y += 2.0f;
                ends[1] = position;
                Hit_00018260 hits;
                if (data_0022FCE8.func_00018260(&ray, &ends[0], &ends[1], &hits, 0xffff, -1)) {
                    Contact_000C4A90 *nearest;
                    if (!data_0022FCE8.func_000194B0((Hits_000C4C60 *)&hits, &nearest)) {
                        position = nearest->point;
                    } else {
                        position = ((Edge_000D1D30 *)nearest)->point;
                    }
                    if (!(owner->flags & 0x1000000)) {
                        owner->lift = 0.0f;
                    }
                    owner->flags &= ~0x80;
                    landed = 1;
                }
            }
            if (!landed) {
                owner->lift -= 1.0f / 18;
                if (owner->lift < -25.0f / 18) {
                    owner->lift = -25.0f / 18;
                }
                owner->flags |= 0x80;
            }
        }
    }
    owner->position = position;
    if (owner->flags & 0x8000000) {
        func_001BAA00();
        func_001BAAA0(&owner->position.x);
        func_001BAC70(&rotation);
        func_001BB330(owner->heading + 0x8000);
        models[1]->func_00047970(data_f10, 0);
        models[1]->func_000480C0(frame);
        func_001BAB20(&points[0], &data_00216900);
        func_001BAC00(&point_eac, &data_002168E8);
        func_001BAA50();
    }
}
