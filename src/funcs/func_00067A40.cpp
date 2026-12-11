extern "C" void *memset(void *destination, int value, unsigned int size);
int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);
void *__stdcall func_00145A2F(void *address, unsigned long size, unsigned long type, unsigned long protect);

struct Object_00039BE0 {
    int func_0003A910();
};

extern Object_00039BE0 data_001EFFB0;

struct Object_00047110 {
    int func_00046A60(char drive, void *buffer, const char *name);
};

extern Object_00047110 data_001F97A8;

// A save slot record (0x10 bytes): used flag at +0x4.
struct Record_00067A40 {
    int unknown_00;
    int used;
    char unknown_08[8];
};

// The save image's header (0x4c bytes): the "JSRF" signature and the three slot records; the three states follow.
struct Save_00067A40 {
    char signature[4];
    char unknown_04[0x14];
    Record_00067A40 records[3];
    char unknown_48[4];
};

// The node 0x12af (table 0x1CB0F8, constructor 0x67B60, destructor 0x67980).
struct Object_00067980 {
    char unknown_000[0x678];
    Save_00067A40 *save;
    char *states[3];

    void func_00067860(int mode);
    int func_00067A40(int mode);
};

// (Re)allocates the save image at +0x678 (header plus three states of func_0003A910 bytes, func_00145A2F; the old one
// is freed with func_00145A5D). Mode 1 clears it, points the three states at +0x67c and writes the "JSRF" signature
// with all slot records unused; mode 0 reads "JSRFDATA.SAV" from drive 'U' into it (func_00046A60 of 0x1F97A8),
// points the states and takes the slot flags (func_00067860(0)). 0 when the allocation or the read fails, else 1.
int Object_00067980::func_00067A40(int mode)
{
    int size = data_001EFFB0.func_0003A910();
    unsigned long total = size * 3 + sizeof(Save_00067A40);
    if (save) {
        func_00145A5D(save, 0, 0x8000);
    }
    Save_00067A40 *block = (Save_00067A40 *)func_00145A2F(0, total, 0x3000, 4);
    save = block;
    if (!block) {
        return 0;
    }
    switch (mode) {
    case 1: {
        memset(block, 0, total);
        states[0] = (char *)save + sizeof(Save_00067A40);
        for (int i = 1; i < 3; i++) {
            states[i] = states[i - 1] + size;
        }
        block->signature[0] = 'J';
        block->signature[1] = 'S';
        block->signature[2] = 'R';
        block->signature[3] = 'F';
        for (int i = 0; i < 3; i++) {
            block->records[i].used = 0;
        }
        break;
    }
    case 0: {
        if (!data_001F97A8.func_00046A60('U', block, "JSRFDATA.SAV")) {
            return 0;
        }
        states[0] = (char *)save + sizeof(Save_00067A40);
        for (int i = 1; i < 3; i++) {
            states[i] = states[i - 1] + size;
        }
        func_00067860(0);
        break;
    }
    }
    return 1;
}
