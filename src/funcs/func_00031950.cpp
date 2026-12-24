/* sym: ??0Object_000416C0@@QAE@XZ = 0x000416C0 */
/* sym: ??0Object_0003D790@@QAE@XZ = 0x0003D790 */
/* sym: ??0Object_00069F00@@QAE@XZ = 0x00069A30 */
extern "C" void *memcpy(void *destination, const void *source, unsigned int size);

void *operator new(unsigned int size);

struct Header_0006E970;
struct Entry_0006E970;

void __stdcall func_0006E970(Header_0006E970 *header, Entry_0006E970 *entry);
int func_0004EAA0(int index);

struct Frame_000479D0;

// The base of the tables at 0x1CA490, 0x1CA5A8, 0x1CA5CC and 0x1CAA8C (constructor 0x48100).
struct Object_00047470 {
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
struct Entry_00031950 {
    unsigned int data;
    unsigned int next;
    unsigned int size;

    unsigned int dataOffset() const
    {
        return data;
    }
};

struct Table_00031950 {
    int unknown_00;
    unsigned int count;
    char unknown_08[0x8];
    Entry_00031950 first;
};

// A loaded player: its textures, copied data blocks and models.
struct Player_00032C70 {
    char unknown_000[0x20];
    int texture;
    int textures[10];
    unsigned int textureCount;
    void *blocks[13];
    Object_000416C0 *parts[13];
    void *shadowBlock[1];
    Object_0003D790 *shadow[1];
    void *lineBlock[1];
    Object_00069F00 *line[1];
    void *extraBlocks[10];
    Object_000416C0 *extras[10];
};

// Object 7.
struct Object_000265A0 {
    char unknown_000[0x1ec];
    Player_00032C70 *player;

