/* fuzzy: 62.5 */
/* sym: ??0Object_00047470@@QAE@XZ = 0x00048100 */
/* sym: ??0Object_0003D790@@QAE@XZ = 0x0003D790 */
/* sym: ??0Object_00069F00@@QAE@XZ = 0x00069A30 */
extern "C" void *memcpy(void *destination, const void *source, unsigned int size);

void *operator new(unsigned int size);

struct Header_0006E970;
struct Entry_0006E970;

void __stdcall func_0006E970(Header_0006E970 *header, Entry_0006E970 *entry);
int func_0004EAA0(int index);

struct Frame_000479D0;

// The base of the tables at 0x1CA490, 0x1CA5A8, 0x1CA5CC and 0x1CAA8C.
struct Object_00047470 {
    Object_00047470();
    virtual ~Object_00047470();
    virtual void func_00048190(void *first, void *second, Frame_000479D0 *frame);
    virtual void func_00047470(void *first, void *second, Frame_000479D0 *frame);

    char unknown_04[0xc];
    int mode;
    char unknown_14[0x10];
    unsigned int flags;
    char unknown_28[0x1c];
    int unknown_44;
    char unknown_48[0x18];
    void *unknown_60;
    char unknown_64[0x10];
};

// The class whose table is at 0x1CA5A8.
struct Object_0003D790 : Object_00047470 {
    Object_0003D790();

    char unknown_74[0x2c];
};

// The class whose table is at 0x1CC12C.
struct Object_00069F00 : Object_00047470 {
    Object_00069F00();

    char unknown_74[0x10];
};

struct Object_0006E130 {
    int func_0006E1C0(void *data);
};

extern Object_0006E130 data_00252790;

struct Device_00251D6C;
struct Interface_00251D74;

extern Device_00251D6C *data_00251D6C;
extern Interface_00251D74 *data_00251D74;

// A loaded table: its entry count at +0x4, the first entry at +0x10; each entry gives its data's offset and size and
// the offset of the next entry, all from the table's start.
struct Entry_0002F7F0 {
    unsigned int data;
    unsigned int next;
    unsigned int size;
};

struct Table_0002F7F0 {
    int unknown_00;
    unsigned int count;
    char unknown_08[0x8];
    Entry_0002F7F0 first;
};

// The misc record (Misc.bin / Misc.dat): its textures, copied data blocks and models.
struct Misc_0002F7F0 {
    void *data;
    int textures[3];
    int others[10];
    unsigned int otherCount;
    void *blocks[18];
    Object_00047470 *models[18];
    void *shadowBlock[1];
    Object_0003D790 *shadow[1];
    void *lineBlock[1];
    Object_00069F00 *line[1];
};

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x158c];
    Misc_0002F7F0 *loading;

    void func_0002F7F0(void *data, void **misc);
};

