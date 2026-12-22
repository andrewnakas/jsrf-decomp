struct Vector3 {
    float x;
    float y;
    float z;
};

struct Box_00017A50 {
    Vector3 low;
    Vector3 high;
};

// A triangle of a mesh leaf: its first two corners (low and high half of the first word), its third corner and
// collision flags (high and low half of the second word) and a value in the low half of the third.
struct Triangle_00019970 {
    unsigned int corners;
    unsigned int flags;
    unsigned int value;
};

// A leaf of a mesh: its box, the current of its two point buffers, its triangles.
struct Leaf_00019970 {
    Box_00017A50 box;
    int current;
    char unknown_1c[4];
    Vector3 *points[2];
    char unknown_28[4];
    Triangle_00019970 *triangles;
    unsigned int count;
};

// A node of a mesh tree: its leaf and two children.
struct Node_00019970 {
    char unknown_00[0x24];
    Leaf_00019970 *leaf;
    Node_00019970 *left;
    Node_00019970 *right;
};

// A hit (0x134 bytes): the triangle's corners now and in the last frame, its flags and value, the model's value,
// the triangle's box and the model's id.
struct Hit_00019970 {
    Vector3 corners[3];
    Vector3 previous[3];
    unsigned int flags;
    unsigned int value;
    int modelValue;
    Box_00017A50 box;
    int id;
    int unknown_70;
    char unknown_74[0xc0];
};

// A collision item: flags, an id, its box, its hits (+0x30, count +0x34).
struct Item_00016260 {
    unsigned int flags;
    int id;
    Box_00017A50 box;
    char unknown_20[0x10];
    Hit_00019970 *hits;
    int hitCount;
};

// The collision world (data_0022FCE8).
struct Object_00016200 {
    char unknown_00[0x40];
    int hitCount;
    char unknown_44[0xc];
    Hit_00019970 *hits;

    void func_00017BC0(Box_00017A50 *box, const Vector3 *a, const Vector3 *b, const Vector3 *c);
    void func_00019970(Item_00016260 *item, void *mesh, int value, int id);
};

// Called by func_0001D570: walks the mesh tree; for each leaf whose box overlaps the item's, records a hit for
// each triangle sharing a flag with the item whose box (func_00017BC0) overlaps the item's.
void Object_00016200::func_00019970(Item_00016260 *item, void *mesh, int value, int id)
{
    while (mesh) {
        if (((Node_00019970 *)mesh)->leaf &&
            !(((Node_00019970 *)mesh)->leaf->box.low.x > item->box.high.x) &&
            !(((Node_00019970 *)mesh)->leaf->box.high.x < item->box.low.x) &&
            !(((Node_00019970 *)mesh)->leaf->box.low.z > item->box.high.z) &&
            !(((Node_00019970 *)mesh)->leaf->box.high.z < item->box.low.z) &&
            !(((Node_00019970 *)mesh)->leaf->box.low.y > item->box.high.y) &&
            !(((Node_00019970 *)mesh)->leaf->box.high.y < item->box.low.y)) {
            Leaf_00019970 *leaf = ((Node_00019970 *)mesh)->leaf;
            Vector3 *points = leaf->points[leaf->current];
            Vector3 *previous = leaf->points[(leaf->current - 1) & 1];
            for (unsigned int i = 0; i < leaf->count; i++) {
                Triangle_00019970 *triangle = &leaf->triangles[i];
                if (item->flags & triangle->flags & 0xffff) {
                    unsigned int b = triangle->corners >> 16;
                    unsigned int a = triangle->corners & 0xffff;
                    unsigned int c = triangle->flags >> 16;
                    Box_00017A50 *box = &hits[hitCount].box;
                    func_00017BC0(box, &points[b], &points[a], &points[c]);
                    if (!(box->low.x > item->box.high.x) && !(box->high.x < item->box.low.x) &&
                        !(box->low.z > item->box.high.z) && !(box->high.z < item->box.low.z) &&
                        !(box->low.y > item->box.high.y) && !(box->high.y < item->box.low.y)) {
                        Hit_00019970 *hit = &hits[hitCount];
                        if (!item->hits)
                            item->hits = hit;
                        hit->corners[0] = points[b];
                        hit->corners[1] = points[a];
                        hit->corners[2] = points[c];
                        hit->previous[0] = previous[b];
                        hit->previous[1] = previous[a];
                        hit->previous[2] = previous[c];
                        hit->flags = triangle->flags & 0xffff;
                        hit->value = triangle->value & 0xffff;
                        hit->modelValue = value;
                        hit->id = id;
                        hit->unknown_70 = 0;
                        item->hitCount++;
                        hitCount++;
                    }
                }
            }
        }
        func_00019970(item, ((Node_00019970 *)mesh)->left, value, id);
        mesh = ((Node_00019970 *)mesh)->right;
    }
}
