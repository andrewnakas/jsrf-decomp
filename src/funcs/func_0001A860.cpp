struct Vector3 {
    float x;
    float y;
    float z;
};

// A sphere: centre and radius.
struct Sphere_000169D0 {
    Vector3 centre;
    float radius;
};

// A capsule: the two ends of its axis and its radius.
struct Capsule_00016A30 {
    Vector3 start;
    Vector3 end;
    float radius;
};

extern "C" void *memset(void *destination, int value, unsigned int size);
int __fastcall func_0014B7A0(float *distance, const Sphere_000169D0 *a, const Sphere_000169D0 *b);

static inline int touches(const Sphere_000169D0 *a, const Sphere_000169D0 *b)
{
    float distance;
    return func_0014B7A0(&distance, a, b);
}

// One capsule of a collider (0x30 bytes): the shape, a point and two values that go into the contacts.
struct Part_0001A860 {
    Capsule_00016A30 capsule;
    Vector3 point;
    int first;
    int second;
};

// The parts of a collider, their count and the sphere around them all.
struct Shape_0001A860 {
    Part_0001A860 *parts;
    unsigned int count;
    Sphere_000169D0 bounds;
};

// A contact (0x3c bytes): what it touches (+0x0..+0x13), what touches it (+0x14..+0x27), the depth, the normal and
// the next contact of the same collider.
struct Contact_0001A860 {
    int otherFirst;
    int otherSecond;
    Vector3 otherPoint;
    int first;
    int second;
    Vector3 point;
    float depth;
    Vector3 normal;
    Contact_0001A860 *next;
};

// An entry of the collider lists: the groups it is in (+0x0), the groups it hits (+0x4), its shape (+0x8), the link
// its next contact goes into (+0x10) and its contact count (+0x14).
struct Collider_0001D6D0 {
    unsigned int groups;
    unsigned int hits;
    Shape_0001A860 *shape;
    char unknown_0c[4];
    Contact_0001A860 **tail;
    int contacts;
};

float __fastcall func_0014C460(Vector3 *out, const Vector3 *in);

struct Object_00016200 {
    char unknown_00[0x58];
    int count;
    Contact_0001A860 *contacts;

    // Gives `own` a contact with `other`: the next one of +0x5c, linked at its tail and counted.
    __forceinline void add(Collider_0001D6D0 *own, unsigned int ownIndex, Collider_0001D6D0 *other,
                           unsigned int otherIndex, float depth)
    {
        *own->tail = &contacts[count];
        contacts[count].depth = depth;
        contacts[count].first = own->shape->parts[ownIndex].first;
        contacts[count].second = own->shape->parts[ownIndex].second;
        contacts[count].point = own->shape->parts[ownIndex].point;
        contacts[count].otherFirst = other->shape->parts[otherIndex].first;
        contacts[count].otherSecond = other->shape->parts[otherIndex].second;
        contacts[count].otherPoint = other->shape->parts[otherIndex].point;
        own->tail = &contacts[count].next;
        own->contacts++;
        Vector3 direction;
        direction.x = other->shape->parts[otherIndex].capsule.start.x - own->shape->parts[ownIndex].capsule.start.x;
        direction.y = other->shape->parts[otherIndex].capsule.start.y - own->shape->parts[ownIndex].capsule.start.y;
        direction.z = other->shape->parts[otherIndex].capsule.start.z - own->shape->parts[ownIndex].capsule.start.z;
        if (func_0014C460(&contacts[count].normal, &direction) <= 0.0f)
            memset(&contacts[count].normal, 0, sizeof(Vector3));
        count++;
    }

    int func_00016DA0(Capsule_00016A30 *a, Capsule_00016A30 *b, float *depth);
    void func_0001A860(Collider_0001D6D0 *a, Collider_0001D6D0 *b);
};

// Tests two capsule colliders that are in each other's groups: when their bounding spheres touch (func_0014B7A0), every
// pair of their capsules (func_00016DA0). For each pair that touches, each collider that the other one hits gets a
// contact (the next one of +0x5c, counted at +0x58) with the depth, both parts' values and points and the direction
// from its part to the other one (func_0014C460; zero when they are at the same place).
void Object_00016200::func_0001A860(Collider_0001D6D0 *a, Collider_0001D6D0 *b)
{
    if (!(a->groups & b->hits | a->hits & b->groups))
        return;
    if (!touches(&a->shape->bounds, &b->shape->bounds))
        return;
    for (unsigned int i = 0; i < a->shape->count; i++) {
        for (unsigned int j = 0; j < b->shape->count; j++) {
            float depth;
            if (!func_00016DA0(&a->shape->parts[i].capsule, &b->shape->parts[j].capsule, &depth))
                continue;
            if (b->groups & a->hits)
                add(a, i, b, j, depth);
            if (a->groups & b->hits)
                add(b, j, a, i, depth);
        }
    }
}
