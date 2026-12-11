int func_00145CCB(char *buffer, const char *format, ...);
void *__stdcall func_001455A3(const char *name, unsigned long access, unsigned long share, void *security,
                              unsigned long creation, unsigned long flags, void *pattern);
int __stdcall func_00146078(void *file, const void *buffer, unsigned long size, unsigned long *written,
                            void *overlapped);
int __stdcall func_00145585(void *handle);

extern unsigned int data_00251EE4;
extern unsigned int data_00251EE8;

struct Node {
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);

    char unknown_00[0x28];
    Node *child;
};

struct Object_0004EF90 : Node {
    char unknown_2c[0x28];
    unsigned int row;
    unsigned int lower;
    unsigned int raise;
    unsigned int counts[4];
    unsigned int keys[4];
    int marked[4];
    void *blocks[4];
    unsigned int sizes[4];

    void func_0004F670();
};

// A state handler of Object_0004EF90 (debug key saver): moves between rows 0..3 with 0x1000/0x2000, adjusts the
// selected row's key number (0..99) with held 0x4000/0x8000, and on button 4 writes each marked row's buffer
// (size + 0x34) to D:\KeyNN.dat and detaches this node.
void Object_0004EF90::func_0004F670()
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
    for (unsigned int i = 0; i < 4; i++) {
        if (marked[i] && row == i) {
            if (data_00251EE4 & 0x4000) {
                if (lower > 15 || (data_00251EE8 & 0x4000)) {
                    if (keys[i] > 0)
                        keys[i]--;
                }
                lower++;
            } else {
                lower = 0;
            }
            if (data_00251EE4 & 0x8000) {
                if (raise > 15 || (data_00251EE8 & 0x8000)) {
                    if (keys[i] < 99)
                        keys[i]++;
                }
                raise++;
            } else {
                raise = 0;
            }
        }
    }
    if (data_00251EE8 & 4) {
        for (int i = 0; i < 4; i++) {
            if (marked[i] && keys[i] > 0) {
                char name[0x104];
                func_00145CCB(name, "D:\\Key%02d.dat", keys[i]);
                void *file = func_001455A3(name, 0x40000000, 0, 0, 2, 0x80, 0);
                if (file != (void *)-1) {
                    unsigned long written;
                    func_00146078(file, blocks[i], sizes[i] + 0x34, &written, 0);
                    func_00145585(file);
                }
            }
        }
        if (this) {
            func_00011BE0(this);
            func_00011C20(child);
        }
    }
}
