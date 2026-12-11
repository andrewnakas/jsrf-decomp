/* fuzzy: 77.8 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Box_00017CC0 {
    Vector3 min;
    Vector3 max;
};

struct Shape_000EC910 {
    int unknown_00;
    unsigned int first;
    char unknown_08[0xc];
    unsigned int second;
    char unknown_18[0xc];
};

struct Item_00016260 {
    int mask;
    int value;
    Box_00017CC0 box;
    Shape_000EC910 shape;
};

struct Sphere_000EC910 {
    Vector3 center;
    float radius;
};

struct Model_00018260;
struct Hit_00018260;

struct Contact_000C4A90 {
    char unknown_00[0x2c];
    Vector3 point;
    char unknown_38[0x10];
    Vector3 normal;
    char unknown_54[4];
};

struct Other_000CA1C0 {
    char unknown_00[0x50];
    Vector3 point;
    char unknown_5c[0x10];
    Vector3 normal;
    char unknown_78[0xc];
};

struct Hits_000C4C60 {
    Contact_000C4A90 *contacts;
    unsigned int count;
    Other_000CA1C0 *others;
    unsigned int otherCount;
};

struct Object_00016200 {
    int func_000194B0(Hits_000C4C60 *hits, Contact_000C4A90 **nearest);
    int func_0001BE50(Model_00018260 *model, Vector3 *from, Vector3 *to, float radius, Hit_00018260 *hit, int mask,
                      int flag, int limit);
};

extern Object_00016200 data_0022FCE8;

void __fastcall func_0014C730(Vector3 *out, Vector3 *normal, float scale);

struct Object_000C7910 {
    char unknown_00[0x48];
    Vector3 oldPosition;
    char unknown_54[0x3c];
    unsigned int flags;
    char unknown_94[0x3c];
    Vector3 position;
    char unknown_dc[0x20];
    Vector3 push;

    void func_000CA1C0(Item_00016260 *item, Sphere_000EC910 *sphere);
};

// Sweeps the sphere from oldPosition+radius.y to position+radius.y against item->shape via func_0001BE50; on hit,
// selects the nearest contact with func_000194B0, shifts its point along its normal by sphere->radius + 1.0f via
// func_0014C730, updates position.x and position.z, stores the normal at push (0xfc), and sets flag 0x200.
void Object_000C7910::func_000CA1C0(Item_00016260 *item, Sphere_000EC910 *sphere)
{
    Vector3 ray[2];
    Hits_000C4C60 hits;
    ray[0] = oldPosition;
    ray[0].y += sphere->radius;
    ray[1] = position;
    ray[1].y += sphere->radius;
    if (data_0022FCE8.func_0001BE50((Model_00018260 *)&item->shape, &ray[0], &ray[1], sphere->radius,
                                   (Hit_00018260 *)&hits, 0xffff, 0, -1)) {
        Contact_000C4A90 *nearest;
        Vector3 out;
        Vector3 *point;
        Vector3 *normal;
        if (!data_0022FCE8.func_000194B0(&hits, &nearest)) {
            point = &nearest->point;
            normal = &nearest->normal;
            out = *point;
            func_0014C730(&out, normal, sphere->radius + 1.0f);
        } else {
            Other_000CA1C0 *other = (Other_000CA1C0 *)nearest;
            point = &other->point;
            normal = &other->normal;
            out = *point;
            func_0014C730(&out, normal, sphere->radius + 1.0f);
        }
        position.z = out.z;
        position.x = out.x;
        push.x = normal->x;
        push.y = normal->y;
        push.z = normal->z;
        flags |= 0x200;
    }
}
