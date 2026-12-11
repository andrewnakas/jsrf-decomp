struct Frame_000479D0;
/* sym: ??0Object_00047470@@QAE@XZ = 0x00048100 */
extern "C" void *memcpy(void *, const void *, unsigned int);

void *__cdecl operator new(unsigned int size);

struct Device_00251D6C;
struct Interface_00251D74;
extern Device_00251D6C *data_00251D6C;
extern Interface_00251D74 *data_00251D74;

struct Header_0006E970;
struct Entry_0006E970;
void __stdcall func_0006E970(Header_0006E970 *header, Entry_0006E970 *entry);

struct Object_0006E130 {
    int func_0006E1C0(void *data);
};
extern Object_0006E130 data_00252790;

struct Object_00047470 {
    Object_00047470();
    virtual ~Object_00047470();
    virtual void func_00048190(void *first, void *second, Frame_000479D0 *frame);

    char unknown_04[0xc];
    int mode;
    char unknown_14[0x10];
    unsigned int flags;
    char unknown_28[0x38];
    void *idBlock;
    char unknown_64[0x10];
};

// An entry of a packed file: where its data starts and where the next entry is (both from the start of the block
// holding it) and the size of the data.
struct Chunk_0006A3C0 {
    unsigned int offset;
    unsigned int next;
    unsigned int size;
    int unknown_0c;
};

// A packed block: its number of entries, the first of them at +0x10.
struct Block_0006A3C0 {
    int unknown_00;
    unsigned int count;
    int unknown_08[2];
    Chunk_0006A3C0 first;
};

struct Object_0006A720 {
    char unknown_000[0x82c];
    Object_00047470 *models[10][5];
    void *blocks[10][5];
    char unknown_9bc[0x194];
    int textures[0x28];
    unsigned int textureCount;
    int others[10];
    int extras[10];

    void func_0006A3C0(void *data);
};

// Reads the stage's t.dat: of its first 20 entries the even ones hold up to five blocks of each pair (copied into new
// memory at +0x8f4) and the odd ones up to five models (prepared by func_0006E970, built as Object_00047470 and set up
// with those blocks at +0x82c); entry 20 adds up to five textures (data_00252790's func_0006E1C0) to the list at
// +0xb50, entries 21 and 22 fill up to ten textures at +0xbf4 and +0xc1c.
void Object_0006A720::func_0006A3C0(void *data)
{
    Block_0006A3C0 *file = (Block_0006A3C0 *)data;
    Chunk_0006A3C0 *chunk = &file->first;
    unsigned int j;
    for (unsigned int i = 0; i < file->count; i++) {
        if (i < 20) {
            unsigned int pair = i >> 1;
            if (i & 1) {
                if (chunk->size) {
                    Block_0006A3C0 *block = (Block_0006A3C0 *)((char *)data + chunk->offset);
                    Chunk_0006A3C0 *part = &block->first;
                    for (j = 0; j < block->count && j < 5; j++) {
                        if (part->size) {
                            Header_0006E970 *header = (Header_0006E970 *)((char *)block + part->offset);
                            Entry_0006E970 *entry = (Entry_0006E970 *)((char *)header + 0x10);
                            func_0006E970(header, entry);
                            models[pair][j] = new Object_00047470();
                            models[pair][j]->flags &= ~2;
                            models[pair][j]->flags &= ~8;
                            models[pair][j]->flags |= 8;
                            models[pair][j]->func_00048190(data_00251D6C, data_00251D74, (Frame_000479D0 *)entry);
                            models[pair][j]->idBlock = blocks[pair][j];
                            models[pair][j]->mode = 0;
                        }
                        part = (Chunk_0006A3C0 *)((char *)block + part->next);
                    }
                }
            } else {
                if (chunk->size) {
                    Block_0006A3C0 *block = (Block_0006A3C0 *)((char *)data + chunk->offset);
                    Chunk_0006A3C0 *part = &block->first;
                    for (j = 0; j < block->count && j < 5; j++) {
                        if (part->size) {
                            blocks[pair][j] = operator new(part->size);
                            memcpy(blocks[pair][j], (char *)block + part->offset, part->size);
                        }
                        part = (Chunk_0006A3C0 *)((char *)block + part->next);
                    }
                }
            }
        } else {
            switch (i) {
            case 20:
                if (chunk->size) {
                    Block_0006A3C0 *block = (Block_0006A3C0 *)((char *)data + chunk->offset);
                    Chunk_0006A3C0 *part = &block->first;
                    for (j = 0; j < block->count && j < 5; j++) {
                        if (part->size) {
                            char *record = (char *)block + part->offset;
                            textures[textureCount] = data_00252790.func_0006E1C0(record);
                            textureCount++;
                        }
                        part = (Chunk_0006A3C0 *)((char *)block + part->next);
                    }
                }
                break;
            case 21:
                if (chunk->size) {
                    Block_0006A3C0 *block = (Block_0006A3C0 *)((char *)data + chunk->offset);
                    Chunk_0006A3C0 *part = &block->first;
                    for (j = 0; j < block->count && j < 10; j++) {
                        if (part->size) {
                            char *record = (char *)block + part->offset;
                            others[j] = data_00252790.func_0006E1C0(record);
                        }
                        part = (Chunk_0006A3C0 *)((char *)block + part->next);
                    }
                }
                break;
            case 22:
                if (chunk->size) {
                    Block_0006A3C0 *block = (Block_0006A3C0 *)((char *)data + chunk->offset);
                    Chunk_0006A3C0 *part = &block->first;
                    for (j = 0; j < block->count && j < 10; j++) {
                        if (part->size) {
                            char *record = (char *)block + part->offset;
                            extras[j] = data_00252790.func_0006E1C0(record);
                        }
                        part = (Chunk_0006A3C0 *)((char *)block + part->next);
                    }
                }
                break;
            }
        }
        chunk = (Chunk_0006A3C0 *)((char *)data + chunk->next);
    }
}
