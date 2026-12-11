/* fuzzy: 69.6 */
// One of the five save files (0x30 bytes each).
struct File_001247F0 {
    const char *name;
    char unknown_04[0x2c];
};

struct Object_00120420 {
    int func_001247F0(int index);
};

extern File_001247F0 data_00227420[5];
extern unsigned long data_0022740C;
extern unsigned long data_00227410;
extern unsigned long data_00227414;
extern unsigned long data_00227418;
extern unsigned long data_0022741C;
extern void *data_00258F74;
extern void *data_00258F78;
extern void *data_00258F7C;
extern void *data_00258F80;
extern void *data_00258F84;

void *__stdcall func_001455A3(const char *name, unsigned long access, unsigned long share, void *security,
                              unsigned long disposition, unsigned long attributes, void *source);
int __stdcall func_00146078(void *handle, const void *data, unsigned long size, unsigned long *written,
                            void *overlapped);
int __stdcall func_00145585(void *handle);

// Writes buffer `index` (0 to 4) to its file (func_001455A3 opens it for writing, func_00146078 writes, and
// func_00145585 closes it); 1 on success, 0 otherwise. Never reads this.
int Object_00120420::func_001247F0(int index)
{
    if (index > 4 || index < 0) {
        return 0;
    }
    void *file = func_001455A3(data_00227420[index].name, 0x40000000, 2, 0, 4, 0x80, 0);
    if (file == (void *)-1) {
        return 0;
    }
    void *data;
    unsigned long size;
    switch (index) {
    case 0:
        size = data_0022740C;
        data = data_00258F74;
        break;
    case 1:
        size = data_00227410;
        data = data_00258F78;
        break;
    case 2:
        size = data_00227414;
        data = data_00258F7C;
        break;
    case 3:
        size = data_00227418;
        data = data_00258F80;
        break;
    case 4:
        size = data_0022741C;
        data = data_00258F84;
        break;
    default:
        return 0;
    }
    unsigned long written;
    if (func_00146078(file, data, size, &written, 0) == 0) {
        return 0;
    }
    func_00145585(file);
    return 1;
}
