extern "C" unsigned int strlen(const char *string);
extern "C" char *strcpy(char *destination, const char *source);
extern "C" void *memset(void *destination, int value, unsigned int size);
extern "C" int memcmp(const void *first, const void *second, unsigned int size);
unsigned long __stdcall func_00146FA7(const char *root, const unsigned short *title, unsigned long disposition,
                                      unsigned long options, char *path, unsigned int size);
void *__stdcall func_001455A3(const char *name, unsigned long access, unsigned long share, void *security,
                              unsigned long creation, unsigned long flags, void *pattern);
int __stdcall func_00145F8B(void *file, void *buffer, unsigned long size, unsigned long *done, void *overlapped);
int __stdcall func_00145585(void *handle);
unsigned long __stdcall func_001463C6(void *file, unsigned long *high);
void *__stdcall func_00146C44(void *key);
unsigned long __stdcall func_00146BCD(void *context, const void *data, unsigned long size);
unsigned long __stdcall func_00146BE7(void *context, void *digest);

extern unsigned short data_0025E338[];
extern char *data_0022C8D4;
// The 16-byte save header: the kind of picture, then "JSRF".
struct Header_0025E328 {
    unsigned char kind;
    char unknown_1[3];
    char magic[4];
    char unknown_8[8];
};

extern Header_0025E328 data_0025E328;

struct Object_00136270 {
    void func_00135D00(int kind, int value);
};

struct Object_00134880 {
    char unknown_000[0x11c];
    char present[0x118];
    unsigned char kinds[0x118];

    int func_00136070(int first, int second, int index);
};

// Checks the save of entry `index` on drive `first`: marks it absent, runs func_00135D00 (kind 1 for `second` 8
// and up), opens the save's file (data_0022C8D4) in the title data_0025E338 and reads its 16-byte header into
// data_0025E328 and the first of seven 0x14-byte digests; when the digest is the signature (func_00146C44 /
// func_00146BCD / func_00146BE7) of the header and the header holds "JSRF" at +4, marks the entry present with the
// header's first byte as its kind and returns 1; otherwise 0.
int Object_00134880::func_00136070(int first, int second, int index)
{
    present[index] = 0;
    unsigned long high;
    unsigned char digest[0x14];
    unsigned char digests[7][0x14];
    char root[] = "X:\\";
    root[0] = first;
    unsigned long done;
    char path[0x130];
    if (second < 8) {
        ((Object_00136270 *)this)->func_00135D00(0, index);
    } else {
        ((Object_00136270 *)this)->func_00135D00(1, index);
    }
    if (func_00146FA7(root, data_0025E338, 3, 0, path, 0x104)) {
        return 0;
    }
    unsigned int size = strlen(path);
    strcpy(path + size, data_0022C8D4);
    void *handle = func_001455A3(path, 0x80000000, 1, 0, 3, 0x80, 0);
    if (handle == (void *)-1) {
        return 0;
    }
    unsigned long length = func_001463C6(handle, &high);
    if (high > 0) {
        func_00145585(handle);
        return 0;
    } else if (length < 0x10) {
        func_00145585(handle);
        return 0;
    }
    memset(&data_0025E328, ' ', 0x10);
    if (!func_00145F8B(handle, &data_0025E328, 0x10, &done, 0)) {
        return 0;
    }
    for (int j = 0; j < 7; j++) {
        memset(digests[j], 0, 0x14);
    }
    // Only the header's digest is read here, with the same counted loop the loaders use for all seven
    // (func_00135DF0: `cmp edi, 7`); retail keeps the loop (`cmp edi, 1; jb`) here and in func_0012DC50.
    const unsigned int headerDigests = 1;
    for (unsigned int i = 0; i < headerDigests; i++) {
        if (!func_00145F8B(handle, digests[i], 0x14, &done, 0)) {
            func_00145585(handle);
            return 0;
        }
    }
    void *context = func_00146C44(0);
    if (context == (void *)-1) {
        return 0;
    }
    if (func_00146BCD(context, &data_0025E328, 0x10)) {
        func_00146BE7(context, 0);
        func_00145585(handle);
        return 0;
    }
    func_00146BE7(context, digest);
    if (memcmp(digests[0], digest, 0x14)) {
        func_00145585(handle);
        return 0;
    }
    func_00145585(handle);
    if (data_0025E328.magic[0] != 'J' || data_0025E328.magic[1] != 'S' || data_0025E328.magic[2] != 'R' || data_0025E328.magic[3] != 'F') {
        return 0;
    }
    present[index] = 1;
    kinds[index] = data_0025E328.kind;
    return 1;
}
