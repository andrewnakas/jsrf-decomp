// One of the five save files (0x30 bytes each).
struct File_001247F0 {
    const char *name;
    char unknown_04[0x2c];
};

struct Object_00124700 {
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
int Object_00124700::func_001247F0(int index)
{
    if (index > 4 || index < 0) {
        return 0;
    }
    void *file = func_001455A3(data_00227420[index].name, 0x40000000, 2, 0, 4, 0x80, 0);
    if (file == (void *)-1) {
        return 0;
    }
    unsigned long written;
    int result;
    switch (index) {
    case 0:
        result = func_00146078(file, data_00258F74, data_0022740C, &written, 0);
        break;
    case 1:
        result = func_00146078(file, data_00258F78, data_00227410, &written, 0);
        break;
    case 2:
        result = func_00146078(file, data_00258F7C, data_00227414, &written, 0);
        break;
    case 3:
        result = func_00146078(file, data_00258F80, data_00227418, &written, 0);
        break;
    case 4:
        result = func_00146078(file, data_00258F84, data_0022741C, &written, 0);
        break;
    default:
        return 0;
    }
    if (!result) {
        return 0;
    }
    func_00145585(file);
    return 1;
}
