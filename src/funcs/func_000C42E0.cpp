struct Vector3 {
    float x;
    float y;
    float z;
};

// A link of the owner's chain at 0xd0: flags at 0x4c, the next link at 0x74.
struct Item_000C42E0 {
    char unknown_00[0x4c];
    unsigned int flags;
    char unknown_50[0x24];
    Item_000C42E0 *next;
};

// The owner at +4.
struct Owner_000C42E0 {
    char unknown_00[0x44];
    Vector3 position;
    char unknown_50[0x1c];
    int value_6c;
    char unknown_70[0x2c];
    int value_9c;
    char unknown_a0[4];
    unsigned int flags;
    char unknown_a8[0x28];
    Item_000C42E0 *first;
    char unknown_d4[0xc];
    Owner_000C42E0 *leader;
    Owner_000C42E0 *follower;
};

// The counts the machine works with.
struct Source_000C42E0 {
    int first;
    int second;
    float radius;
    char unknown_0c[8];
    int value;
};

struct Link_000C6150;
struct Object_00066980;

// The object in data_00257CE4: a list of objects per area at 0x4, its points at 0x7c, 0x88 and 0x94.
struct Object_000C1270 {
    int unknown_00;
    Link_000C6150 *lists[29];
    Object_00066980 *clock;
    Vector3 point;
    Vector3 point_88;
    Vector3 point_94;
};

extern Object_000C1270 *data_00257CE4;

// The state machine whose table is at 0x1CDDCC (constructor func_000C44D0); its slot 0 (func_000C41B0) runs entry
// `state` of the member-function table at 0x21615C.
struct Object_000C41B0 {
    int unknown_00;
    Owner_000C42E0 *owner;
    int state;
    int count;
    Item_000C42E0 *current;
    Source_000C42E0 *source;
    int step;

    void func_000C42E0();
};

// True when the point (x, z) lies within `radius` of the origin.
static inline bool Within(float x, float z, float radius)
{
    return radius * radius >= x * x + z * z;
}

// Entry 3: walks the owner's chain one link per `second` steps, marking each link with flag 0x40; a leaderless
// owner whose count ran out starts a new pass, and drops flag 2 (with its followers) once it leaves the radius.
void Object_000C41B0::func_000C42E0()
{
    Owner_000C42E0 *owner = this->owner;
    unsigned int flags = owner->flags;
    if ((flags & 0x10) || !(flags & 2)) {
        state = 0;
        owner->flags &= ~2;
        return;
    }
    if (owner->leader == 0) {
        if (count >= source->first) {
            count = 0;
            owner->flags |= 0x80000000;
            this->owner->value_6c = source->value;
        }
        owner = this->owner;
        flags = owner->flags;
        if (!(flags & 0x80000000)) {
            for (Owner_000C42E0 *follower = owner->follower; follower; follower = follower->follower) {
                if (follower->flags & 0x80000000) {
                    return;
                }
            }
            if ((data_00257CE4->unknown_00 >= 0 || owner->value_9c == 8) && !(flags & 0x2000)) {
                float dx = owner->position.x - data_00257CE4->point.x;
                float dz = owner->position.z - data_00257CE4->point.z;
                if (Within(dx, dz, source->radius)) {
                    return;
                }
            }
            for (Owner_000C42E0 *other = this->owner; other; other = other->follower) {
                other->flags &= ~2;
            }
            return;
        }
    }
    if (!(flags & 0x80000000)) {
        current = owner->first;
        if (owner->leader == 0) {
            owner->value_6c = source->value;
            step = source->second;
        }
        return;
    }
    if (owner->value_6c <= 0 || current == 0) {
        owner->flags = flags & ~0x80000000;
        current = this->owner->first;
        return;
    }
    Item_000C42E0 *item = current;
    if (++step < source->second) {
        return;
    }
    step = 0;
    if (item->flags & 0x40) {
        item->flags |= 0x80000002;
        this->owner->value_6c--;
    }
    current = current->next;
    if (current) {
        return;
    }
    owner = this->owner;
    Owner_000C42E0 *follower = owner->follower;
    if (follower && (follower->flags & 0x40) && owner->value_6c > 0) {
        follower->value_6c = owner->value_6c;
        this->owner->follower->flags |= 0x8000000a;
    }
}
