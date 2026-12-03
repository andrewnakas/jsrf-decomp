/* sym: ??0Object_00047470@@QAE@XZ = 0x00048100 */
extern "C" void *memset(void *destination, int value, unsigned int size);
int func_00145CCB(char *buffer, const char *format, ...);
void func_000243B0(void *address);
char *func_00118650(int index);
int func_00119670(int first, int second);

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

struct Object_00043700 {
    int func_00043700();
};

extern Object_00043700 data_001FC724;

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
    char unknown_14[0x10];
    unsigned int flags;
    char unknown_28[0x1c];
    int unknown_44;
    char unknown_48[0x18];
    int *unknown_60;
    char unknown_64[0x10];
};

// An entry of a part of the garage file: its data, the next entry and the data's size.
struct Chunk_0002C360 {
    char *data;
    Chunk_0002C360 *next;
    unsigned int size;
};

// A part of the garage file (set up by func_000252E0): its number of entries, then the entries from +0x10.
struct Block_0002C360 {
    int unknown_00;
    unsigned int count;
    int unknown_08[2];
    Chunk_0002C360 first;
};

// A node of the list of parts (from +0x10 of the file).
struct Part_0002C360 {
    Block_0002C360 *block;
    Part_0002C360 *next;
};

// A garage (0x40 bytes): its number, two sets of textures (0x252790), blocks for the models, models
// (Object_00047470), headers (func_0006EA40) and other blocks, each with its count, the kept .bin file and its links
// in the list at +0x1724 of object 7.
struct Garage_0002C360 {
    int id;
    int *textures;
    int textureCount;
    int *others;
    int otherCount;
    int **blocks;
    int blockCount;
    Object_00047470 **models;
    int modelCount;
    Header_0006EA40 **headers;
    int headerCount;
    void **extras;
    int extraCount;
    void *file;
    Garage_0002C360 **link;
    Garage_0002C360 *next;
};

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x15c4];
    int unknown_15c4;
    char unknown_15c8[0x15c];
    Garage_0002C360 *garages;
    Garage_0002C360 **tail;
    Garage_0002C360 *garage;
    int id;
    int step;
    int unknown_1738;
    void *file;
    Block_0002C360 *block;
    Part_0002C360 *parts;
    int pending;

    int func_00025400();
    int func_00025DD0(const char *path, void **data);
    int func_0002C360();
};

