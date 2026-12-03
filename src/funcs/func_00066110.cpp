struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment_0006F8C0 {
    Vector3 start;
    float unknown_0c;
    Vector3 direction;
    float unknown_1c;
    Vector3 end;
};

struct Triangle_0006F8C0 {
    Vector3 point;
    float distance;
    Vector3 normal;
    char unknown_1c[0x14];
};

struct Cell_000A6DC0 {
    Vector3 points[6];
    Vector3 normals[6];
};

int func_0004A6F0(Vector3 *point, Cell_000A6DC0 *cell);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
int __fastcall func_0014C100(Vector3 *out, const Segment_0006F8C0 *segment, const Triangle_0006F8C0 *triangle);
int __fastcall func_0014B800(const Segment_0006F8C0 *segment, const Vector3 *point);
int __fastcall func_0014BCB0(const Triangle_0006F8C0 *triangle, const Vector3 *point);

struct Zone_00066110 {
    unsigned int type;
    char unknown_04[4];
    Triangle_0006F8C0 tri0;
    Triangle_0006F8C0 tri1;
    Triangle_0006F8C0 tri2;
    Triangle_0006F8C0 tri3;
    int values[32];
    Cell_000A6DC0 cell;
};

struct Group_00066110 {
    int slot;
    char unknown_04[4];
    Zone_00066110 *zones;
    unsigned int count;
    char unknown_10[4];
    Group_00066110 *next;
};

struct Actor_00066110 {
    int slot;
    int value;
    Vector3 position;
    Segment_0006F8C0 segment;
    char unknown_40[8];
    Actor_00066110 *next;
};

struct Object_00039A10 {
    char unknown_00[4];
    Group_00066110 *groups;
    char unknown_08[4];
    Actor_00066110 *actors;
    char unknown_10[4];
    int table[32];

    void func_00066110();
};

// Clears the 32-slot table at +0x14, records each actor's value at its slot, and updates every other group's zones:
// type 0 zones test four portal triangles against the actor's segment and normal direction, while types 1 and 2 test
// containment in the 6-plane cell via func_0004A6F0.
void Object_00039A10::func_00066110()
{
    for (int i = 0; i < 32; i++) {
        table[i] = -1;
    }

    for (Actor_00066110 *actor = actors; actor; actor = actor->next) {
        table[actor->slot] = actor->value;
        for (Group_00066110 *group = groups; group; group = group->next) {
            if (actor->slot == group->slot) {
                continue;
            }
            for (unsigned int i = 0; i < group->count; i++) {
                Zone_00066110 *zone = &group->zones[i];
                switch (zone->type) {
                case 0: {
                    Vector3 point;
                    if (func_0014C100(&point, &actor->segment, &zone->tri0) &&
                        func_0014B800(&actor->segment, &point) && func_0014BCB0(&zone->tri0, &point)) {
                        if (func_0014C800(&actor->segment.direction, &zone->tri0.normal) < 0.0f) {
                            zone->values[actor->slot] = actor->value;
                        } else {
                            zone->values[actor->slot] = -1;
                        }
                    }
                    if (func_0014C100(&point, &actor->segment, &zone->tri1) &&
                        func_0014B800(&actor->segment, &point) && func_0014BCB0(&zone->tri1, &point)) {
                        if (func_0014C800(&actor->segment.direction, &zone->tri0.normal) < 0.0f) {
                            zone->values[actor->slot] = actor->value;
                        } else {
                            zone->values[actor->slot] = -1;
                        }
                    }
                    if (func_0014C100(&point, &actor->segment, &zone->tri2) &&
                        func_0014B800(&actor->segment, &point) && func_0014BCB0(&zone->tri2, &point)) {
                        if (func_0014C800(&actor->segment.direction, &zone->tri2.normal) < 0.0f) {
                            zone->values[actor->slot] = -1;
                        } else {
                            zone->values[actor->slot] = actor->value;
                        }
                    }
                    if (func_0014C100(&point, &actor->segment, &zone->tri3) &&
                        func_0014B800(&actor->segment, &point) && func_0014BCB0(&zone->tri3, &point)) {
                        if (func_0014C800(&actor->segment.direction, &zone->tri2.normal) < 0.0f) {
                            zone->values[actor->slot] = -1;
                        } else {
                            zone->values[actor->slot] = actor->value;
                        }
                    }
                    break;
                }
                case 1:
                case 2:
                    if (func_0004A6F0(&actor->position, &zone->cell)) {
                        zone->values[actor->slot] = actor->value;
                    } else {
                        zone->values[actor->slot] = -1;
                    }
                    break;
                }
            }
        }
    }
}
