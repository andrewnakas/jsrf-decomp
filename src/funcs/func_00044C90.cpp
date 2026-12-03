struct Vector3 {
    float x;
    float y;
    float z;
};

float func_0014C820(float value);

struct Box_00017CC0 {
    Vector3 min;
    Vector3 max;
};

struct Item_00016260 {
    int mask;
    int value;
    Box_00017CC0 box;
    int unknown_20[8];
    Item_00016260 *next;
};

struct Object_00016200 {
    void func_00016260(Item_00016260 *item, int value);
};

extern Object_00016200 data_0022FCE8;

struct Object_00044AE0 {
    char unknown_000[0x50];
    Vector3 start;
    char unknown_05c[0x28];
    Vector3 end;
    char unknown_090[0xac];
    Item_00016260 segments[30];
    int count;

    void func_00044C90();
};

// Called by func_00011C90 (0x465B0): cuts the line from +0x50 to +0x84 into one segment per started 100 units
// (at most 30, the count at +0x934), and registers each segment's bounding box (mask 0xffff) with 0x22FCE8.
void Object_00044AE0::func_00044C90()
{
    float dx = end.x - start.x;
    float dy = end.y - start.y;
    float dz = end.z - start.z;
    count = 1 - (int)(func_0014C820(dx * dx + dy * dy + dz * dz) * -0.01f);
    if (count > 30)
        count = 30;
    Vector3 step;
    step.x = (end.x - start.x) / count;
    step.y = (end.y - start.y) / count;
    step.z = (end.z - start.z) / count;
    for (int i = 0; i < count; i++) {
        Vector3 from;
        Vector3 to;
        from.x = step.x * i + start.x;
        from.y = step.y * i + start.y;
        from.z = step.z * i + start.z;
        to.x = step.x * (i + 1) + start.x;
        to.y = step.y * (i + 1) + start.y;
        to.z = step.z * (i + 1) + start.z;
        segments[i].mask = 0xffff;
        segments[i].box.min.x = from.x < to.x ? from.x : to.x;
        segments[i].box.min.y = from.y < to.y ? from.y : to.y;
        segments[i].box.min.z = from.z < to.z ? from.z : to.z;
        segments[i].box.max.x = from.x > to.x ? from.x : to.x;
        segments[i].box.max.y = from.y > to.y ? from.y : to.y;
        segments[i].box.max.z = from.z > to.z ? from.z : to.z;
        data_0022FCE8.func_00016260(&segments[i], -1);
    }
}
