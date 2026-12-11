/* fuzzy: 93.9 */
/* sym: ??0Object_00047470@@QAE@XZ = 0x00048100 */
struct Frame_000479D0;

struct Device_00251D6C;
struct Interface_00251D74;

extern Device_00251D6C *data_00251D6C;
extern Interface_00251D74 *data_00251D74;

struct Header_0006E970;
struct Entry_0006E970;

void __stdcall func_0006E970(Header_0006E970 *header, Entry_0006E970 *entry);
int func_0004EAA0(int index);

// The model base class (table 0x1CAA8C, 0x74 bytes); slot 1 builds it from model data, slot 2 sets flag 0x10 first.
struct Object_00047470 {
    Object_00047470();
    virtual ~Object_00047470();
    virtual void func_00048190(void *first, void *second, Frame_000479D0 *frame);
    virtual void func_00047470(void *first, void *second, Frame_000479D0 *frame);

    char unknown_04[8];
    Frame_000479D0 *unknown_0c;
    int mode;
    int kind;
    int unknown_18;
    char unknown_1c[8];
    unsigned int flags;
    char unknown_28[0x1c];
    int unknown_44;
    float unknown_48;
    float unknown_4c;
    float unknown_50;
    float unknown_54;
    char unknown_58[0x1c];
};

// A chunk of a loaded table: the offset of the next one (from the table) at +4, its data at +0x10.
struct Chunk_00036B50 {
    int unknown_00;
    unsigned int next;
    char unknown_08[8];
    char data[1];
};

struct Table_00036B50 {
    int unknown_00;
    unsigned int count;
    char unknown_08[8];
    Chunk_00036B50 first;
};

struct Block_00036B50 {
    char unknown_00[0x10];
    Table_00036B50 table;
};

// A block of 0x66c bytes, chained through its last word: the model index at +0x650, the model at +0x65c.
struct Owner_00036B50 {
    char unknown_000[0x5f4];
    int unknown_5f4;
    int unknown_5f8;
    char unknown_5fc[0x54];
    unsigned int index;
    char unknown_654[8];
    Object_00047470 *model;
    char unknown_660[8];
    Owner_00036B50 *next;
};

// Builds a model (Object_00047470 with the device, flag 2, +0x48 and +0x4c = 0.25) from each chunk of the table
// (relocated by func_0006E970) for every owner in the list whose index is the chunk's. An owner with +0x5f8 clear
// gets slot 1 and mode 3 (0 without frames); otherwise slot 2 when +0x5f4 is 1 (slot 1 if not), +0x44 from
// func_0004EAA0(0) and mode 4 (1 without frames). A mode of 3 or 4 also sets +0x18.
void func_00036970(Owner_00036B50 *owners, Table_00036B50 *table)
{
    table = (Table_00036B50 *)((char *)table + 0x10);
    char *data = (char *)&table->first;
    for (unsigned int i = 0; i < table->count; i++) {
        Chunk_00036B50 *chunk = (Chunk_00036B50 *)data;
        data += 0x20;
        func_0006E970((Header_0006E970 *)(data - 0x10), (Entry_0006E970 *)data);
        for (Owner_00036B50 *owner = owners; owner; owner = owner->next) {
            if (owner->index == i) {
                Object_00047470 *object = new Object_00047470;
                owner->model = object;
                object->unknown_48 = object->unknown_4c = 0.25f;
                object->unknown_50 = object->unknown_54 = 0.0f;
                int kind = owner->unknown_5f8;
                object->flags |= 2;
                if (kind == 0) {
                    object->func_00048190(data_00251D6C, data_00251D74, (Frame_000479D0 *)data);
                    if (object->unknown_0c) {
                        object->mode = 3;
                        object->unknown_18 = 1;
                    } else {
                        object->mode = 0;
                    }
                } else {
                    if (owner->unknown_5f4 == 1)
                        object->func_00047470(data_00251D6C, data_00251D74, (Frame_000479D0 *)data);
                    else
                        object->func_00048190(data_00251D6C, data_00251D74, (Frame_000479D0 *)data);
                    object->unknown_44 = func_0004EAA0(0);
                    if (object->unknown_0c) {
                        object->mode = 4;
                        object->unknown_18 = 1;
                    } else {
                        object->mode = 1;
                    }
                }
            }
        }
        data = (char *)table + chunk->next;
    }
}
