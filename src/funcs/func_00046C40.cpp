extern "C" void *memset(void *destination, int value, unsigned int size);
extern "C" int memcmp(const void *first, const void *second, unsigned int size);
unsigned long __stdcall func_00146FA7(const char *root, const unsigned short *title, unsigned long disposition,
                                      unsigned long options, char *path, unsigned int size);
int func_00145CCB(char *buffer, const char *format, ...);
void *__stdcall func_001455A3(const char *name, unsigned long access, unsigned long share, void *security,
                              unsigned long creation, unsigned long flags, void *pattern);
int __stdcall func_00145F8B(void *file, void *buffer, unsigned long size, unsigned long *done, void *overlapped);
int __stdcall func_00145585(void *handle);
unsigned long __stdcall func_001463C6(void *file, unsigned long *high);
void *__stdcall func_00146C44(void *key);
unsigned long __stdcall func_00146BCD(void *context, const void *data, unsigned long size);
unsigned long __stdcall func_00146BE7(void *context, void *digest);
void *func_00024390(unsigned long size);
void func_000243B0(void *address);

extern char data_001F9668[];
extern unsigned short data_001F9678[];

struct Object_00039BE0 {
    int func_0003A910();
};

extern Object_00039BE0 data_001EFFB0;

// The memory-unit manager at 0x1F97A8.
struct Object_00047110 {
    int func_00046C40(char drive, const char *name);
};

// Called by func_00046E10 and func_00046FD0: checks the save "JSRF Game Save Data" on `drive`. 0 when the save or its
// "JSRFDATA.SAV" cannot be opened; -1 when the file does not have the 0x14-byte header plus three times the state size
// (func_0003A910) and 0x4c bytes, cannot be read, or the header is not the signature (func_00146C44 / func_00146BCD /
// func_00146BE7) of the rest; 1 when it is.
int Object_00047110::func_00046C40(char drive, const char *name)
{
    unsigned long high;
    unsigned long done;
    unsigned char digest[0x14];
    unsigned char header[0x14];
    char root[] = "X:\\";
    root[0] = drive;
    char path[0x130];
    char file[0x130];
    if (func_00146FA7(root, data_001F9678, 3, 0, path, 0x104))
        return 0;
    func_00145CCB(file, "%s%s", path, data_001F9668);
    void *handle = func_001455A3(file, 0x80000000, 1, 0, 3, 0x80, 0);
    if (handle) {
        unsigned long size = data_001EFFB0.func_0003A910() * 3 + 0x4c;
        unsigned long length = func_001463C6(handle, &high);
        if (high > 0) {
            func_00145585(handle);
            return -1;
        }
        if (length != size + 0x14) {
            func_00145585(handle);
            return -1;
        }
        memset(digest, 0, sizeof(digest));
        if (!func_00145F8B(handle, header, 0x14, &done, 0)) {
            func_00145585(handle);
            return -1;
        }
        void *data = func_00024390(size);
        if (!data) {
            func_00145585(handle);
            return -1;
        }
        if (!func_00145F8B(handle, data, size, &done, 0)) {
            func_00145585(handle);
            func_000243B0(data);
            return -1;
        }
        func_00145585(handle);
        void *context = func_00146C44(0);
        if (context == (void *)-1) {
            func_000243B0(data);
            return -1;
        }
        if (func_00146BCD(context, data, size)) {
            func_000243B0(data);
            func_00146BE7(context, 0);
            return -1;
        }
        func_00146BE7(context, digest);
        if (memcmp(digest, header, 0x14)) {
            func_000243B0(data);
            return -1;
        }
        func_000243B0(data);
        return 1;
    }
    return 0;
}
