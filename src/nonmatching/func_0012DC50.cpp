/* fuzzy: 99.4 */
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

// The 16-byte save header: the kind of picture, then "JSRF".
struct Header_0012DC50 {
    unsigned char kind;
    char unknown_1[3];
    char magic[4];
    char unknown_8[8];
};

extern unsigned short data_0025B0E8[12];
extern char *data_002285B0;

struct Object_00120420 {
    char unknown_000[0x90e];
    unsigned char cells[0x118];
    unsigned char values[0x118];

    void func_0012CB40(int kind, int value);
    int func_0012DC50(int first, int second, int index);
};

// Checks the save of cell `index` on drive `first`: clears the cell, runs func_0012CB40(second, index), opens the
// save's file (data_002285B0) in the title data_0025B0E8 and reads its 16-byte header and the first of seven
// 0x14-byte digests; when the digest is the signature (func_00146C44 / func_00146BCD / func_00146BE7) of the header
// and the header holds "JSRF" at +4, sets the cell and stores the header's first byte as its value and returns 1;
// otherwise 0.
int Object_00120420::func_0012DC50(int first, int second, int index)
{
    cells[index] = 0;
    unsigned long high;
    unsigned char digest[0x14];
    unsigned char digests[7][0x14];
    Header_0012DC50 header;
    char root[] = "X:\\";
    root[0] = first;
    unsigned long done;
    char path[0x130];
    func_0012CB40(second, index);
    if (func_00146FA7(root, data_0025B0E8, 3, 0, path, 0x104)) {
        return 0;
    }
    unsigned int size = strlen(path);
    strcpy(path + size, data_002285B0);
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
    memset(&header, ' ', sizeof header);
    if (!func_00145F8B(handle, &header, sizeof header, &done, 0)) {
        return 0;
    }
    for (unsigned int j = 0; j < 7; j++) {
        memset(digests[j], 0, 0x14);
    }
    // Only the header's digest is read here, with the same counted loop the loaders use for all seven
    // (func_0012D120: `cmp eax, 7`); retail keeps the loop (`cmp edi, 1; jb`) here and in func_00136070.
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
    if (func_00146BCD(context, &header, sizeof header)) {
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
    if (header.magic[0] != 'J' || header.magic[1] != 'S' || header.magic[2] != 'R' || header.magic[3] != 'F') {
        return 0;
    }
    cells[index] = 1;
    values[index] = header.kind;
    return 1;
}
