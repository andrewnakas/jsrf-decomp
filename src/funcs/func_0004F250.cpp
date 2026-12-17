int func_00145CCB(char *buffer, const char *format, ...);
void *__stdcall func_001455A3(const char *name, unsigned long access, unsigned long share, void *security,
                              unsigned long creation, unsigned long flags, void *pattern);
unsigned long __stdcall func_001463C6(void *file, unsigned long *high);
void *__stdcall func_00145A2F(void *address, unsigned long size, unsigned long type, unsigned long protect);
int __stdcall func_00145F8B(void *file, void *buffer, unsigned long size, unsigned long *done, void *overlapped);
int __stdcall func_00146310(void *handle);
int __stdcall func_00145585(void *handle);
int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);

struct Game {
    void func_000127C0(int index, unsigned int value);
};

extern Game *data_0022FCE0;

extern unsigned int data_00251EE4;
extern unsigned int data_00251EE8;

// A key file as loaded: the pointer at +0x2c is fixed up to the data after the 0x34-byte header.
struct Block_0004F250 {
    char unknown_00[0x2c];
    char *data;
    char unknown_30[4];
};

struct Object_0004EF90 {
    char unknown_00[0x44];
    int next;
    char unknown_48[0x0c];
    unsigned int row;
    unsigned int lower;
    unsigned int raise;
    unsigned int counts[4];
    unsigned int keys[4];
    int marked[4];
    Block_0004F250 *blocks[4];

    __forceinline void adjust(unsigned int &key)
    {
        if (data_00251EE4 & 0x4000) {
            if (lower > 15 || (data_00251EE8 & 0x4000)) {
                if (key > 0)
                    key--;
            }
            lower++;
        } else {
            lower = 0;
        }
        if (data_00251EE4 & 0x8000) {
            if (raise > 15 || (data_00251EE8 & 0x8000)) {
                if (key < 99)
                    key++;
            }
            raise++;
        } else {
            raise = 0;
        }
    }

    void func_0004F250();
};

// A state handler (table 0x1FA008, slot 5): a debug key picker. Buttons 0x1000 / 0x2000 move between the four rows,
// held 0x4000 / 0x8000 lower or raise the selected row's key number (0 to 99, repeating after 15 frames). Button 4
// loads D:\KeyNN.dat for every row with a count and hands each block to game value 0x14d + row (func_000127C0); if
// any file failed to open, every block is freed, otherwise the handler goes to state 12.
void Object_0004EF90::func_0004F250()
{
    if ((data_00251EE8 & 0x1000) && row > 0) {
        lower = 0;
        raise = 0;
        row--;
    }
    if ((data_00251EE8 & 0x2000) && row < 3) {
        lower = 0;
        raise = 0;
        row++;
    }
    if (counts[0] > 0 && row == 0)
        adjust(keys[0]);
    if (counts[1] > 0 && row == 1)
        adjust(keys[1]);
    if (counts[2] > 0 && row == 2)
        adjust(keys[2]);
    if (counts[3] > 0 && row == 3)
        adjust(keys[3]);
    if (data_00251EE8 & 4) {
        int failed = 0;
        for (int i = 0; i < 4; i++) {
            if (counts[i] > 0) {
                if (keys[i] > 0) {
                    char name[0x104];
                    func_00145CCB(name, "D:\\Key%02d.dat", keys[i]);
                    void *file = func_001455A3(name, 0x80000000, 0, 0, 3, 0x80, 0);
                    if (file != (void *)-1) {
                        unsigned long high;
                        unsigned long size = func_001463C6(file, &high);
                        blocks[i] = (Block_0004F250 *)func_00145A2F(0, size, 0x3000, 4);
                        unsigned long done = 0;
                        func_00145F8B(file, blocks[i], size, &done, 0);
                        func_00146310(file);
                        func_00145585(file);
                        blocks[i]->data = (char *)blocks[i] + 0x34;
                    } else {
                        failed = 1;
                    }
                    data_0022FCE0->func_000127C0(0x14d + i, (int)blocks[i]);
                } else {
                    data_0022FCE0->func_000127C0(0x14d + i, 0);
                }
            }
        }
        if (failed) {
            for (int j = 0; j < 4; j++) {
                if (blocks[j]) {
                    func_00145A5D(blocks[j], 0, 0x8000);
                    blocks[j] = 0;
                }
            }
        } else {
            next = 12;
        }
    }
}
