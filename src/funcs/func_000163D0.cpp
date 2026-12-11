// floor and ceil.
double func_0017C61D(double x);
double func_0017C54F(double x);

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Box_00017CC0 {
    Vector3 min;
    Vector3 max;
};

struct Matrix_001BA950 {
    float m[4][4];
};

// The vertex transform of func_001BABA0: output and input arrays and their strides.
struct Transform_001BABA0 {
    void *output;
    void *input;
    int outputStride;
    int inputStride;
};

void __fastcall func_001BA9C0();
void __fastcall func_001BA8F0(Matrix_001BA950 *matrix);
void __fastcall func_001BAA50();
void __fastcall func_001BABA0(Transform_001BABA0 *transform, int count);

// A transformed vertex.
struct Vertex_000163D0 {
    float x;
    float y;
    float z;
    float w;
};

// A triangle of a mesh part: three 10-bit vertex indices, then a word whose low 16 bits are the surface mask,
// bits 16..27 pick the vertex (0..2) giving each bound (min x, max x, min y, max y, min z, max z) and the top four
// bits are the surface kind.
struct Face_000163D0 {
    unsigned int indices;
    unsigned int flags;
};

// A mesh part: its box, matrix, vertices and faces.
struct Part_000163D0 {
    Box_00017CC0 box;
    Matrix_001BA950 matrix;
    void *vertices;
    int vertexCount;
    Face_000163D0 *faces;
    unsigned int faceCount;
    char unknown_68[8];
};

// A mesh: its box and its parts.
struct Mesh_000163D0 {
    Box_00017CC0 box;
    Part_000163D0 *parts;
    unsigned int partCount;
};

struct Meshes_000163D0 {
    Mesh_000163D0 *meshes;
    unsigned int count;
};

struct MeshLink_000163D0 {
    Meshes_000163D0 *meshes;
    MeshLink_000163D0 *next;
};

// A triangle hit by an item.
struct Triangle_000163D0 {
    Vector3 vertices[3];
    unsigned int mask;
    unsigned int kind;
    Box_00017CC0 box;
    int unknown_44;
    char unknown_48[0xc0];
};

// An object of the grid: its box at +0xc.
struct Object_000163D0 {
    char unknown_00[0xc];
    Box_00017CC0 box;
};

struct Cell_000163D0 {
    Object_000163D0 **objects;
    unsigned int count;
};

// A 32 x 32 grid of 128-unit cells.
struct Grid_000163D0 {
    Cell_000163D0 *cells;
};

struct GridLink_000163D0 {
    Grid_000163D0 *grid;
    GridLink_000163D0 *next;
};

// A collision item: flags, an id, its box, the triangles (+0x20, count +0x24) and objects (+0x28, count +0x2c)
// it touches, and the next item.
struct Item_00016260 {
    unsigned int flags;
    int id;
    Box_00017CC0 box;
    Triangle_000163D0 *triangles;
    int triangleCount;
    Object_000163D0 **objects;
    int objectCount;
    char unknown_30[0x10];
    Item_00016260 *next;
};

// The collision world (data_0022FCE8).
struct Object_00016200 {
    char unknown_0000[0x10];
    MeshLink_000163D0 *meshes;
    GridLink_000163D0 *grids;
    char unknown_0018[4];
    Item_00016260 *items;
    char unknown_0020[0x18];
    int triangleCount;
    int objectCount;
    char unknown_0040[8];
    Triangle_000163D0 *triangles;
    Object_000163D0 **objects;
    char unknown_0050[0x1048];
    Transform_001BABA0 transform;
    Vertex_000163D0 *vertices;

    // func_00016360, which this function inlines.
    int func_00016360(const Box_00017CC0 *a, const Box_00017CC0 *b)
    {
        if (a->min.x > b->max.x) {
            return 0;
        }
        if (a->max.x < b->min.x) {
            return 0;
        }
        if (a->min.z > b->max.z) {
            return 0;
        }
        if (a->max.z < b->min.z) {
            return 0;
        }
        if (a->min.y > b->max.y) {
            return 0;
        }
        if (a->max.y < b->min.y) {
            return 0;
        }
        return 1;
    }

    void func_000163D0();
};