// Applies Misc.dat to the misc record: the table's eight entries are, in order, up to 3 textures, up to 10 more
// textures (counted at +0x38), up to 18 data blocks (copied), up to 18 models (Object_00047470, set up by their
// index), the shadow block and its model (Object_0003D790), the line block and its model (Object_00069F00). The models
// go into the record being loaded (+0x158c of object 7).
void Object_000265A0::func_0002F7F0(void *data, void **misc)
{
    Misc_0002F7F0 *record = (Misc_0002F7F0 *)misc;
    Table_0002F7F0 *table = (Table_0002F7F0 *)data;
    Entry_0002F7F0 *entry = &table->first;
    for (unsigned int i = 0; i < table->count; i++) {
        Table_0002F7F0 *sub;
        Entry_0002F7F0 *item;
        switch (i) {
        case 0:
            if (entry->size) {
                sub = (Table_0002F7F0 *)((char *)table + entry->data);
                item = &sub->first;
                for (unsigned int j = 0; j < sub->count && j < 3; j++) {
                    if (item->size)
                        record->textures[j] = data_00252790.func_0006E1C0((char *)sub + item->data);
                    item = (Entry_0002F7F0 *)((char *)sub + item->next);
                }
            }
            break;
        case 1:
            if (entry->size) {
                sub = (Table_0002F7F0 *)((char *)table + entry->data);
                item = &sub->first;
                for (unsigned int j = 0; j < sub->count && j < 10; j++) {
                    if (item->size)
                        record->others[j] = data_00252790.func_0006E1C0((char *)sub + item->data);
                    record->otherCount++;
                    item = (Entry_0002F7F0 *)((char *)sub + item->next);
                }
            }
            break;
        case 2:
            if (entry->size) {
                sub = (Table_0002F7F0 *)((char *)table + entry->data);
                item = &sub->first;
                for (unsigned int j = 0; j < sub->count && j < 18; j++) {
                    if (item->size) {
                        record->blocks[j] = operator new(item->size);
                        memcpy(record->blocks[j], (char *)sub + item->data, item->size);
                    }
                    item = (Entry_0002F7F0 *)((char *)sub + item->next);
                }
            }
            break;
        case 3:
            if (entry->size) {
                sub = (Table_0002F7F0 *)((char *)table + entry->data);
                item = &sub->first;
                for (unsigned int j = 0; j < sub->count && j < 18; j++) {
                    if (item->size) {
                        Header_0006E970 *header = (Header_0006E970 *)((char *)sub + item->data);
                        Frame_000479D0 *frame = (Frame_000479D0 *)((char *)header + 0x10);
                        func_0006E970(header, (Entry_0006E970 *)frame);
                        loading->models[j] = new Object_00047470;
                        loading->models[j]->flags &= ~0x8;
                        loading->models[j]->flags |= 0x8;
                        loading->models[j]->unknown_44 = func_0004EAA0(0);
                        loading->models[j]->unknown_60 = loading->blocks[j];
                        switch (j) {
                        case 0:
                            loading->models[j]->func_00047470(data_00251D6C, data_00251D74, frame);
                            loading->models[j]->mode = 2;
                            break;
                        case 1:
                            loading->models[j]->func_00047470(data_00251D6C, data_00251D74, frame);
                            loading->models[j]->mode = 2;
                            break;
                        case 3:
                            loading->models[j]->func_00048190(data_00251D6C, data_00251D74, frame);
                            loading->models[j]->mode = 2;
                            break;
                        case 4:
                            loading->models[j]->flags &= ~0x2;
                            loading->models[j]->flags |= 0x2;
                            loading->models[j]->func_00047470(data_00251D6C, data_00251D74, frame);
                            loading->models[j]->mode = 5;
                            break;
                        case 6:
                            loading->models[j]->flags &= ~0x2;
                            loading->models[j]->flags |= 0x2;
                            loading->models[j]->func_00048190(data_00251D6C, data_00251D74, frame);
                            loading->models[j]->mode = 5;
                            break;
                        case 7:
                            loading->models[j]->flags &= ~0x2;
                            loading->models[j]->flags |= 0x2;
                            loading->models[j]->func_00048190(data_00251D6C, data_00251D74, frame);
                            loading->models[j]->mode = 5;
                            break;
                        case 8:
                            loading->models[j]->flags &= ~0x2;
                            loading->models[j]->flags |= 0x2;
                            loading->models[j]->func_00048190(data_00251D6C, data_00251D74, frame);
                            loading->models[j]->mode = 5;
                            break;
                        case 9:
                            loading->models[j]->flags &= ~0x2;
                            loading->models[j]->flags |= 0x2;
                            loading->models[j]->func_00048190(data_00251D6C, data_00251D74, frame);
                            loading->models[j]->mode = 5;
                            break;
                        case 10:
                            loading->models[j]->flags &= ~0x2;
                            loading->models[j]->flags |= 0x2;
                            loading->models[j]->func_00048190(data_00251D6C, data_00251D74, frame);
                            loading->models[j]->mode = 5;
                            break;
                        case 11:
                            loading->models[j]->func_00048190(data_00251D6C, data_00251D74, frame);
                            loading->models[j]->mode = 2;
                            break;
                        case 12:
                            loading->models[j]->func_00048190(data_00251D6C, data_00251D74, frame);
                            loading->models[j]->mode = 2;
                            break;
                        case 13:
                            loading->models[j]->func_00048190(data_00251D6C, data_00251D74, frame);
                            loading->models[j]->mode = 2;
                            break;
                        case 14:
                            loading->models[j]->func_00048190(data_00251D6C, data_00251D74, frame);
                            loading->models[j]->mode = 2;
                            break;
                        case 5:
                            loading->models[j]->flags &= ~0x2;
                            loading->models[j]->flags |= 0x2;
                            loading->models[j]->func_00048190(data_00251D6C, data_00251D74, frame);
                            loading->models[j]->mode = 5;
                            break;
                        case 16:
                            loading->models[j]->flags &= ~0x2;
                            loading->models[j]->flags |= 0x2;
                            loading->models[j]->func_00048190(data_00251D6C, data_00251D74, frame);
                            loading->models[j]->mode = 5;
                            break;
                        case 17:
                            loading->models[j]->flags &= ~0x40;
                            loading->models[j]->flags |= 0x40;
                        case 15:
                            loading->models[j]->func_00047470(data_00251D6C, data_00251D74, frame);
                            loading->models[j]->mode = 2;
                            break;
                        default:
                            loading->models[j]->func_00048190(data_00251D6C, data_00251D74, frame);
                            break;
                        }
                    }
                    item = (Entry_0002F7F0 *)((char *)sub + item->next);
                }
            }
            break;
        case 4:
            if (entry->size) {
                sub = (Table_0002F7F0 *)((char *)table + entry->data);
                item = &sub->first;
                for (unsigned int j = 0; j < sub->count && j < 1; j++) {
                    if (item->size) {
                        record->shadowBlock[j] = operator new(item->size);
                        memcpy(record->shadowBlock[j], (char *)sub + item->data, item->size);
                    }
                    item = (Entry_0002F7F0 *)((char *)sub + item->next);
                }
            }
            break;
        case 5:
            if (entry->size) {
                sub = (Table_0002F7F0 *)((char *)table + entry->data);
                item = &sub->first;
                for (unsigned int j = 0; j < sub->count && j < 1; j++) {
                    if (item->size) {
                        Header_0006E970 *header = (Header_0006E970 *)((char *)sub + item->data);
                        Frame_000479D0 *frame = (Frame_000479D0 *)((char *)header + 0x10);
                        func_0006E970(header, (Entry_0006E970 *)frame);
                        loading->shadow[j] = new Object_0003D790;
                        loading->models[j]->flags &= ~0x8;
                        loading->models[j]->flags |= 0x8;
                        switch (j) {
                        case 0:
                            loading->shadow[j]->func_00048190(data_00251D6C, data_00251D74, frame);
                            loading->shadow[j]->unknown_60 = loading->shadowBlock[j];
                            loading->shadow[j]->unknown_44 = func_0004EAA0(j);
                            break;
                        }
                    }
                    item = (Entry_0002F7F0 *)((char *)sub + item->next);
                }
            }
            break;
        case 6:
            if (entry->size) {
                sub = (Table_0002F7F0 *)((char *)table + entry->data);
                item = &sub->first;
                for (unsigned int j = 0; j < sub->count && j < 1; j++) {
                    if (item->size) {
                        record->lineBlock[j] = operator new(item->size);
                        memcpy(record->lineBlock[j], (char *)sub + item->data, item->size);
                    }
                    item = (Entry_0002F7F0 *)((char *)sub + item->next);
                }
            }
            break;
        case 7:
            if (entry->size) {
                sub = (Table_0002F7F0 *)((char *)table + entry->data);
                item = &sub->first;
                for (unsigned int j = 0; j < sub->count && j < 1; j++) {
                    if (item->size) {
                        Header_0006E970 *header = (Header_0006E970 *)((char *)sub + item->data);
                        Frame_000479D0 *frame = (Frame_000479D0 *)((char *)header + 0x10);
                        func_0006E970(header, (Entry_0006E970 *)frame);
                        loading->line[j] = new Object_00069F00;
                        loading->models[j]->flags &= ~0x8;
                        loading->models[j]->flags |= 0x8;
                        switch (j) {
                        case 0:
                            loading->line[j]->flags &= ~0x2;
                            loading->line[j]->flags |= 0x2;
                            loading->line[j]->func_00048190(data_00251D6C, data_00251D74, frame);
                            loading->line[j]->unknown_60 = record->lineBlock[j];
                            break;
                        }
                    }
                    item = (Entry_0002F7F0 *)((char *)sub + item->next);
                }
            }
            break;
        }
        entry = (Entry_0002F7F0 *)((char *)table + entry->next);
    }
}
