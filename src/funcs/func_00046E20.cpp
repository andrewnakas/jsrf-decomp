extern "C" void *memset(void *destination, int value, unsigned int size);
unsigned long __stdcall func_00146FA7(const char *root, const unsigned short *title, unsigned long disposition,
                                      unsigned long options, char *path, unsigned int size);
int func_00145CCB(char *buffer, const char *format, ...);
void *__stdcall func_001455A3(const char *name, unsigned long access, unsigned long share, void *security,
                              unsigned long creation, unsigned long flags, void *pattern);
int __stdcall func_00146078(void *file, const void *buffer, unsigned long size, unsigned long *done, void *overlapped);
int __stdcall func_00145D84(const char *path);
int __stdcall func_00145585(void *handle);
void *__stdcall func_00146C44(void *key);
unsigned long __stdcall func_00146BCD(void *context, const void *data, unsigned long size);
unsigned long __stdcall func_00146BE7(void *context, void *digest);

extern char data_001F9668[];
extern unsigned short data_001F9678[];

struct Object_00039BE0 {
    int func_0003A910();
};

extern Object_00039BE0 data_001EFFB0;

// The memory-unit manager at 0x1F97A8.
struct Object_00047110 {
    int func_00046E20(int id, int value, const char *name);
};

// Called by func_000678B0: writes the save "JSRF Game Save Data" on drive `id` (func_00146FA7, created when missing):
// "JSRFDATA.SAV" is deleted and written again with the signature (func_00146C44 / func_00146BCD / func_00146BE7) of
// the three times the state size (func_0003A910) plus 0x4c bytes at `value` first, then those bytes. 1 when all of it
// was written; otherwise 0 (a file written in part is deleted).
int Object_00047110::func_00046E20(int id, int value, const char *name)
{
    unsigned long size = data_001EFFB0.func_0003A910() * 3 + 0x4c;
    unsigned long done;
    char root[] = "X:\\";
    root[0] = id;
    unsigned char digest[0x14];
    char file[0x130];
    char path[0x130];
    if (func_00146FA7(root, data_001F9678, 4, 0, path, 0x104))
        return 0;
    func_00145CCB(file, "%s%s", path, data_001F9668);
    func_00145D84(file);
    void *handle = func_001455A3(file, 0x40000000, 2, 0, 4, 0x80, 0);
    if (handle) {
        memset(digest, 0, sizeof(digest));
        void *context = func_00146C44(0);
        if (context == (void *)-1) {
            func_00145585(handle);
            return 0;
        }
        if (func_00146BCD(context, (void *)value, size)) {
            func_00145585(handle);
            func_00146BE7(context, 0);
            return 0;
        }
        func_00146BE7(context, digest);
        if (!func_00146078(handle, digest, 0x14, &done, 0)) {
            func_00145585(handle);
            func_00145D84(file);
            return 0;
        }
        if (done != 0x14) {
            func_00145585(handle);
            func_00145D84(file);
            return 0;
        }
        int result = func_00146078(handle, (void *)value, size, &done, 0);
        func_00145585(handle);
        if (!result) {
            func_00145D84(file);
            return 0;
        }
        if (done != size) {
            func_00145D84(file);
            return 0;
        }
        return 1;
    }
    return 0;
}
