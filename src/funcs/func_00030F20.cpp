/* sym: ??0Object_00047470@@QAE@XZ = 0x00048100 */
struct Device_00251D6C;
struct Interface_00251D74;

extern Device_00251D6C *data_00251D6C;
extern Interface_00251D74 *data_00251D74;

struct Frame_000479D0;
struct Header_0006E970;
struct Entry_0006E970;

void __stdcall func_0006E970(Header_0006E970 *header, Entry_0006E970 *entry);

struct Object_0006E130 {
    int func_0006E1C0(void *data);
};

extern Object_0006E130 data_00252790;

int func_0004EAA0(int value);

// The model base class (table 0x1CAA8C, 0x74 bytes); slot 1 builds it from model data.
struct Object_00047470 {
    Object_00047470();
    virtual ~Object_00047470();
    virtual void func_00048190(void *first, void *second, Frame_000479D0 *frame);

    char unknown_04[0x14];
    int unknown_18;
    char unknown_1c[8];
    unsigned int flags;
    char unknown_28[0x1c];
    int unknown_44;
    float unknown_48;
    float unknown_4c;
    int unknown_50;
    int unknown_54;
    char unknown_58[0x1c];
};

// One entry of a pack: where its data is, where the next entry is, and the data's size.
struct Entry_00030F20 {
    unsigned int data;
    unsigned int next;
    unsigned int size;
};

// A pack as loaded: how many entries, then the first entry at +0x10.
struct Pack_00030F20 {
    int unknown_00;
    unsigned int count;
    char unknown_08[8];
    Entry_00030F20 first;
};

// A loaded slot (0x30 bytes, from +0x708).
struct Slot_00030F20 {
    Object_00047470 **parts;
    unsigned int partCount;
    char unknown_08[8];
    int *textures;
    unsigned int textureCount;
    char unknown_18[0x18];
};

// Object 7.
struct Object_000265A0 {
    char unknown_000[0x708];
    Slot_00030F20 slots[1];
    int current;

    void func_00030F20(void *data);
};

// Called by func_00031160: loads the two packs of the current person's file into its slot: every texture of the
// first (data_00252790's func_0006E1C0, -1 for an empty entry) into +0x10 / +0x14, and a model (Object_00047470, built
// by its slot 1 with the device) for every entry of the second into +0x0 / +0x4: model 0x27 just loses flag 1, the
// others get flag 2, +0x18 = 2, +0x44 from func_0004EAA0 (0), +0x48 / +0x4c = 0.25 and +0x50 / +0x54 = 0; all lose
// flag 8.
void Object_000265A0::func_00030F20(void *data)
{
    Slot_00030F20 *slot = &slots[current];
    Pack_00030F20 *pack = (Pack_00030F20 *)data;
    Entry_00030F20 *item = (Entry_00030F20 *)((char *)pack + pack->first.data);
    Pack_00030F20 *textureData = (Pack_00030F20 *)item;
    item = (Entry_00030F20 *)((char *)item + 0x10);
    Entry_00030F20 *second = (Entry_00030F20 *)((char *)pack + pack->first.next);
    unsigned int i;
    slot->textureCount = textureData->count;
    if (slot->textureCount > 0) {
        slot->textures = (int *)operator new(slot->textureCount * 4);
        for (i = 0; i < slot->textureCount; i++) {
            if (item->size > 0)
                slot->textures[i] = data_00252790.func_0006E1C0((char *)textureData + item->data);
            else
                slot->textures[i] = -1;
            item = (Entry_00030F20 *)((char *)textureData + item->next);
        }
    } else {
        slot->textures = 0;
    }
    item = (Entry_00030F20 *)((char *)pack + second->data);
    Pack_00030F20 *modelData = (Pack_00030F20 *)item;
    item = (Entry_00030F20 *)((char *)item + 0x10);
    slot->partCount = modelData->count;
    if (slot->partCount > 0) {
        slot->parts = (Object_00047470 **)operator new(slot->partCount * 4);
        for (i = 0; i < slot->partCount; i++) {
            if (item->size > 0) {
                char *model = (char *)modelData + item->data + 0x10;
                char *chunk = (char *)modelData + item->data;
                func_0006E970((Header_0006E970 *)chunk, (Entry_0006E970 *)model);
                slot->parts[i] = new Object_00047470;
                slot->parts[i]->flags &= ~8;
                Object_00047470 *part = slot->parts[i];
                unsigned int flags = part->flags;
                if (i != 0x27) {
                    // FAKEMATCH: the dead store of ~2 (the `&=` overwrites it) keeps retail's order: flags reloaded
                    // before the i != 0x27 test and the `and eax, -3` store after it (0x31073-0x31084).
                    part->flags = ~2;
                    part->flags &= flags;
                    slot->parts[i]->flags |= 2;
                    slot->parts[i]->unknown_18 = 2;
                    slot->parts[i]->func_00048190(data_00251D6C, data_00251D74, (Frame_000479D0 *)model);
                    slot->parts[i]->unknown_44 = func_0004EAA0(0);
                    slot->parts[i]->unknown_4c = 0.25f;
                    slot->parts[i]->unknown_48 = 0.25f;
                    slot->parts[i]->unknown_54 = 0;
                    slot->parts[i]->unknown_50 = 0;
                } else {
                    Object_00047470 **parts = slot->parts;
                    parts[i]->func_00048190(data_00251D6C, data_00251D74, (Frame_000479D0 *)model);
                    slot->parts[i]->flags &= ~1;
                }
            } else {
                slot->parts[i] = 0;
            }
            item = (Entry_00030F20 *)((char *)modelData + item->next);
        }
    } else {
        slot->parts = 0;
    }
}
