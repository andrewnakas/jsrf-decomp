unsigned long __stdcall func_00146FA7(const char *root, const unsigned short *title, unsigned long disposition,
                                      unsigned long options, char *path, unsigned int size);
int func_00145CCB(char *buffer, const char *format, ...);
void *__stdcall func_001455A3(const char *name, unsigned long access, unsigned long share, void *security,
                              unsigned long creation, unsigned long flags, void *pattern);
int __stdcall func_00145F8B(void *file, void *buffer, unsigned long size, unsigned long *done, void *overlapped);
int __stdcall func_00145585(void *handle);

extern char data_001F9668[];
extern unsigned short data_001F9678[];

struct Object_00039BE0 {
    int func_0003A910();
};

extern Object_00039BE0 data_001EFFB0;

// The memory-unit manager at 0x1F97A8.
struct Object_00047110 {
    int func_00046A60(char drive, void *buffer, const char *name);
};

// Called by func_00067A40: opens the save "JSRF Game Save Data" on `drive` (func_00146FA7), skips the 0x14-byte header
// of its "JSRFDATA.SAV" and reads three times the state size (func_0003A910) plus 0x4c bytes into `buffer`. 1 when the
// read succeeded; 0 when the save, the file or the header could not be opened or read.
int Object_00047110::func_00046A60(char drive, void *buffer, const char *name)
{
    unsigned long size = data_001EFFB0.func_0003A910() * 3 + 0x4c;
    unsigned long done;
    char root[] = "X:\\";
    root[0] = drive;
    char header[0x14];
    char path[0x130];
    char file[0x130];
    if (func_00146FA7(root, data_001F9678, 3, 0, path, 0x104))
        return 0;
    func_00145CCB(file, "%s%s", path, data_001F9668);
    void *handle = func_001455A3(file, 0x80000000, 1, 0, 3, 0x80, 0);
    if (!handle)
        return 0;
    if (!func_00145F8B(handle, header, 0x14, &done, 0)) {
        func_00145585(handle);
        return 0;
    }
    int result = func_00145F8B(handle, buffer, size, &done, 0);
    func_00145585(handle);
    return result != 0;
}
