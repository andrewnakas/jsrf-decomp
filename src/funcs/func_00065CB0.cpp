struct Vector3 {
    float x;
    float y;
    float z;
};

// What func_0014BE70 builds from three corners (0x30 bytes).
struct Triangle_0014BE70 {
    int unknown_00[0xc];
};

void func_0014BE70(Triangle_0014BE70 *triangle, const Vector3 *first, const Vector3 *second, const Vector3 *third);

// The values a kind 1 or 2 shape copies (0x90 bytes).
struct Values_00065CB0 {
    int unknown_00[0x24];
};

// One source shape: its kind in the low word of the flags (the sign bit is a flag) and its data.
struct Desc_00065CB0 {
    int flags;
    void *data;
};

// A built shape (0x1d8 bytes): kind, sign flag, four triangles, 32 ids cleared to -1 and the copied values.
struct Shape_00065CB0 {
    int kind;
    int negative;
    Triangle_0014BE70 triangles[4];
    int ids[32];
    Values_00065CB0 values;
};

struct Item_00065E50 {
    int first;
    int second;
    Shape_00065CB0 *shapes;
    unsigned int count;
    Item_00065E50 **link;
    Item_00065E50 *next;
};

struct Object_00039A10 {
    char unknown_00[8];
    Item_00065E50 **tail;

    Item_00065E50 *func_00065CB0(void *data, int count, int first, int second);
};

// Builds an item with one shape per source description (kind 0: two boxes' four triangles from eight corners; kinds
// 1 and 2: a copy of the values), appends it to the list whose tail link is at +0x8 and returns it.
Item_00065E50 *Object_00039A10::func_00065CB0(void *data, int count, int first, int second)
{
    Desc_00065CB0 *descs = (Desc_00065CB0 *)data;
    Item_00065E50 *item = new Item_00065E50;
    item->first = first;
    item->second = second;
    item->shapes = new Shape_00065CB0[count];
    item->count = count;
    for (unsigned int i = 0; i < (unsigned int)count; i++) {
        item->shapes[i].kind = descs[i].flags & 0xffff;
        if (descs[i].flags & 0x80000000) {
            item->shapes[i].negative = 1;
        } else {
            item->shapes[i].negative = 0;
        }
        for (int j = 0; j < 32; j++) {
            item->shapes[i].ids[j] = -1;
        }
        switch (descs[i].flags & 0xffff) {
        case 0: {
            Vector3 *corners = (Vector3 *)descs[i].data;
            func_0014BE70(&item->shapes[i].triangles[0], &corners[0], &corners[3], &corners[2]);
            func_0014BE70(&item->shapes[i].triangles[1], &corners[0], &corners[2], &corners[1]);
            func_0014BE70(&item->shapes[i].triangles[2], &corners[4], &corners[7], &corners[6]);
            func_0014BE70(&item->shapes[i].triangles[3], &corners[4], &corners[6], &corners[5]);
            break;
        }
        case 1:
            item->shapes[i].values = *(Values_00065CB0 *)descs[i].data;
            break;
        case 2:
            item->shapes[i].values = *(Values_00065CB0 *)descs[i].data;
            break;
        }
    }
    item->next = 0;
    *tail = item;
    item->link = tail;
    tail = &item->next;
    return item;
}
