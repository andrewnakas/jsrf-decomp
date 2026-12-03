/* sym: ??0Object_00047470@@QAE@XZ = 0x00048100 */
extern "C" void *memset(void *destination, int value, unsigned int size);
extern "C" char *strcpy(char *destination, const char *source);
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

struct Object_00043700 {
    int func_00043700();
};

extern Object_00043700 data_001FC724;

struct Frame_000479D0;
struct Device_00251D6C;

extern Device_00251D6C *data_00251D6C;

// The graphics interface; slot 4 makes a buffer of the given size.
struct Interface_00251D74 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4(unsigned int size, int flags, void **buffer);
};

extern Interface_00251D74 *data_00251D74;

// The model base class (table 0x1CAA8C, 0x74 bytes); slot 3 builds it from model data into a buffer.
struct Object_00047470 {
    Object_00047470();
    virtual ~Object_00047470();
    virtual void func_00048190(void *first, void *second, Frame_000479D0 *frame);
    virtual void func_00047470(void *first, void *second, Frame_000479D0 *frame);
    virtual void func_00048390(void *first, void *second, Frame_000479D0 *frame);

    char unknown_04[0xc];
    int unknown_10;
    int unknown_14;
    int unknown_18;
    char unknown_1c[8];
    unsigned int flags;
    char unknown_28[0x1c];
    int unknown_44;
    char unknown_48[0x18];
    int *unknown_60;
    char unknown_64[0x10];
};

// An entry of a part of the sprite file: its data, the next entry and the data's size.
struct Chunk_000348A0 {
    char *data;
    Chunk_000348A0 *next;
    unsigned int size;
};

// A part of the sprite file (set up by func_000252E0): its number of entries, then the entries from +0x10.
struct Block_000348A0 {
    int unknown_00;
    unsigned int count;
    int unknown_08[2];
    Chunk_000348A0 first;
};

// A node of the list of parts (from +0x10 of the file).
struct Part_000348A0 {
    Block_000348A0 *block;
    Part_000348A0 *next;
};

// The display sprites (0x28 bytes): textures (0x252790), blocks for the models, models (Object_00047470, slot 3)
// and headers (func_0006EA40), each with its count, the kept .bin file and the buffer for the models.
struct Sprites_000348A0 {
    int *textures;
    int textureCount;
    int **blocks;
    int blockCount;
    Object_00047470 **models;
    int modelCount;
    Header_0006EA40 **headers;
    int headerCount;
    void *file;
    void *buffer;
};

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x15fc];
    Sprites_000348A0 *sprites;
    Sprites_000348A0 *current;
    int step;
    int unknown_1608;
    void *file;
    Block_000348A0 *block;
    Part_000348A0 *parts;
    int pending;

    int func_00025400();
    int func_00025DD0(const char *path, void **data);
    int func_000348A0();
};

