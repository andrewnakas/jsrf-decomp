struct Frame_000479D0;
/* sym: ??0Object_00047470@@QAE@XZ = 0x00048100 */
extern "C" void *memcpy(void *, const void *, unsigned int);

struct Device_00251D6C;
struct Interface_00251D74;
extern Device_00251D6C *data_00251D6C;
extern Interface_00251D74 *data_00251D74;

struct Ids_0006E860;
struct Object_0006E130 {
    Ids_0006E860 *func_0006E860(int *records);
};
extern Object_0006E130 data_00252790;

struct Header_0006E970;
struct Extra_0006B390 {
    int unknown_00;
    int unknown_04;
    int unknown_08;
    int unknown_0c;
};
struct Entry_0006E970 {
    int unknown_00;
    Extra_0006B390 *extra;
};
void __stdcall func_0006E970(Header_0006E970 *header, Entry_0006E970 *entry);

struct Object_00047470 {
    Object_00047470();
    virtual ~Object_00047470();
    virtual void func_00048190(void *first, void *second, Frame_000479D0 *frame);

    char unknown_04[0xc];
    int mode;
    char unknown_14[0x10];
    unsigned int flags;
    char unknown_28[0x1c];
    int unknown_44;
    char unknown_48[0x18];
    void *idBlock;
    char unknown_64[0x10];
};

struct ModelSlot_0006B390 {
    unsigned int kind;
    void *idBlock;
    int flag_08;
    Object_00047470 *model;
    int refCount;
};

struct Group_0006B390 {
    int *ids;
    Ids_0006E860 *textures;
};

struct Record_0006B390 {
    unsigned int kind;
    unsigned int slot;
    unsigned int modelSize;
    int mode;
    unsigned int idCount;
};

struct Object_0006A720 {
    int unknown_00;
    unsigned int maxModels;
    char unknown_08[0xc];
    ModelSlot_0006B390 *slots;
    Group_0006B390 *groups;

    void func_0006B390(unsigned int index, void *data);
};

// Loads a bank of packed model records and trailing texture records into groups[index],
// instantiating Object_00047470 models for unloaded slots or incrementing their refCount.
void Object_0006A720::func_0006B390(unsigned int index, void *data)
{
    int *tempIds = new int[maxModels];
    int count = 0;

    unsigned int kind;
    while ((kind = *(unsigned int *)data) != 0) {
        Record_0006B390 *rec = (Record_0006B390 *)data;
        unsigned int slot = rec->slot;
        unsigned int modelSize = rec->modelSize;
        int mode = rec->mode;
        unsigned int idCount = rec->idCount;

        if (slots[slot].model) {
            slots[slot].refCount++;
        } else {
            slots[slot].kind = kind;
            slots[slot].idBlock = new char[idCount * 4 + 4];
            memcpy(slots[slot].idBlock, &rec->idCount, rec->idCount * 4 + 4);

            Header_0006E970 *header = (Header_0006E970 *)((char *)data + idCount * 4 + 0x14);
            Entry_0006E970 *entry = (Entry_0006E970 *)((char *)data + idCount * 4 + 0x24);
            func_0006E970(header, entry);
            if (entry->extra) {
                entry->extra->unknown_08 = 0xffffff;
                entry->extra->unknown_0c = 0;
            }
            if (kind > 0 && kind <= 4) {
                slots[slot].model = new Object_00047470();
                if (kind == 3 || kind == 4) {
                    slots[slot].model->flags &= ~0x20;
                    slots[slot].model->flags |= 0x20;
                }
                if (mode == 0) {
                    slots[slot].model->func_00048190(data_00251D6C, data_00251D74, (Frame_000479D0 *)entry);
                } else {
                    slots[slot].model->func_00048190(data_00251D6C, data_00251D74, (Frame_000479D0 *)entry);
                }
                slots[slot].model->idBlock = slots[slot].idBlock;
                if (kind == 2 || kind == 4) {
                    slots[slot].model->mode = 2;
                    slots[slot].model->unknown_44 = 0x101;
                } else {
                    if (entry->extra && entry->extra->unknown_04 != 0 &&
                        entry->extra->unknown_04 != 0xffffff && entry->extra->unknown_04 != 0xff0000) {
                        slots[slot].model->mode = 2;
                    } else {
                        slots[slot].model->mode = 6;
                    }
                    switch (mode) {
                    case 0:
                        slots[slot].model->mode = 2;
                        slots[slot].flag_08 = 1;
                        slots[slot].model->unknown_44 = 0x101;
                        slots[slot].model->flags &= ~1;
                        slots[slot].model->flags |= 1;
                        break;
                    case 1:
                        slots[slot].model->unknown_44 = 0x101;
                        break;
                    case 2:
                        slots[slot].model->unknown_44 = -1;
                        break;
                    }
                }
                slots[slot].refCount = 1;
            }
        }
        data = (char *)data + modelSize + idCount * 4 + 0x14;
        tempIds[count++] = slot;
    }

    data = (char *)data + 4;
    groups[index].ids = new int[count + 1];
    groups[index].ids[0] = count;
    memcpy(&groups[index].ids[1], tempIds, count * 4);
    if (tempIds) {
        delete[] tempIds;
    }
    groups[index].textures = data_00252790.func_0006E860((int *)data);
}
