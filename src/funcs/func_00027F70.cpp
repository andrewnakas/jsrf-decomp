/* sym: ??0Object_00069F00@@QAE@XZ = 0x00069A30 */
/* sym: ??0Object_0003D790@@QAE@XZ = 0x0003D790 */
/* sym: ??0Object_000416C0@@QAE@XZ = 0x000416C0 */
/* sym: ??0Object_00040540@@QAE@XZ = 0x00040540 */
/* sym: ??0Object_00047470@@QAE@XZ = 0x00048100 */
int func_0004EAA0(int index);

struct Header_0006E970;
struct Entry_0006E970;

void __stdcall func_0006E970(Header_0006E970 *header, Entry_0006E970 *entry);

struct Object_0006E130 {
    int func_0006E1C0(void *data);
};

extern Object_0006E130 data_00252790;

struct Frame_000479D0;
struct Device_00251D6C;
struct Interface_00251D74;

extern Device_00251D6C *data_00251D6C;
extern Interface_00251D74 *data_00251D74;

// The model base class (table 0x1CAA8C, 0x74 bytes); slot 1 builds it from model data.
struct Object_00047470 {
    Object_00047470();
    virtual ~Object_00047470();
    virtual void func_00048190(void *first, void *second, Frame_000479D0 *frame);

    char unknown_04[0xc];
    int unknown_10;
    char unknown_14[4];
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

// The class whose table is at 0x1CA5CC.
struct Object_000416C0 : Object_00047470 {
    Object_000416C0();

    int unknown_74;
    int unknown_78;
    int unknown_7c;
    int unknown_80;
    int unknown_84;
    int unknown_88;
};

struct Object_00069F00 : Object_00047470 {
    Object_00069F00();

    char unknown_74[0x10];
};

struct Object_0003D790 : Object_00047470 {
    Object_0003D790();

    char unknown_74[0x2c];
};

struct Object_00040540 : Object_00047470 {
    Object_00040540();

    char unknown_74[0x28];
    int unknown_9c;
};

// An entry of a part of the model file: its data, the next entry and the data's size (offsets from the part).
struct Chunk_00027F70 {
    int data;
    int next;
    unsigned int size;
};

// A part of the model file: its number of entries, then the entries from +0x10.
struct Block_00027F70 {
    int unknown_00;
    unsigned int count;
    int unknown_08[2];
    Chunk_00027F70 first;
};

// A loaded slot (0x30 bytes, from +0x278).
struct Slot_00028500 {
    Object_00047470 **parts;
    unsigned int partCount;
    char unknown_08[8];
    int *ids;
    unsigned int idCount;
    char unknown_18[0x18];
};

// Object 7.
struct Object_000265A0 {
    char unknown_000[0x278];
    Slot_00028500 slots[0x18];
    int current;
    int step;
    char *file;
    unsigned int *bits;