// Loads the display sprites a step at a time (+0x1604) unless they are loaded (+0x15fc): D:\Media\Disp\SprNormN.bin
// by language (kept) with two parts of blocks (the second handed to func_0006EA40), then SprNormN.dat (freed) with
// the textures and the models, which get flags and kinds by their index. Returns 1 once done (and clears +0x1618),
// else 0.
int Object_000265A0::func_000348A0()
{
    Chunk_000348A0 *chunk;
    Block_000348A0 *block;
    unsigned int i;
    switch (step) {
    case 0:
        if (sprites) {
            step = 20;
            break;
        }
        current = new Sprites_000348A0;
        memset(current, 0, sizeof(Sprites_000348A0));
        step = 1;
        break;
    case 1: {
        char path[0x100];
        switch (data_001FC724.func_00043700()) {
        case 1:
            strcpy(path, "D:\\Media\\Disp\\SprNorm1.bin");
            break;
        case 2:
            strcpy(path, "D:\\Media\\Disp\\SprNorm2.bin");
            break;
        case 3:
            strcpy(path, "D:\\Media\\Disp\\SprNorm3.bin");
            break;
        case 4:
            strcpy(path, "D:\\Media\\Disp\\SprNorm4.bin");
            break;
        default:
            strcpy(path, "D:\\Media\\Disp\\SprNorm.bin");
            break;
        }
        if (func_00025DD0(path, &file))
            step = 2;
        break;
    }
    case 2:
        if (!func_00025400())
            break;
        func_000252E0((Block_000252E0 *)file);
        parts = (Part_000348A0 *)((char *)file + 0x10);
        step = 4;
        break;
    case 4:
        step = 5;
    case 5:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        current->blocks = new int *[block->count];
        step = 6;
    case 6:
        for (i = 0; i < block->count; i++) {
            if (chunk->size)
                current->blocks[i] = (int *)chunk->data;
            else
                current->blocks[i] = 0;
            current->blockCount++;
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
        current->headers = new Header_0006EA40 *[block->count];
        step = 9;
    case 9:
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                current->headers[i] = (Header_0006EA40 *)chunk->data;
                func_0006EA40(current->headers[i]);
            } else {
                current->headers[i] = 0;
            }
            current->headerCount++;
            chunk = chunk->next;
        }
        step = 3;
        break;
    case 3:
        current->file = file;
        file = 0;
        step = 10;
    case 10: {
        char path[0x100];
        switch (data_001FC724.func_00043700()) {
        case 1:
            strcpy(path, "D:\\Media\\Disp\\SprNorm1.dat");
            break;
        case 2:
            strcpy(path, "D:\\Media\\Disp\\SprNorm2.dat");
            break;
        case 3:
            strcpy(path, "D:\\Media\\Disp\\SprNorm3.dat");
            break;
        case 4:
            strcpy(path, "D:\\Media\\Disp\\SprNorm4.dat");
            break;
        default:
            strcpy(path, "D:\\Media\\Disp\\SprNorm.dat");
            break;
        }
        if (func_00025DD0(path, &file))
            step = 11;
        break;
    }
    case 11:
        if (!func_00025400())
            break;
        func_000252E0((Block_000252E0 *)file);
        parts = (Part_000348A0 *)((char *)file + 0x10);
        step = 13;
        break;
    case 13:
        step = 14;
    case 14:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        current->textures = new int[block->count];
        step = 15;
    case 15:
        for (i = 0; i < block->count; i++) {
            if (chunk->size)
                current->textures[i] = data_00252790.func_0006E1C0(chunk->data);
            current->textureCount++;
            chunk = chunk->next;
        }
        step = 16;
        break;
    case 16:
        step = 17;
    case 17:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        current->models = new Object_00047470 *[block->count];
        step = 18;
    case 18: {
        unsigned int size = 0;
        Chunk_000348A0 *entry = chunk;
        for (i = 0; i < block->count; i++) {
            if (entry->size) {
                unsigned int *header = (unsigned int *)entry->data;
                size += header[1];
            }
            entry = entry->next;
        }
        data_00251D74->slot4(size, 0, &current->buffer);
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                char *data = chunk->data + 0x10;
                func_0006E970((Header_0006E970 *)chunk->data, (Entry_0006E970 *)data);
                current->models[i] = new Object_00047470;
                switch (i) {
                case 0x5: case 0x6: case 0x7: case 0x8: case 0x9: case 0xb:
                case 0x1c: case 0x1d: case 0x1e: case 0x1f: case 0x20: case 0x21:
                case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27:
                case 0x28: case 0x29: case 0x2a: case 0x2b: case 0x2c: case 0x2d:
                case 0x2e: case 0x2f: case 0x30: case 0x31: case 0x32: case 0x33:
                case 0x34: case 0x35: case 0x36: case 0x37: case 0x38: case 0x3a:
                case 0x3b: case 0x3c: case 0x3d: case 0x3e: case 0x3f: case 0x40:
                case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46:
                case 0x47: case 0x48: case 0x49: case 0x4b: case 0x4c: case 0x4d:
                case 0x4e: case 0x4f: case 0x50: case 0x51: case 0x52: case 0x53:
                case 0x54: case 0x55: case 0x56: case 0x57: case 0x58: case 0x59:
                case 0x5a: case 0x5b: case 0x5c: case 0x5d: case 0x5e: case 0x5f:
                case 0x60: case 0x61: case 0x62: case 0x63: case 0x64: case 0x65:
                case 0x66: case 0x67: case 0x68: case 0x6c: case 0x6d: case 0x6e:
                case 0x6f: case 0x70: case 0x71: case 0x72: case 0x73: case 0x74:
                case 0x75: case 0x76: case 0x77: case 0x78: case 0x79: case 0x7a:
                case 0x7c: case 0x7d: case 0x7e: case 0x7f: case 0x80: case 0x94:
                case 0x95: case 0x97: case 0x98: case 0x99: case 0x9a: case 0x9b:
                case 0x9e: case 0xa1: case 0xa2: case 0xa3: case 0xa4: case 0xa5:
                case 0xa6: case 0xf4: case 0xf5: case 0xf6: case 0xf7: case 0xf8:
                case 0xf9: case 0xfb: case 0xfc: case 0xfd: case 0x103:
                    current->models[i]->flags &= ~0x40;
                    current->models[i]->flags |= 0x40;
                }
                switch (i) {
                case 0x3a:
                case 0x90:
                case 0x96:
                case 0xfb:
                case 0xfc:
                case 0xfd:
                case 0x103:
                    current->models[i]->flags &= ~2;
                    current->models[i]->flags |= 2;
                    current->models[i]->unknown_18 = 3;
                }
                current->models[i]->func_00048390(data_00251D6C, current->buffer, (Frame_000479D0 *)data);
                current->models[i]->unknown_60 = current->blocks[i];
                switch (i) {
                case 0:
                case 2:
                case 3:
                case 4:
                case 0xee:
                case 0xf0:
                    current->models[i]->unknown_44 = current->textures[1];
                    current->models[i]->unknown_10 = 2;
                    break;
                case 0x3a:
                case 0xfb:
                case 0xfc:
                case 0xfd:
                case 0x103:
                    current->models[i]->unknown_10 = 5;
                    break;
                }
                current->models[i]->flags &= ~8;
                current->models[i]->flags &= ~1;
            } else {
                current->models[i] = 0;
            }
            current->modelCount++;
            chunk = chunk->next;
        }
        step = 19;
        break;
    }
    case 19:
        sprites = current;
        current = 0;
        step = 20;
        func_000243B0(file);
        file = 0;
    case 20:
        pending = 0;
        return 1;
    }
    return 0;
}
