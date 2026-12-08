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

extern "C" void *memset(void *destination, int value, unsigned int size);
int __fastcall func_0014B7A0(float *distance, const Sphere_000169D0 *a, const Sphere_000169D0 *b);

static inline int touches(const Sphere_000169D0 *a, const Sphere_000169D0 *b)
{
    float distance;
    return func_0014B7A0(&distance, a, b);
}

// A capsule: the two ends of its axis and its radius.
struct Capsule_00016A30 {
    Vector3 start;
    Vector3 end;
    float radius;
};

// One sphere of a collider (0x24 bytes): the shape, a point and two values that go into the contacts.
struct Part_00019C90 {
    Sphere_000169D0 sphere;
    Vector3 point;
    int first;
    int second;

    Vector3 &position() { return sphere.centre; }
};

// One capsule of a collider (0x30 bytes): the shape, a point and two values that go into the contacts.
struct Part_0001A860 {
    Capsule_00016A30 capsule;
    Vector3 point;
    int first;
    int second;

    Vector3 &position() { return capsule.start; }
};

// The parts of a collider (spheres, capsules or boxes by its list), their count and the sphere around them all.
struct Shape_0001D6D0 {
    union {
        void *parts;
        Part_00019C90 *spheres;
        Part_0001A860 *capsules;
    };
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
    Shape_0001D6D0 *shape;
    char unknown_0c[4];
    Contact_0001A860 **tail;
    int contacts;

    template <class Part>
    Part *parts()
    {
        return (Part *)shape->parts;
    }
};

float __fastcall func_0014C460(Vector3 *out, const Vector3 *in);

struct Object_00016200 {
    char unknown_00[0x58];
    int count;
    Contact_0001A860 *contacts;

    // Gives `own` a contact with `other`: the next one of +0x5c, linked at its tail and counted.
    template <class Own, class Other>
    __forceinline void add(Collider_0001D6D0 *own, unsigned int ownIndex, Collider_0001D6D0 *other,
                           unsigned int otherIndex, float depth,
                           Vector3 &direction)
    {
        *own->tail = &contacts[count];
        contacts[count].depth = depth;
        contacts[count].first = own->parts<Own>()[ownIndex].first;
        contacts[count].second = own->parts<Own>()[ownIndex].second;
        contacts[count].point = own->parts<Own>()[ownIndex].point;
        contacts[count].otherFirst = other->parts<Other>()[otherIndex].first;
        contacts[count].otherSecond = other->parts<Other>()[otherIndex].second;
        contacts[count].otherPoint = other->parts<Other>()[otherIndex].point;
        contacts[count].next = 0;
        own->tail = &contacts[count].next;
        own->contacts++;
        direction.x = other->parts<Other>()[otherIndex].position().x - own->parts<Own>()[ownIndex].position().x;
        direction.y = other->parts<Other>()[otherIndex].position().y - own->parts<Own>()[ownIndex].position().y;
        direction.z = other->parts<Other>()[otherIndex].position().z - own->parts<Own>()[ownIndex].position().z;
        if (func_0014C460(&contacts[count].normal, &direction) <= 0.0f)
            memset(&contacts[count].normal, 0, sizeof(Vector3));
        count++;
    }

    int func_00016A30(Sphere_000169D0 *sphere, Capsule_00016A30 *capsule, float *depth);
    void func_0001A0A0(Collider_0001D6D0 *a, Collider_0001D6D0 *b);
};

// Tests a sphere collider and a capsule collider that are in each other's groups: when their bounding spheres touch
// (func_0014B7A0), every sphere against every capsule (func_00016A30). For each pair that touches, each collider that
// the other one hits gets a contact (the next one of +0x5c, counted at +0x58, the last of its list) with the depth,
// both parts' values and points and the direction from its part to the other one (func_0014C460; zero when they are at
// the same place).
void Object_00016200::func_0001A0A0(Collider_0001D6D0 *a, Collider_0001D6D0 *b)
{
    if (!(a->groups & b->hits | a->hits & b->groups))
        return;
    if (!touches(&a->shape->bounds, &b->shape->bounds))
        return;
    for (unsigned int i = 0; i < a->shape->count; i++) {
        for (unsigned int j = 0; j < b->shape->count; j++) {
            float depth;
            Vector3 direction;
            if (!func_00016A30(&a->shape->spheres[i].sphere, &b->shape->capsules[j].capsule, &depth))
                continue;
            if (b->groups & a->hits)
                add<Part_00019C90, Part_0001A860>(a, i, b, j, depth, direction);
            if (a->groups & b->hits)
                add<Part_0001A860, Part_00019C90>(b, j, a, i, depth, direction);
        }
    }
}
