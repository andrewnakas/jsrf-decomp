/* sym: ??0Object_00047470@@QAE@XZ = 0x00048100 */
extern "C" void *memset(void *destination, int value, unsigned int size);
int func_00145CCB(char *buffer, const char *format, ...);
void func_000243B0(void *address);

struct Block_000252E0;

void func_000252E0(Block_000252E0 *block);

struct Header_0006E970;
struct Entry_0006E970;

void __stdcall func_0006E970(Header_0006E970 *header, Entry_0006E970 *entry);

struct Header_0006EA40;

void __stdcall func_0006EA40(Header_0006EA40 *header);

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

    char unknown_04[0x20];
    unsigned int flags;
    char unknown_28[0x38];
    int *unknown_60;
    char unknown_64[0x10];
};

// An entry of a part of the map file: its data, the next entry and the data's size.
struct Chunk_00035640 {
    char *data;
    Chunk_00035640 *next;
    unsigned int size;
};

// A part of the map file (set up by func_000252E0): its number of entries, then the entries from +0x10.
struct Block_00035640 {
    int unknown_00;
    unsigned int count;
    int unknown_08[2];
    Chunk_00035640 first;
};

// A node of the list of parts (from +0x10 of the file).
struct Part_00035640 {
    Block_00035640 *block;
    Part_00035640 *next;
};

// A stage map (0x38 bytes): its stage, textures (0x252790), blocks for the models, models (Object_00047470),
// headers (func_0006EA40) and other blocks, each with its count, the kept .bin file and its links in the list at
// +0x1680 of object 7.
struct Map_00035640 {
    int stage;
    int *textures;
    int textureCount;
    int **blocks;
    int blockCount;
    Object_00047470 **models;
    int modelCount;
    Header_0006EA40 **headers;
    int headerCount;
    void **others;
    int otherCount;
    void *file;
    Map_00035640 **link;
    Map_00035640 *next;
};

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x1680];
    Map_00035640 *maps;
    Map_00035640 **tail;
    Map_00035640 *map;
    int stage;
    int step;
    int unknown_1694;
    void *file;
    Block_00035640 *block;
    Part_00035640 *parts;
    Block_00035640 *current;
    int unknown_16a8;
    int pending;

    int func_00025400();
    int func_00025DD0(const char *path, void **data);
    int func_00035640();
};

// Loads the map of the stage at +0x168c a step at a time (+0x1690), unless it is already in the list at +0x1680:
// D:\Media\Disp\map\stageNN.bin (kept) with three parts of blocks (the third handed to func_0006EA40), then
// stageNN.dat (freed) with the textures and the models (the models of stage 0 by part index with flag 0x40 for
// most), then appends the map to the list. Returns 1 once done (and clears +0x16ac), else 0.
int Object_000265A0::func_00035640()
{
    Chunk_00035640 *chunk;
    Block_00035640 *block;
    unsigned int i;
    switch (step) {
    case 0:
        for (Map_00035640 *other = maps; other; other = other->next) {
            if (other->stage == stage) {
                step = 23;
                return 0;
            }
        }
        map = new Map_00035640;
        memset(map, 0, sizeof(Map_00035640));
        map->stage = stage;
        step = 1;
        break;
    case 1: {
        char path[0x100];
        func_00145CCB(path, "D:\\Media\\Disp\\map\\stage%02d.bin", map->stage);
        if (func_00025DD0(path, &file))
            step = 2;
        break;
    }
    case 2:
        if (!func_00025400())
            break;
        func_000252E0((Block_000252E0 *)file);
        parts = (Part_00035640 *)((char *)file + 0x10);
        step = 4;
        break;
    case 4:
        unknown_1694 = 0;
        step = 5;
    case 5:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = current = this->block)->first;
        map->blocks = new int *[block->count];
        step = 6;
    case 6:
        for (i = 0; i < block->count; i++) {
            if (chunk->size)
                map->blocks[i] = (int *)chunk->data;
            else
                map->blocks[i] = 0;
            map->blockCount++;
            chunk = chunk->next;
        }
        step = 7;
        break;
    case 7:
        step = 8;
    case 8:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = current = this->block)->first;
        map->headers = new Header_0006EA40 *[block->count];
        step = 9;
    case 9:
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                map->headers[i] = (Header_0006EA40 *)chunk->data;
                func_0006EA40(map->headers[i]);
            } else {
                map->headers[i] = 0;
            }
            map->headerCount++;
            chunk = chunk->next;
        }
        step = 10;
        break;
    case 10:
        step = 11;
    case 11:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = current = this->block)->first;
        map->others = new void *[block->count];
        step = 12;
    case 12:
        for (i = 0; i < block->count; i++) {
            if (chunk->size)
                map->others[i] = chunk->data;
            else
                map->others[i] = 0;
            map->otherCount++;
            chunk = chunk->next;
        }
        step = 3;
        break;
    case 3:
        map->file = file;
        file = 0;
        step = 13;
    case 13: {
        char path[0x100];
        func_00145CCB(path, "D:\\Media\\Disp\\map\\stage%02d.dat", map->stage);
        if (func_00025DD0(path, &file))
            step = 14;
        break;
    }
    case 14:
        if (!func_00025400())
            break;
        func_000252E0((Block_000252E0 *)file);
        parts = (Part_00035640 *)((char *)file + 0x10);
        step = 16;
        break;
    case 16:
        unknown_1694 = 0;
        step = 17;
    case 17:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = current = this->block)->first;
        map->textures = new int[block->count];
        step = 18;
    case 18:
        for (i = 0; i < block->count; i++) {
            if (chunk->size)
                map->textures[i] = data_00252790.func_0006E1C0(chunk->data);
            else
                map->textures[i] = 0;
            map->textureCount++;
            chunk = chunk->next;
        }
        step = 19;
        break;
    case 19:
        unknown_1694 = 0;
        step = 20;
    case 20:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = current = this->block)->first;
        map->models = new Object_00047470 *[block->count];
        step = 21;
    case 21:
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                char *data = chunk->data + 0x10;
                func_0006E970((Header_0006E970 *)chunk->data, (Entry_0006E970 *)data);
                map->models[i] = new Object_00047470;
                if (map->stage) {
                    map->models[i]->func_00048190(data_00251D6C, data_00251D74, (Frame_000479D0 *)data);
                } else {
                    switch (i) {
                    default:
                        map->models[i]->flags &= ~0x40;
                        map->models[i]->flags |= 0x40;
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 14:
                    case 15:
                    case 18:
                    case 19:
                    case 22:
                        map->models[i]->func_00048190(data_00251D6C, data_00251D74, (Frame_000479D0 *)data);
                    }
                }
                map->models[i]->unknown_60 = map->blocks[i];
            } else {
                map->models[i] = 0;
            }
            map->modelCount++;
            chunk = chunk->next;
        }
        step = 22;
        break;
    case 22:
        map->link = tail;
        *tail = map;
        tail = &map->next;
        map = 0;
        func_000243B0(file);
        file = 0;
        step = 23;
        break;
    case 23:
        pending = 0;
        return 1;
    }
    return 0;
}
