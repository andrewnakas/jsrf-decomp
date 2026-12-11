/* fuzzy: 88.6 */
struct Vector3 {
    float x;
    float y;
    float z;
};

// Two corners.
struct Box_00017CC0 {
    Vector3 low;
    Vector3 high;
};

struct Item_00016260 {
    int unknown_00;
    int value;
    Box_00017CC0 box;
    int unknown_20[8];
    Item_00016260 *next;
};

// The first part of a mesh: two words at +0x1c and +0x40.
struct Part_00017F60 {
    char unknown_00[0x1c];
    int unknown_1c;
    char unknown_20[0x20];
    int unknown_40;
};

struct Mesh_00017F60 {
    Part_00017F60 *parts;
};

// A drawn mark (0x24 bytes).
struct Item_000162A0 {
    int mode;
    int flag;
    Mesh_00017F60 *mesh;
    int value;
    char unknown_10[0x14];
};

// A vertex of a deformed mesh (0x18 bytes): position and normal.
struct Vertex_00017DF0 {
    Vector3 position;
    Vector3 normal;
};

// What func_000179B0 finds by key: its vertices, a copy of them, their bounds and count.
struct Entry_000179B0 {
    int unknown_00;
    Vertex_00017DF0 *vertices;
    Vertex_00017DF0 *copies;
    char unknown_0c[4];
    Box_00017CC0 box;
    int count;
};

// The collision world (data_0022FCE8).
struct Object_00016200 {
    void func_00016260(Item_00016260 *item, int value);
    void func_000162A0(Item_000162A0 *item);
    Entry_000179B0 *func_000179B0(int key);
    void func_00017CC0(Box_00017CC0 *box, const Vector3 *points, unsigned int count);
    void func_00017D90(Box_00017CC0 *box, const Vector3 *points, unsigned int count, float radius);
    void func_00017DF0(Box_00017CC0 *box, const Vertex_00017DF0 *vertices, unsigned int count);
    void func_00019570(Mesh_00017F60 *mesh, const Mesh_00017F60 *source);
    void func_0001B4C0(int key, int value);
};

extern Object_00016200 data_0022FCE8;
extern Mesh_00017F60 data_00216958;
extern Mesh_00017F60 data_00216994;