    void func_00031950(void *data, Player_00032C70 *player);
};

// Fills a player from its <name>.dat: the table's ten entries are, in order, up to 13 data blocks (copied), up to 13
// parts (Object_000416C0, the first one without flag 2), the shadow block and its model (Object_0003D790), the line
// block and its model (Object_00069F00), up to 10 extra blocks and up to 10 extra models (each given the matching
// block of the player at +0x1ec), the textures (appended to +0x24) and the one texture at +0x20.
void Object_000265A0::func_00031950(void *data, Player_00032C70 *player)
{
    Table_00031950 *table = (Table_00031950 *)data;
    Entry_00031950 *entry = &table->first;
    for (unsigned int i = 0; i < table->count; i++) {
        Table_00031950 *sub;
        Entry_00031950 *item;
        unsigned int j;
        switch (i) {
        case 0:
            if (entry->size) {
                sub = (Table_00031950 *)((char *)table + entry->data);
                item = &sub->first;
                for (j = 0; j < sub->count && j < 13; j++) {
                    if (item->size) {
                        player->blocks[j] = operator new(item->size);
                        memcpy(player->blocks[j], (char *)sub + item->dataOffset(), item->size);
                    }
                    item = (Entry_00031950 *)((char *)sub + item->next);
                }
            }
            break;
        case 1:
            if (entry->size) {
                sub = (Table_00031950 *)((char *)table + entry->data);
                item = &sub->first;
                for (j = 0; j < sub->count && j < 13; j++) {
                    if (item->size) {
                        Header_0006E970 *header = (Header_0006E970 *)((char *)sub + item->dataOffset());
                        Frame_000479D0 *frame = (Frame_000479D0 *)((char *)header + 0x10);
                        func_0006E970(header, (Entry_0006E970 *)frame);
                        player->parts[j] = new Object_000416C0;
                        player->parts[j]->flags &= ~0x2;
                        player->parts[j]->flags |= 0x2;
                        player->parts[j]->flags &= ~0x8;
                        // FAKEMATCH: `|= 0` does nothing. It keeps the loads of the part and its flags before the test of `j`, where
                        // retail has them (0x31ABC, 0x31ABE).
                        player->parts[j]->flags |= 0;
                        if (j) {
                            player->parts[j]->flags &= ~0x4;
                            player->parts[j]->flags |= 0x4;
                        }
                        player->parts[j]->func_00047470(data_00251D6C, data_00251D74, frame);
                        player->parts[j]->unknown_60 = player->blocks[j];
                        player->parts[j]->unknown_44 = func_0004EAA0(0);
                        player->parts[j]->unknown_84 = 0x102;
                        player->parts[j]->mode = 5;
                    }
                    item = (Entry_00031950 *)((char *)sub + item->next);
                }
            }
            break;
        case 2:
            if (entry->size) {
                sub = (Table_00031950 *)((char *)table + entry->data);
                item = &sub->first;
                for (j = 0; j < sub->count && j < 1; j++) {
                    if (item->size) {
                        player->shadowBlock[j] = operator new(item->size);
                        memcpy(player->shadowBlock[j], (char *)sub + item->dataOffset(), item->size);
                    }
                    item = (Entry_00031950 *)((char *)sub + item->next);
                }
            }
            break;
        case 3:
            if (entry->size) {
                sub = (Table_00031950 *)((char *)table + entry->data);
                item = &sub->first;
                for (j = 0; j < sub->count && j < 1; j++) {
                    if (item->size) {
                        Header_0006E970 *header = (Header_0006E970 *)((char *)sub + item->dataOffset());
                        Frame_000479D0 *frame = (Frame_000479D0 *)((char *)header + 0x10);
                        func_0006E970(header, (Entry_0006E970 *)frame);
                        player->shadow[j] = new Object_0003D790;
                        player->shadow[j]->flags &= ~0x4;
                        player->shadow[j]->flags |= 0x4;
                        player->shadow[j]->func_00048190(data_00251D6C, data_00251D74, frame);
                        player->shadow[j]->unknown_60 = player->shadowBlock[j];
                        player->shadow[j]->unknown_44 = func_0004EAA0(0);
                    }
                    item = (Entry_00031950 *)((char *)sub + item->next);
                }
            }
            break;
        case 4:
            if (entry->size) {
                sub = (Table_00031950 *)((char *)table + entry->data);
                item = &sub->first;
                for (j = 0; j < sub->count && j < 1; j++) {
                    if (item->size) {
                        player->lineBlock[j] = operator new(item->size);
                        memcpy(player->lineBlock[j], (char *)sub + item->dataOffset(), item->size);
                    }
                    item = (Entry_00031950 *)((char *)sub + item->next);
                }
            }
            break;
        case 5:
            if (entry->size) {
                sub = (Table_00031950 *)((char *)table + entry->data);
                item = &sub->first;
                for (j = 0; j < sub->count && j < 1; j++) {
                    if (item->size) {
                        Header_0006E970 *header = (Header_0006E970 *)((char *)sub + item->dataOffset());
                        Frame_000479D0 *frame = (Frame_000479D0 *)((char *)header + 0x10);
                        func_0006E970(header, (Entry_0006E970 *)frame);
                        player->line[j] = new Object_00069F00;
                        player->line[j]->flags &= ~0x2;
                        player->line[j]->flags |= 0x2;
                        player->line[j]->func_00048190(data_00251D6C, data_00251D74, frame);
                        player->line[j]->unknown_60 = player->lineBlock[j];
                    }
                    item = (Entry_00031950 *)((char *)sub + item->next);
                }
            }
            break;
        case 6:
            if (entry->size) {
                sub = (Table_00031950 *)((char *)table + entry->data);
                item = &sub->first;
                for (j = 0; j < sub->count && j < 10; j++) {
                    if (item->size) {
                        player->extraBlocks[j] = operator new(item->size);
                        memcpy(player->extraBlocks[j], (char *)sub + item->dataOffset(), item->size);
                    }
                    item = (Entry_00031950 *)((char *)sub + item->next);
                }
            }
            break;
        case 7:
            if (entry->size) {
                sub = (Table_00031950 *)((char *)table + entry->data);
                item = &sub->first;
                for (j = 0; j < sub->count && j < 10; j++) {
                    if (item->size) {
                        Header_0006E970 *header = (Header_0006E970 *)((char *)sub + item->dataOffset());
                        Frame_000479D0 *frame = (Frame_000479D0 *)((char *)header + 0x10);
                        func_0006E970(header, (Entry_0006E970 *)frame);
                        player->extras[j] = new Object_000416C0;
                        player->extras[j]->flags &= ~0x2;
                        player->extras[j]->flags |= 0x2;
                        player->extras[j]->func_00047470(data_00251D6C, data_00251D74, frame);
                        player->extras[j]->unknown_60 = this->player->extraBlocks[j];
                        player->extras[j]->unknown_44 = func_0004EAA0(0);
                        player->extras[j]->unknown_84 = 0x102;
                        player->extras[j]->mode = 5;
                        player->extras[j]->flags &= ~0x8;
                        // FAKEMATCH: `|= 0` does nothing. It steers the scratch registers of the stores before it (0x31F45 to 0x31F67);
                        // without it eax, ecx and edx trade places there.
                        player->extras[j]->flags |= 0;
                    }
                    item = (Entry_00031950 *)((char *)sub + item->next);
                }
            }
            break;
        case 8:
            if (entry->size) {
                sub = (Table_00031950 *)((char *)table + entry->data);
                item = &sub->first;
                for (j = 0; j < sub->count; j++) {
                    if (item->size) {
                        player->textures[player->textureCount] = data_00252790.func_0006E1C0((char *)sub + item->dataOffset());
                        player->textureCount++;
                    }
                    item = (Entry_00031950 *)((char *)sub + item->next);
                }
            }
            break;
        case 9:
            if (entry->size) {
                sub = (Table_00031950 *)((char *)table + entry->data);
                item = &sub->first;
                for (j = 0; j < sub->count && j < 1; j++) {
                    if (item->size)
                        (&player->texture)[j] = data_00252790.func_0006E1C0((char *)sub + item->dataOffset());
                    item = (Entry_00031950 *)((char *)sub + item->next);
                }
            }
            break;
        }
        entry = (Entry_00031950 *)((char *)table + entry->next);
    }
}
