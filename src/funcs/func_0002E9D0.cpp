struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_0006E130 {
    int func_0006E1C0(void *data);
};

extern Object_0006E130 data_00252790;

// A chunk of a loaded file: its data and the next chunk, both relative to the file, and its size.
struct Chunk_0002E9D0 {
    unsigned int offset;
    unsigned int next;
    unsigned int size;
};

// Object 0x1de2: the texture handles.
struct Textures_0002E9D0 {
    char unknown_000[0x49c];
    int second[0x50];
    int first[0x50];
    int unknown_71c[0xe];
    int texture26;
    int texture13;
    int texture37;
    int texture1;
    int third[0x50];
};

struct Object_000265A0 {
    void func_0002E9D0(void *data);
};

// Clears the texture handles of object 0x1de2 to -1, then loads (func_0006E1C0) every non-empty chunk of the file:
// chunks 1, 13, 26 and 37 into their own handles, chunks 0x27-0x76 into the list at +0x5dc, 0x77-0xc6 into the list
// at +0x49c and the others into the list at +0x764.
void Object_000265A0::func_0002E9D0(void *data)
{
    char *file = (char *)data;
    Textures_0002E9D0 *textures = (Textures_0002E9D0 *)data_0022FCE0->func_000128C0(0x1de2);
    Chunk_0002E9D0 *chunk = (Chunk_0002E9D0 *)(file + 0x10);
    textures->texture1 = -1;
    textures->texture26 = -1;
    textures->texture13 = -1;
    textures->texture37 = -1;
    int i;
    for (i = 0; i < 0x50; i++) {
        textures->first[i] = -1;
        textures->second[i] = -1;
    }
    for (i = 0; i < 0xe; i++) {
        textures->unknown_71c[i] = -1;
    }
    for (i = 0; i < 0x50; i++) {
        textures->third[i] = -1;
    }
    int firstCount = 0;
    int secondCount = 0;
    int thirdCount = 0;
    for (unsigned int index = 0; index < *(unsigned int *)(file + 4); index++) {
        Chunk_0002E9D0 *current = chunk;
        chunk = (Chunk_0002E9D0 *)(file + chunk->next);
        switch (index) {
        case 1:
            if (current->size > 0) {
                textures->texture1 = data_00252790.func_0006E1C0(file + current->offset);
            }
            break;
        case 26:
            if (current->size > 0) {
                textures->texture26 = data_00252790.func_0006E1C0(file + current->offset);
            }
            break;
        case 13:
            if (current->size > 0) {
                textures->texture13 = data_00252790.func_0006E1C0(file + current->offset);
            }
            break;
        case 37:
            if (current->size > 0) {
                textures->texture37 = data_00252790.func_0006E1C0(file + current->offset);
            }
            break;
        default:
            if (current->size > 0) {
                if (index >= 0x27 && index <= 0x76) {
                    textures->first[firstCount++] = data_00252790.func_0006E1C0(file + current->offset);
                } else if (index >= 0x77 && index <= 0xc6) {
                    textures->second[secondCount++] = data_00252790.func_0006E1C0(file + current->offset);
                } else {
                    textures->third[thirdCount++] = data_00252790.func_0006E1C0(file + current->offset);
                }
            }
            break;
        }
    }
}