// The object func_000128C0(0x2c) gives: a count at 0xe60.
struct Object_000D17F0 {
    char unknown_000[0xe60];
    unsigned int value_e60;
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_00047470 {
    void func_00047970(void *data, int argument);
    void func_000480C0(unsigned int index);
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_0014C730(Vector3 *target, Vector3 *direction, float scale);
void __fastcall func_0014CD50(Vector3 *out, const Vector3 *in);

// The object a behaviour serves (at 0x4): its position at 0x44, speed at 0x5c, lift at 0x60, height at 0x70 and
// flags at 0xa4.
struct Object_000C5B50 {
    char unknown_00[0x44];
    Vector3 position;
    char unknown_50[0xc];
    float speed;
    float lift;
    char unknown_64[0xc];
    float value_70;
    char unknown_74[0x30];
    unsigned int flags;
};

// The class whose table is at 0x1CE450 (constructor func_000D27F0).
struct Object_000D27F0 {
    char unknown_000[4];
    Object_000C5B50 *owner;
    int state;
    char unknown_00c[8];
    Vector3 position;
    char unknown_020[0x68];
    int value_88;
    char unknown_08c[4];
    Vector3 points[300];
    Vector3 point_ea0;
    Vector3 point_eac;
    int count_eb8;
    int next_ebc;
    char unknown_ec0[0x34];
    Object_00047470 **models;
    char unknown_ef8[0x18];
    void *data_f10;
    char unknown_f14[0x2c];
    Item_00016260 item_f40;
    Item_000162A0 item_f84;
    Item_000162A0 item_fa8;
    Vector3 from_fcc;
    Vector3 to_fd8;
    int handle_fe4;

    void func_000D17F0();
};

// Slot 0's collision upkeep. States 4 and 14 queue the item at 0xf40 with the box of radius 4 around the last two
// points (the owner's position and the last point with one point); state 5, or an owner at rest, clears its words at
// 0x24 and 0x34; otherwise the box spans 2 above the owner to the position. Below a height of 80 without the owner's
// flag 0x1000000 the mark at 0xf84 (kind 2 with 0x88 set or object 0x2c's count at 0xe60, else 16) is placed at
// part 9 of model 0 and queued; below 100 it is only placed, with 0xf90 cleared. With the owner's flag 0x8000000
// the mesh 0xfe4 takes the path's points (past the last, along 0xea0 by 0.01 a step; before the first, back from it
// along the reverse of 0xeac) and is enabled, and the mark at 0xfa8 is queued at the last point; else 0xfe4 is off.
void Object_000D27F0::func_000D17F0()
{
    if (state == 4 || state == 0xe)
    {
        if ((unsigned int)count_eb8 > 1)
        {
            from_fcc.x = points[count_eb8 - 2].x;
            from_fcc.y = points[count_eb8 - 2].y;
            from_fcc.z = points[count_eb8 - 2].z;
            to_fd8.x = points[count_eb8 - 1].x;
            to_fd8.y = points[count_eb8 - 1].y;
            to_fd8.z = points[count_eb8 - 1].z;
        }
        else
        {
            from_fcc.x = owner->position.x;
            from_fcc.y = owner->position.y;
            from_fcc.z = owner->position.z;
            to_fd8.x = points[count_eb8 - 1].x;
            to_fd8.y = points[count_eb8 - 1].y;
            to_fd8.z = points[count_eb8 - 1].z;
        }
        data_0022FCE8.func_00017D90(&item_f40.box, &from_fcc, 2, 4.0f);
        data_0022FCE8.func_00016260(&item_f40, -1);
    }
    else if (state != 5 && ((owner->flags & 0x80) || owner->speed != 0.0f || owner->lift != 0.0f))
    {
        Vector3 ends[2];
        ends[0] = owner->position;
        ends[0].y += 2.0f;
        ends[1] = position;
        data_0022FCE8.func_00017CC0(&item_f40.box, ends, 2);
        data_0022FCE8.func_00016260(&item_f40, -1);
    }
    else
    {
        item_f40.unknown_20[5] = 0;
        item_f40.unknown_20[1] = 0;
    }
    if (owner->value_70 < 80.0f && !(owner->flags & 0x1000000))
    {
        int lit = value_88;
        if (!lit)
        {
            Object_000D17F0 *object = (Object_000D17F0 *)data_0022FCE0->func_000128C0(0x2c);
            if (object && object->value_e60 > 0)
            {
                lit = 1;
            }
        }
        if (lit)
        {
            item_f84.mode = 2;
            item_f84.mesh->parts->unknown_1c = 1;
            item_f84.mesh->parts->unknown_40 = 1;
        }
        else
        {
            item_f84.mode = 0x10;
            item_f84.mesh->parts->unknown_1c = 4;
            item_f84.mesh->parts->unknown_40 = 4;
        }
        func_001BA9C0();
        models[0]->func_00047970(data_f10, 0);
        models[0]->func_000480C0(9);
        data_0022FCE8.func_00019570(item_f84.mesh, &data_00216958);
        func_001BAA50();
        data_0022FCE8.func_000162A0(&item_f84);
    }
    else
    {
        if (owner->value_70 < 100.0f)
        {
            func_001BA9C0();
            models[0]->func_00047970(data_f10, 0);
            models[0]->func_000480C0(9);
            data_0022FCE8.func_00019570(item_f84.mesh, &data_00216958);
            func_001BAA50();
        }
        item_f84.value = 0;
    }
    if (owner->flags & 0x8000000)
    {
        Entry_000179B0 *entry = data_0022FCE8.func_000179B0(handle_fe4);
        if (entry)
        {
            int i;
            for (i = next_ebc; i < 300; i++)
            {
                if (i < count_eb8)
                {
                    entry->vertices[i].position = points[i];
                    entry->copies[i].position = points[i];
                }
                else
                {
                    Vector3 point = points[count_eb8 - 1];
                    func_0014C730(&point, &point_ea0, (unsigned int)(i - count_eb8 + 1) * 0.01f);
                    entry->vertices[i].position = point;
                    entry->copies[i].position = point;
                }
            }
            Vector3 back;
            func_0014CD50(&back, &point_eac);
            for (i = next_ebc - 1; i >= 0; i--)
            {
                Vector3 point = points[next_ebc];
                func_0014C730(&point, &back, i * 0.01f);
                entry->vertices[i].position = point;
                entry->copies[i].position = point;
            }
            data_0022FCE8.func_00017DF0(&entry->box, entry->vertices, entry->count);
            data_0022FCE8.func_0001B4C0(handle_fe4, 1);
        }
        func_001BAA00();
        func_001BAAA0(&points[count_eb8 - 1].x);
        data_0022FCE8.func_00019570(item_fa8.mesh, &data_00216994);
        data_0022FCE8.func_000162A0(&item_fa8);
        func_001BAA50();
    }
    else
    {
        data_0022FCE8.func_0001B4C0(handle_fe4, 0);
    }
}
