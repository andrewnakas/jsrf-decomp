extern "C" void *memset(void *destination, int value, unsigned int size);
extern "C" unsigned int strlen(const char *string);
extern "C" char *strcpy(char *destination, const char *source);
unsigned long __stdcall func_00146FA7(const char *root, const unsigned short *title, unsigned long disposition,
                                      unsigned long options, char *path, unsigned int size);
void *__stdcall func_001455A3(const char *path, unsigned long access, unsigned long share, void *security,
                              unsigned long creation, unsigned long flags, void *pattern);
int __stdcall func_00146078(void *file, const void *buffer, unsigned long size, unsigned long *done, void *overlapped);
int __stdcall func_00145D84(const char *path);
int __stdcall func_00145585(void *handle);
int __stdcall func_00145CDE(const char *path, unsigned long attributes);
int __stdcall func_00145A10(const char *from, const char *to, unsigned long flags);
void *__stdcall func_00146C44(void *key);
unsigned long __stdcall func_00146BCD(void *context, const void *data, unsigned long size);
unsigned long __stdcall func_00146BE7(void *context, void *digest);

struct Sizes_0012DEA0 {
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int d;
};

struct Object_00120420 {
    char unknown_0000[0x1078];
    unsigned char header[0x10];
    char unknown_1088[0x21f0];
    unsigned char records[5][0x2d0];

    int func_0012CCB0(char drive, const unsigned short *title, int kind, int unused1, int unused2);
};

extern Sizes_0012DEA0 data_002285B8[];
extern char *data_002285AC;
extern char *data_002285B0;
extern char *data_00228598[];
extern unsigned char data_0025B0D8[];
extern unsigned char data_002590D8[];
extern void *data_0025B108;
extern void *data_0025B110;
extern void *data_0025B114;

// Saves graffiti kind `kind` on drive `drive` in the save named `title` (func_00146FA7): writes the 0x10-byte
// header at data_0025B0D8 and, for each of six blocks (data_002590D8, data_0025B110, data_0025B114 and
// data_0025B108 with the kind's sizes, the kind's 0x2d0-byte record at +0x3278 and the 0x10 bytes at +0x1078), the
// signature of the block (func_00146C44 / func_00146BCD / func_00146BE7), then the blocks themselves, to the file
// named with data_002285B0, then renames it (func_00145A10) to the name with data_002285AC. 1 when it was written.
int Object_00120420::func_0012CCB0(char drive, const unsigned short *title, int kind, int unused1, int unused2)
{
    unsigned long done;
    unsigned char digest[0x14];
    char root[] = "X:\\";
    root[0] = drive;
    char path[0x130];
    if (func_00146FA7(root, title, 4, 0, path, 0x104))
        return 0;
    char *end = path + strlen(path);
    strcpy(end, data_002285B0);
    func_00145D84(path);
    void *handle = func_001455A3(path, 0x40000000, 2, 0, 4, 0x80, 0);
    if (handle == (void *)-1)
        return 0;
    func_00146078(handle, data_0025B0D8, 0x10, &done, 0);
    memset(digest, 0, sizeof(digest));
    void *context = func_00146C44(0);
    if (context == (void *)-1)
        return 0;
    if (func_00146BCD(context, data_0025B0D8, 0x10)) {
        func_00146BE7(context, 0);
        return 0;
    }
    func_00146BE7(context, digest);
    if (!func_00146078(handle, digest, 0x14, &done, 0)) {
        func_00145585(handle);
        return 0;
    }
    context = func_00146C44(0);
    if (context == (void *)-1)
        return 0;
    if (func_00146BCD(context, data_002590D8, data_002285B8[kind].a)) {
        func_00146BE7(context, 0);
        return 0;
    }
    func_00146BE7(context, digest);
    if (!func_00146078(handle, digest, 0x14, &done, 0)) {
        func_00145585(handle);
        return 0;
    }
    context = func_00146C44(0);
    if (context == (void *)-1)
        return 0;
    if (func_00146BCD(context, data_0025B110, data_002285B8[kind].c)) {
        func_00146BE7(context, 0);
        return 0;
    }
    func_00146BE7(context, digest);
    if (!func_00146078(handle, digest, 0x14, &done, 0)) {
        func_00145585(handle);
        return 0;
    }
    context = func_00146C44(0);
    if (context == (void *)-1)
        return 0;
    if (func_00146BCD(context, data_0025B114, data_002285B8[kind].b)) {
        func_00146BE7(context, 0);
        return 0;
    }
    func_00146BE7(context, digest);
    if (!func_00146078(handle, digest, 0x14, &done, 0)) {
        func_00145585(handle);
        return 0;
    }
    context = func_00146C44(0);
    if (context == (void *)-1)
        return 0;
    if (func_00146BCD(context, data_0025B108, data_002285B8[kind].d)) {
        func_00146BE7(context, 0);
        return 0;
    }
    func_00146BE7(context, digest);
    if (!func_00146078(handle, digest, 0x14, &done, 0)) {
        func_00145585(handle);
        return 0;
    }
    context = func_00146C44(0);
    if (context == (void *)-1)
        return 0;
    unsigned char *record = records[kind];
    if (func_00146BCD(context, record, 0x2d0)) {
        func_00146BE7(context, 0);
        return 0;
    }
    func_00146BE7(context, digest);
    if (!func_00146078(handle, digest, 0x14, &done, 0)) {
        func_00145585(handle);
        return 0;
    }
    context = func_00146C44(0);
    if (context == (void *)-1)
        return 0;
    if (func_00146BCD(context, header, 0x10)) {
        func_00146BE7(context, 0);
        return 0;
    }
    func_00146BE7(context, digest);
    if (!func_00146078(handle, digest, 0x14, &done, 0)) {
        func_00145585(handle);
        return 0;
    }
    func_00146078(handle, data_002590D8, data_002285B8[kind].a, &done, 0);
    if (!func_00146078(handle, data_0025B110, data_002285B8[kind].c, &done, 0))
        return 0;
    if (!func_00146078(handle, data_0025B114, data_002285B8[kind].b, &done, 0))
        return 0;
    if (!func_00146078(handle, data_0025B108, data_002285B8[kind].d, &done, 0))
        return 0;
    if (!func_00146078(handle, record, 0x2d0, &done, 0))
        return 0;
    if (!func_00146078(handle, header, 0x10, &done, 0))
        return 0;
    func_00145585(handle);
    strcpy(end, data_002285AC);
    func_00145CDE(path, 0x80);
    func_00145D84(path);
    func_00145A10(data_00228598[kind], path, 0);
    return 1;
}
