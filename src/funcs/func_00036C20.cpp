extern "C" void *memset(void *destination, int value, unsigned int size);
void *operator new(unsigned int size);

struct Object_0006E130 {
    int func_0006E1C0(void *data);
};

extern Object_0006E130 data_00252790;

// One of the 25 entries at 0x230DD0: two textures, the loaded file at +8, set up at +0xc.
struct Entry_00230DD0 {
    int textures[2];
    char *file;
    int busy;
};

struct Entry_00230F60 {
    void *pointer;
    int unknown_4;
};

extern int *data_001EEAF0[];
extern Entry_00230F60 data_00230F60[];
extern Entry_00230DD0 data_00230DD0[];

// A block of a loaded file: its data's offset at +0, the offset of the next one (from the file) at +4, its data at
// +0x10.
struct Block_00036B50 {
    unsigned int offset;
    unsigned int next;
    char unknown_08[8];
    char data[1];
};

struct Table_00036B50;
struct Block_00036880;

// The model of an owner: a value from func_0004EAA0 at +0x44, then four floats.
struct Model_00036C20 {
    char unknown_00[0x44];
    int unknown_44;
    float unknown_48;
    float unknown_4c;
    int unknown_50;
    int unknown_54;
};

// A block of 0x66c bytes, chained through its last word.
struct Owner_00036B50 {
    char unknown_000[0x5f8];
    int unknown_5f8;
    char unknown_5fc[0x60];
    Model_00036C20 *model;
    char unknown_660[8];
    Owner_00036B50 *next;
};

// One of the 133 records at 0x1FA1E8 (0x28 bytes): two ids and the owners found for each, a kind and a scale.
struct Record_001FA1E8 {
    int first;
    int second;
    Owner_00036B50 *firstOwners;
    Owner_00036B50 *secondOwners;
    char unknown_10[0x10];
    unsigned char kind;
    char unknown_21[3];
    float scale;
};

extern Record_001FA1E8 data_001FA1E8[133];

int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);
void *func_00036880(void *data, Block_00036880 *block);
void func_00036900(Owner_00036B50 *owners, Table_00036B50 *table);
void func_00036970(Owner_00036B50 *owners, Table_00036B50 *table);
int func_0004EAA0(int index);

// Passes a fresh block on.
// FAKEMATCH: the one-pass loop keeps the copy as a statement of its own. Retail copies the result of operator new to
// edx first and uses that copy for the slot at 0x230F60, the memset and the argument (`mov edx, eax; mov [edi], edx;
// push edx` at 0x36CEC), and keeps the slot's address in edi across the call (0x36CCB). Without the loop the compiler
// stores eax and copies it afterwards, which also turns the registers of the rest of the loop.
static inline Owner_00036B50 *freshOwners(Owner_00036B50 *owners)
{
    Owner_00036B50 *made;
    for (int pass = 0; pass < 1; pass++)
        made = owners;
    return made;
}

static inline Owner_00036B50 *clearOwners(Owner_00036B50 *owners)
{
    memset(owners, 0, sizeof(*owners));
    return owners;
}

// Loads file `index` (blocks from +0x10): files 0 to 5 start with a block of two textures for the entry at
// 0x230DD0. Then for each id of the index's list at 0x1EEAF0 (ended by a negative id) that has no owners at 0x230F60
// yet, makes a cleared owner (0x66c bytes) filled by func_00036880 and gives it its textures (func_00036900) and
// models (func_00036970) from the next two blocks; each record at 0x1FA1E8 naming the id gets the owners, and when
// the first owner has +0x5f8 = 1 each owner's model gets the record's kind and scale. Every id's count goes up by
// one. The file is freed afterwards (or straight away when the entry is already set up).
void func_00036C20(unsigned int index, char **file)
{
    if (data_00230DD0[index].busy) {
        func_00145A5D(*file, 0, 0x8000);
        *file = 0;
        return;
    }
    char *p = *file + 0x10;
    if (index <= 5) {
        Block_00036B50 *first = (Block_00036B50 *)p;
        p += 0x20;
        int *texture = data_00230DD0[index].textures;
        for (unsigned int remaining = 2; remaining; remaining--, texture++) {
            *texture = data_00252790.func_0006E1C0(p + 0x10);
            p = *file + (((Block_00036B50 *)p)->next + first->offset);
        }
    }
    int id;
    Owner_00036B50 *owners;
    for (int n = 0; (id = data_001EEAF0[index][n]) >= 0; n++) {
        Block_00036B50 *current = (Block_00036B50 *)p;
        p += 0x10;
        int created = 0;
        if (data_00230F60[id].pointer == 0) {
            created = 1;
            data_00230F60[id].pointer = freshOwners((Owner_00036B50 *)operator new(0x66c));
            owners = (Owner_00036B50 *)data_00230F60[id].pointer;
            func_00036880(p + 0x20, (Block_00036880 *)clearOwners(owners));
        }
        Block_00036B50 *block = (Block_00036B50 *)(*file + current->next);
        if (created)
            func_00036900(owners, (Table_00036B50 *)block);
        block = (Block_00036B50 *)(*file + block->next);
        if (created)
            func_00036970(owners, (Table_00036B50 *)block);
        p = *file + block->next;
        if (created) {
            for (int r = 0; r < 133; r++) {
                if (data_001FA1E8[r].first == id) {
                    data_001FA1E8[r].firstOwners = owners;
                    if (owners->unknown_5f8 == 1) {
                        for (Owner_00036B50 *owner = owners; owner; owner = owner->next) {
                            if (owner->model) {
                                owner->model->unknown_44 = func_0004EAA0(data_001FA1E8[r].kind);
                                owner->model->unknown_48 = data_001FA1E8[r].scale;
                                owner->model->unknown_4c = data_001FA1E8[r].scale;
                                owner->model->unknown_50 = 0;
                                owner->model->unknown_54 = 0;
                            }
                        }
                    }
                }
                if (data_001FA1E8[r].second == id)
                    data_001FA1E8[r].secondOwners = owners;
            }
        }
        data_00230F60[id].unknown_4++;
    }
    func_00145A5D(*file, 0, 0x8000);
    *file = 0;
}