    void func_00027F70(void *data);
};

// Rides along: the body of src/funcs/func_00027CD0.cpp. The function is static, so the compiler passes `bits` in eax
// and `model` in ecx.
// The mode for an object built from the bits of its entry (func_00027F70 stores the result at +0x10): with bit 0,
// 6 or 13 set it is 5 for bit 11, 3 for bit 9, else 4; without them 2 for bit 11, 0 for bit 9, else 1. The two
// last cases also set +0x48 and +0x4c to 0.25 and clear +0x50 and +0x54.
static int func_00027CD0(unsigned int bits, Object_00047470 *model)
{
    int mode;
    if ((bits & 0x41) || (bits & 0x2000)) {
        if (bits & 0x800) {
            mode = 5;
        } else if (bits & 0x200) {
            mode = 3;
        } else {
            mode = 4;
            model->unknown_48 = model->unknown_4c = 0.25f;
            model->unknown_50 = model->unknown_54 = 0.0f;
        }
    } else {
        if (bits & 0x800) {
            mode = 2;
        } else if (bits & 0x200) {
            mode = 0;
        } else {
            mode = 1;
            model->unknown_48 = model->unknown_4c = 0.25f;
            model->unknown_50 = model->unknown_54 = 0.0f;
        }
    }
    return mode;
}

// Builds the current slot (+0x6f8) from a loaded .dat file: the ids of the first part (offset at +0x10; -1 for an
// empty entry) from func_0006E1C0 of 0x252790, then one model per entry of the second part (offset of its offset
// at +0x14; null for an empty entry), set up by func_0006E970. The bits of the entry (+0x704) pick the class:
// 0x8 Object_00069F00, 0x10 Object_0003D790, 0x40 Object_000416C0, 0x2000 Object_00040540, else the base class;
// they also give the model's flags (+0x24), its value at +0x18, its mode (func_00027CD0) and +0x44
// (func_0004EAA0 of bit 16).
void Object_000265A0::func_00027F70(void *data)
{
    Slot_00028500 *slot = &slots[current];
    int *second = (int *)((char *)data + *(int *)((char *)data + 0x14));
    Chunk_00027F70 *chunk = (Chunk_00027F70 *)((char *)data + *(int *)((char *)data + 0x10));
    Block_00027F70 *base = (Block_00027F70 *)chunk;
    unsigned int i;
    chunk = (Chunk_00027F70 *)((char *)chunk + 0x10);
    slot->idCount = base->count;
    if (slot->idCount > 0) {
        slot->ids = new int[slot->idCount];
        for (i = 0; i < slot->idCount; i++) {
            if (chunk->size > 0)
                slot->ids[i] = data_00252790.func_0006E1C0((char *)base + chunk->data);
            else
                slot->ids[i] = -1;
            chunk = (Chunk_00027F70 *)((char *)base + chunk->next);
        }
    } else {
        slot->ids = 0;
    }
    chunk = (Chunk_00027F70 *)((char *)data + *second);
    base = (Block_00027F70 *)chunk;
    chunk = (Chunk_00027F70 *)((char *)chunk + 0x10);
    slot->partCount = base->count;
    if (slot->partCount > 0) {
        slot->parts = new Object_00047470 *[slot->partCount];
        for (i = 0; i < slot->partCount; i++) {
            if (chunk->size > 0) {
                Frame_000479D0 *frame = (Frame_000479D0 *)((char *)base + chunk->data + 0x10);
                func_0006E970((Header_0006E970 *)((char *)base + chunk->data), (Entry_0006E970 *)frame);
                unsigned int kind = bits[i];
                if (kind & 0x8) {
                    Object_00069F00 *model = new Object_00069F00;
                    model->flags &= ~2;
                    model->flags |= (bits[i] & 1) << 1;
                    model->func_00048190(data_00251D6C, data_00251D74, frame);
                    slot->parts[i] = model;
                } else if (kind & 0x10) {
                    Object_0003D790 *model = new Object_0003D790;
                    model->func_00048190(data_00251D6C, data_00251D74, frame);
                    slot->parts[i] = model;
                } else if (kind & 0x40) {
                    Object_000416C0 *model = new Object_000416C0;
                    model->flags &= ~4;
                    model->flags |= bits[i] & 4;
                    model->unknown_18 = !(bits[i] & 0x80) ? (bits[i] >> 8) & 1 : ((bits[i] & 0x100) | 0x200) >> 8;
                    model->func_00048190(data_00251D6C, data_00251D74, frame);
                    model->unknown_10 = func_00027CD0(bits[i], model);
                    model->unknown_84 = 0x102;
                    slot->parts[i] = model;
                } else if (kind & 0x2000) {
                    Object_00040540 *model = new Object_00040540;
                    model->flags &= ~4;
                    model->flags |= bits[i] & 4;
                    model->unknown_18 = !(bits[i] & 0x80) ? (bits[i] >> 8) & 1 : ((bits[i] & 0x100) | 0x200) >> 8;
                    model->func_00048190(data_00251D6C, data_00251D74, frame);
                    model->unknown_10 = func_00027CD0(bits[i], model);
                    model->unknown_9c = 0x102;
                    slot->parts[i] = model;
                } else {
                    slot->parts[i] = new Object_00047470;
                    slot->parts[i]->flags &= ~2;
                    slot->parts[i]->flags |= (bits[i] & 1) << 1;
                    slot->parts[i]->flags &= ~4;
                    slot->parts[i]->flags |= bits[i] & 4;
                    slot->parts[i]->unknown_18 =
                        !(bits[i] & 0x80) ? (bits[i] >> 8) & 1 : ((bits[i] & 0x100) | 0x200) >> 8;
                    slot->parts[i]->flags &= ~0x40;
                    slot->parts[i]->flags |= (bits[i] >> 9) & 0x40;
                    slot->parts[i]->flags &= ~0x10;
                    slot->parts[i]->flags |= (bits[i] & 2) << 3;
                    slot->parts[i]->func_00048190(data_00251D6C, data_00251D74, frame);
                    slot->parts[i]->unknown_10 = func_00027CD0(bits[i], slot->parts[i]);
                }
                slot->parts[i]->flags &= ~0x80;
                slot->parts[i]->flags |= (bits[i] >> 1) & 0x80;
                slot->parts[i]->flags &= ~8;
                slot->parts[i]->flags |= (bits[i] >> 11) & 8;
                slot->parts[i]->flags &= ~0x10;
                slot->parts[i]->flags |= (bits[i] & 2) << 3;
                if (!((bits[i] >> 16) & 1))
                    slot->parts[i]->unknown_44 = func_0004EAA0(0);
                else
                    slot->parts[i]->unknown_44 = func_0004EAA0(1);
                slot->parts[i]->flags &= ~1;
                slot->parts[i]->flags |= (bits[i] >> 12) & 1;
            } else {
                slot->parts[i] = 0;
            }
            chunk = (Chunk_00027F70 *)((char *)base + chunk->next);
        }
    } else {
        slot->parts = 0;
    }
}