// Loads the garage at +0x1730 a step at a time (+0x1734), unless it is already in the list at +0x1724:
// D:\Media\Garage\GarageLN.bin (by language, func_00043700; kept) with three parts of blocks (the second handed to
// func_0006EA40), then GarageLN.dat (freed) with two sets of textures and the models (flag 0x40 for some models of
// garages 0 and 1), then appends the garage to the list; garages other than 0 also load file 0x38 (func_00119670) and set
// +0x15c4. Returns 1 once done (and clears +0x1748), else 0.
int Object_000265A0::func_0002C360()
{
    Chunk_0002C360 *chunk;
    Block_0002C360 *block;
    unsigned int i;
    switch (step) {
    case 0:
        for (Garage_0002C360 *other = garages; other; other = other->next) {
            if (other->id == id) {
                step = 31;
                return 0;
            }
        }
        garage = new Garage_0002C360;
        memset(garage, 0, sizeof(Garage_0002C360));
        garage->id = id;
        step = 1;
        break;
    case 1: {
        char path[0x100];
        int language = data_001FC724.func_00043700();
        func_00145CCB(path, "D:\\Media\\Garage\\Garage%1d%1d.bin", language, garage->id);
        if (func_00025DD0(path, &file))
            step = 2;
        break;
    }
    case 2:
        if (!func_00025400())
            break;
        func_000252E0((Block_000252E0 *)file);
        parts = (Part_0002C360 *)((char *)file + 0x10);
        step = 4;
        break;
    case 4:
        step = 5;
    case 5:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        garage->blocks = new int *[block->count];
        step = 6;
    case 6:
        for (i = 0; i < block->count; i++) {
            if (chunk->size)
                garage->blocks[i] = (int *)chunk->data;
            else
                garage->blocks[i] = 0;
            garage->blockCount++;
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
        chunk = &(block = this->block)->first;
        garage->headers = new Header_0006EA40 *[block->count];
        step = 9;
    case 9:
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                garage->headers[i] = (Header_0006EA40 *)chunk->data;
                func_0006EA40(garage->headers[i]);
            } else {
                garage->headers[i] = 0;
            }
            garage->headerCount++;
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
        chunk = &(block = this->block)->first;
        garage->extras = new void *[block->count];
        step = 12;
    case 12:
        for (i = 0; i < block->count; i++) {
            if (chunk->size)
                garage->extras[i] = chunk->data;
            else
                garage->extras[i] = 0;
            garage->extraCount++;
            chunk = chunk->next;
        }
        step = 3;
        break;
    case 3:
        garage->file = file;
        file = 0;
        step = 13;
        break;
    case 13: {
        char path[0x100];
        int language = data_001FC724.func_00043700();
        func_00145CCB(path, "D:\\Media\\Garage\\Garage%1d%1d.dat", language, garage->id);
        if (func_00025DD0(path, &file))
            step = 14;
        break;
    }
    case 14:
        if (!func_00025400())
            break;
        func_000252E0((Block_000252E0 *)file);
        parts = (Part_0002C360 *)((char *)file + 0x10);
        step = 16;
        break;
    case 16:
        step = 17;
    case 17:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        garage->textures = new int[block->count];
        step = 18;
    case 18:
        for (i = 0; i < block->count; i++) {
            garage->textures[i] = data_00252790.func_0006E1C0(chunk->data);
            garage->textureCount++;
            chunk = chunk->next;
        }
        step = 19;
        break;
    case 19:
        step = 20;
    case 20:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        garage->others = new int[block->count];
        step = 21;
    case 21:
        for (i = 0; i < block->count; i++) {
            if (chunk->size)
                garage->others[i] = data_00252790.func_0006E1C0(chunk->data);
            else
                garage->others[i] = 0;
            garage->otherCount++;
            chunk = chunk->next;
        }
        step = 22;
        break;
    case 22:
        step = 23;
    case 23:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        garage->models = new Object_00047470 *[block->count];
        step = 24;
    case 24:
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                char *data = chunk->data + 0x10;
                func_0006E970((Header_0006E970 *)chunk->data, (Entry_0006E970 *)data);
                garage->models[i] = new Object_00047470;
                switch (garage->id) {
                case 0:
                    switch (i) {
                    case 0x13:
                    case 0x15:
                    case 0x17:
                    case 0x19:
                    case 0x38:
                    case 0x39:
                    case 0x3a:
                    case 0x3b:
                    case 0x3c:
                    case 0x44:
                    case 0x45:
                    case 0x46:
                    case 0x47:
                    case 0x48:
                    case 0x49:
                    case 0x4c:
                    case 0x4d:
                    case 0x50:
                    case 0x51:
                        garage->models[i]->flags &= ~0x40;
                        garage->models[i]->flags |= 0x40;
                    }
                    break;
                case 1:
                    switch (i) {
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 8:
                    case 9:
                        garage->models[i]->flags &= ~0x40;
                        garage->models[i]->flags |= 0x40;
                    }
                    break;
                }
                garage->models[i]->func_00048190(data_00251D6C, data_00251D74, (Frame_000479D0 *)data);
                garage->models[i]->unknown_60 = garage->blocks[i];
                if (garage->id == 0) {
                    switch (i) {
                    case 0xd:
                        garage->models[i]->unknown_44 = garage->others[0];
                        garage->models[i]->unknown_10 = 2;
                    }
                }
                garage->models[i]->flags &= ~1;
                garage->models[i]->flags &= ~8;
            } else {
                garage->models[i] = 0;
            }
            garage->modelCount++;
            chunk = chunk->next;
        }
        step = 30;
        break;
    case 30:
        step = garage->id ? 25 : 31;
        garage->link = tail;
        *tail = garage;
        tail = &garage->next;
        garage = 0;
        func_000243B0(file);
        file = 0;
        break;
    case 25:
        step = 26;
    case 26:
        if (func_00025DD0(func_00118650(0x38), &file))
            step = 27;
        break;
    case 27:
        if (!func_00025400())
            break;
        func_00119670(0x38, (int)file);
        func_000243B0(file);
        unknown_15c4 = 1;
        step = 31;
        break;
    case 31:
        pending = 0;
        return 1;
    }
    return 0;
}
