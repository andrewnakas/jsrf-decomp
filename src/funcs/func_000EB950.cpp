struct Vector3 {
    float x;
    float y;
    float z;
};

struct Box_00017CC0 {
    Vector3 min;
    Vector3 max;
};

// A vertex of a deformed mesh (0x18 bytes): position and normal.
struct Vertex_00017DF0 {
    Vector3 position;
    Vector3 normal;
};

// A collision entry of data_0022FCE8: its vertices at 0x4, their posed copy at 0x8, the box at 0x10 and the count
// at 0x28.
struct Entry_000179B0 {
    void *unknown_00;
    Vertex_00017DF0 *vertices;
    Vertex_00017DF0 *posed;
    char unknown_0c[4];
    Box_00017CC0 box;
    int count;
};

struct Object_00016200 {
    Entry_000179B0 *func_000179B0(int key);
    void func_00017DF0(Box_00017CC0 *box, const Vertex_00017DF0 *vertices, unsigned int count);
};

extern Object_00016200 data_0022FCE8;

struct Object_00047470 {
    void func_000480C0(unsigned int index);
};

void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);

// For each of the seven collision shapes: the model part of each vertex, the vertex positions and their normals.
extern int *data_0021A0BC[];
extern Vector3 *data_00219C4C[];
extern Vector3 *data_00219F94[];

// The 0x6c-byte part at 0x30 of Object_000EA3B0 and at 0xbc of Object_000ECB50: the kind at 0, collision keys at 4.
struct Part_000EB830 {
    int kind;
    int keys[5];

    void func_000EB950(Object_00047470 *model);
};

// Poses the collision shapes of the part's keys on the model: shapes 0-4 for kind 0, else 4 and 5. Each vertex goes
// through its model part (func_000480C0) to the posed position and normal, copied to the entry's second array, and the
// entry's box is rebuilt (func_00017DF0).
void Part_000EB830::func_000EB950(Object_00047470 *model)
{
    func_001BA9C0();
    unsigned int count;
    int first;
    if (!kind) {
        count = 5;
        first = 0;
    } else {
        count = 2;
        first = 4;
    }
    for (unsigned int i = 0; i < count; i++) {
        int shape = first + i;
        Entry_000179B0 *entry = data_0022FCE8.func_000179B0(keys[i]);
        if (entry) {
            for (int j = 0; j < entry->count; j++) {
                model->func_000480C0(data_0021A0BC[shape][j]);
                func_001BAB20(&entry->vertices[j].position, &data_00219C4C[shape][j]);
                func_001BAC00(&entry->vertices[j].normal, &data_00219F94[shape][j]);
                Vertex_00017DF0 *vertices = entry->vertices;
                entry->posed[j].position = vertices[j].position;
                entry->posed[j].normal = entry->vertices[j].normal;
            }
            data_0022FCE8.func_00017DF0(&entry->box, entry->vertices, entry->count);
        }
    }
    func_001BAA50();
}
