extern "C" unsigned int strlen(const char *string);
extern "C" char *strcpy(char *destination, const char *source);
extern "C" void *memset(void *destination, int value, unsigned int size);
extern "C" int memcmp(const void *first, const void *second, unsigned int size);
void *operator new(unsigned int size);
void operator delete(void *pointer);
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

// One graffiti record (0x30 bytes).
struct Record_0012E240 {
    int id;
    unsigned char flags;
    char unknown_05;
    short x;
    short y;
    char unknown_0a[2];
    int values[9];
};

struct Sizes_0012DEA0 {
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int d;
};

struct Object_00120420 {
    char unknown_0000[0x1dc];
    int kind;
    char unknown_01e0[0x72e];
    unsigned char saved[0x118];
    char unknown_0a26[0x662];
    unsigned char tags[5][0x10];
    char unknown_10d8[0x21a0];
    Record_0012E240 records[5][15];

    void func_0012CB40(int kind, int value);
    int func_0012D6C0(char drive, int kind, int value);
};

extern unsigned short data_0025B0E8[12];
extern char *data_002285B0;
extern Sizes_0012DEA0 data_002285B8[];
extern unsigned int data_002284F4[];
extern unsigned char data_0025B0D8[];
extern unsigned char data_002590D8[];
// File-static in retail: only the functions 0x12CC40-0x12EEF0 (one source file) refer to data_0025B108..data_0025B114.
static void *data_0025B10C;
static void *data_0025B110;
static void *data_0025B114;

// Loads save `value` of page `kind` from drive `drive`: runs func_0012CB40(kind, value), opens the save's file
// (data_002285B0) in the title data_0025B0E8, reads its 16-byte header into data_0025B0D8 (the kind of picture,
// then "JSRF"), seven 0x14-byte digests and the blocks of the kind (data_002285B8): data_002590D8, data_0025B110,
// data_0025B114, a new data_0025B10C, the page's 15 records and its 16-byte tag. Every block must match its digest
// (func_00146C44 / func_00146BCD / func_00146BE7); then the slot is marked saved and 1 returned, otherwise 0
// (unlike func_0012D120 it does not check the header's kind against the object's (+0x1dc)).
int Object_00120420::func_0012D6C0(char drive, int kind, int value)
{
    char root[] = "X:\\";
    root[0] = drive;
    unsigned long done;
    unsigned long high;
    unsigned char digest[0x14];
    unsigned char digests[7][0x14];
    char path[0x130];
    func_0012CB40(kind, value);
    if (func_00146FA7(root, data_0025B0E8, 3, 0, path, 0x104)) {
        return 0;
    }
    strcpy(path + strlen(path), data_002285B0);
    memset(data_0025B0D8, ' ', 0x10);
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
    func_00145F8B(handle, data_0025B0D8, 0x10, &done, 0);
    int type = data_0025B0D8[0];
    if (length != data_002285B8[type].a + data_002285B8[type].b + data_002285B8[type].c + data_002285B8[type].d +
                      0x37c) {
        func_00145585(handle);
        return 0;
    }
    for (unsigned int j = 0; j < 7; j++) {
        memset(digests[j], 0, 0x14);
    }
    for (unsigned int i = 0; i < 7; i++) {
        if (!func_00145F8B(handle, digests[i], 0x14, &done, 0)) {
            func_00145585(handle);
            return 0;
        }
    }
    if (!func_00145F8B(handle, data_002590D8, data_002285B8[this->kind].a, &done, 0)) {
        return 0;
    }
    if (!func_00145F8B(handle, data_0025B110, data_002285B8[this->kind].c, &done, 0)) {
        return 0;
    }
    if (!func_00145F8B(handle, data_0025B114, data_002285B8[this->kind].b, &done, 0)) {
        return 0;
    }
    data_0025B10C = operator new(data_002284F4[this->kind] * 4);
    if (!func_00145F8B(handle, data_0025B10C, data_002285B8[this->kind].d, &done, 0)) {
        operator delete(data_0025B10C);
        return 0;
    }
    if (!func_00145F8B(handle, records[type], sizeof records[type], &done, 0)) {
        return 0;
    }
    unsigned char *tag = tags[type];
    if (!func_00145F8B(handle, tag, 0x10, &done, 0)) {
        return 0;
    }
    void *context = func_00146C44(0);
    if (context == (void *)-1) {
        return 0;
    }
    if (func_00146BCD(context, data_0025B0D8, 0x10)) {
        func_00146BE7(context, 0);
        func_00145585(handle);
        return 0;
    }
    func_00146BE7(context, digest);
    if (memcmp(digests[0], digest, 0x14)) {
        func_00145585(handle);
        return 0;
    }
    context = func_00146C44(0);
    if (context == (void *)-1) {
        return 0;
    }
    if (func_00146BCD(context, data_002590D8, data_002285B8[this->kind].a)) {
        func_00146BE7(context, 0);
        func_00145585(handle);
        return 0;
    }
    func_00146BE7(context, digest);
    if (memcmp(digests[1], digest, 0x14)) {
        func_00145585(handle);
        return 0;
    }
    context = func_00146C44(0);
    if (context == (void *)-1) {
        return 0;
    }
    if (func_00146BCD(context, data_0025B110, data_002285B8[this->kind].c)) {
        func_00146BE7(context, 0);
        func_00145585(handle);
        return 0;
    }
    func_00146BE7(context, digest);
    if (memcmp(digests[2], digest, 0x14)) {
        func_00145585(handle);
        return 0;
    }
    context = func_00146C44(0);
    if (context == (void *)-1) {
        return 0;
    }
    if (func_00146BCD(context, data_0025B114, data_002285B8[this->kind].b)) {
        func_00146BE7(context, 0);
        func_00145585(handle);
        return 0;
    }
    func_00146BE7(context, digest);
    if (memcmp(digests[3], digest, 0x14)) {
        func_00145585(handle);
        return 0;
    }
    context = func_00146C44(0);
    if (context == (void *)-1) {
        return 0;
    }
    if (func_00146BCD(context, data_0025B10C, data_002285B8[this->kind].d)) {
        func_00146BE7(context, 0);
        operator delete(data_0025B10C);
        func_00145585(handle);
        return 0;
    }
    func_00146BE7(context, digest);
    if (memcmp(digests[4], digest, 0x14)) {
        operator delete(data_0025B10C);
        func_00145585(handle);
        return 0;
    }
    operator delete(data_0025B10C);
    context = func_00146C44(0);
    if (context == (void *)-1) {
        return 0;
    }
    if (func_00146BCD(context, records[type], sizeof records[type])) {
        func_00146BE7(context, 0);
        func_00145585(handle);
        return 0;
    }
    func_00146BE7(context, digest);
    if (memcmp(digests[5], digest, 0x14)) {
        func_00145585(handle);
        return 0;
    }
    context = func_00146C44(0);
    if (context == (void *)-1) {
        return 0;
    }
    if (func_00146BCD(context, tag, 0x10)) {
        func_00146BE7(context, 0);
        func_00145585(handle);
        return 0;
    }
    func_00146BE7(context, digest);
    if (memcmp(digests[6], digest, 0x14)) {
        func_00145585(handle);
        return 0;
    }
    func_00145585(handle);
    if (data_0025B0D8[4] != 'J' || data_0025B0D8[5] != 'S' || data_0025B0D8[6] != 'R' || data_0025B0D8[7] != 'F') {
        return 0;
    }
    saved[value] = 1;
    return 1;
}