// Gathers, for every item, the mesh triangles and grid objects its box touches. Meshes (+0x10 list) are tested by
// box, then part by part: each touching part is transformed (func_001BA8F0 matrix, func_001BABA0 into +0x10a8) and
// each face with a surface the item's flags accept gets its box from the vertices the face picks; touching faces are
// copied to the triangle array (+0x48, count +0x38). Items with flag 0x4000 also scan the 128-unit cells of the
// grids (+0x14 list) under their box, adding the touching objects to the object array (+0x4c, count +0x3c).
void Object_00016200::func_000163D0()
{
    triangleCount = 0;
    objectCount = 0;
    for (Item_00016260 *item = items; item; item = item->next) {
        for (MeshLink_000163D0 *link = meshes; link; link = link->next) {
            for (unsigned int i = 0; i < link->meshes->count; i++) {
                Mesh_000163D0 *mesh = &link->meshes->meshes[i];
                if (!func_00016360(&mesh->box, &item->box)) {
                    continue;
                }
                for (unsigned int j = 0; j < mesh->partCount; j++) {
                    Part_000163D0 *part = &mesh->parts[j];
                    if (!func_00016360(&part->box, &item->box)) {
                        continue;
                    }
                    func_001BA9C0();
                    func_001BA8F0(&part->matrix);
                    transform.input = part->vertices;
                    func_001BABA0(&transform, part->vertexCount);
                    func_001BAA50();
                    for (unsigned int k = 0; k < part->faceCount; k++) {
                        Face_000163D0 *face = &part->faces[k];
                        if (!(face->flags & item->flags & 0xffff)) {
                            continue;
                        }
                        int index[3];
                        index[0] = face->indices & 0x3ff;
                        index[1] = face->indices >> 10 & 0x3ff;
                        index[2] = face->indices >> 20 & 0x3ff;
                        int select[6];
                        select[0] = face->flags >> 16 & 3;
                        select[1] = face->flags >> 18 & 3;
                        select[2] = face->flags >> 20 & 3;
                        select[3] = face->flags >> 22 & 3;
                        select[4] = face->flags >> 24 & 3;
                        select[5] = face->flags >> 26 & 3;
                        Box_00017CC0 *box = &triangles[triangleCount].box;
                        box->min.x = vertices[index[select[0]]].x;
                        box->min.y = vertices[index[select[2]]].y;
                        box->min.z = vertices[index[select[4]]].z;
                        box->max.x = vertices[index[select[1]]].x;
                        box->max.y = vertices[index[select[3]]].y;
                        box->max.z = vertices[index[select[5]]].z;
                        if (!func_00016360(box, &item->box)) {
                            continue;
                        }
                        Triangle_000163D0 *triangle = &triangles[triangleCount];
                        if (!item->triangles) {
                            item->triangles = triangle;
                        }
                        triangle->vertices[0].x = vertices[index[0]].x;
                        triangle->vertices[0].y = vertices[index[0]].y;
                        triangle->vertices[0].z = vertices[index[0]].z;
                        triangle->vertices[1].x = vertices[index[1]].x;
                        triangle->vertices[1].y = vertices[index[1]].y;
                        triangle->vertices[1].z = vertices[index[1]].z;
                        triangle->vertices[2].x = vertices[index[2]].x;
                        triangle->vertices[2].y = vertices[index[2]].y;
                        triangle->vertices[2].z = vertices[index[2]].z;
                        triangle->mask = face->flags & 0xffff;
                        triangle->kind = face->flags >> 28;
                        triangle->unknown_44 = 0;
                        item->triangleCount++;
                        triangleCount++;
                    }
                }
            }
        }
        int minX = (int)func_0017C61D(item->box.min.x);
        int minZ = (int)func_0017C61D(item->box.min.z);
        int maxX = (int)func_0017C54F(item->box.max.x);
        int maxZ = (int)func_0017C54F(item->box.max.z);
        minX >>= 7;
        minZ >>= 7;
        maxX >>= 7;
        maxZ >>= 7;
        if (item->flags & 0x4000) {
            for (int z = minZ; z <= maxZ; z++) {
                for (int x = minX; x <= maxX; x++) {
                    int cell = (z & 0x1f) * 32 + (x & 0x1f);
                    for (GridLink_000163D0 *grid = grids; grid; grid = grid->next) {
                        Cell_000163D0 *entry = &grid->grid->cells[cell];
                        if (!entry->objects) {
                            continue;
                        }
                        for (unsigned int m = 0; m < entry->count; m++) {
                            Object_000163D0 *object = entry->objects[m];
                            if (!func_00016360(&object->box, &item->box)) {
                                continue;
                            }
                            Object_000163D0 **slot = &objects[objectCount];
                            if (!item->objects) {
                                item->objects = slot;
                            }
                            *slot = object;
                            item->objectCount++;
                            objectCount++;
                        }
                    }
                }
            }
        }
    }
}
