extern "C" int memcmp(const void *first, const void *second, unsigned int size);
extern "C" void *memset(void *destination, int value, unsigned int size);
extern "C" char *strcpy(char *destination, const char *source);
extern "C" unsigned int strlen(const char *string);
void *operator new(unsigned int size);
void operator delete(void *pointer);

unsigned long __stdcall func_00146FA7(const char *root, const unsigned short *title, unsigned long disposition,
                                      unsigned long options, char *path, unsigned int size);
void *__stdcall func_001455A3(const char *name, unsigned long access, unsigned long share, void *security,
                              unsigned long creation, unsigned long flags, void *pattern);
int __stdcall func_00145585(void *handle);
int __stdcall func_00145F8B(void *file, void *buffer, unsigned long size, unsigned long *done, void *overlapped);
// A 64-bit file offset.
union Offset_00146248 {
    struct {
        unsigned long low;
        long high;
    } parts;
    __int64 quad;
};

int __stdcall func_00146248(void *file, Offset_00146248 distance, Offset_00146248 *position, unsigned long method);
unsigned long __stdcall func_001463C6(void *file, unsigned long *high);
void *__stdcall func_00146C44(void *key);
unsigned long __stdcall func_00146BCD(void *context, const void *data, unsigned long size);
unsigned long __stdcall func_00146BE7(void *context, void *digest);

void func_0002D480(int slot);

// The save title func_0002D480 writes ("GRAFFITINNN").
extern unsigned short data_00230D9C[];
// The graffiti file name in the save.
extern const char *data_001EE530;

// The sizes of the four blocks of a graffiti file, by its kind.
struct Sizes_0002D570 {
    unsigned int first;
    unsigned int second;
    unsigned int third;
    unsigned int pixels;
};

extern Sizes_0002D570 data_001EE538[];
// The words of pixels of each kind.
extern unsigned int data_001EE588[];
extern void *data_00230DC0;
extern unsigned int *data_00230DC4;

// A signature in the graffiti file.
struct Record_0002D570 {
    unsigned char digest[0x14];
};

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x1898];
    int kind;

    int func_0002D570(int slot);
};

// Loads graffiti `slot` from the save GRAFFITI<slot + 1> on drive U: (func_00146FA7): the file must hold the 16-byte
// header (kind +0x1898 first, "JSRF" at 4) and seven signatures, then three skipped blocks and the pixels, whose size
// all of it must add up to; the header and the pixels must match signatures 0 and 4. The pixels go to 0x230DC0 through
// a buffer at 0x230DC4 (freed). 1 when loaded, otherwise 0.
int Object_000265A0::func_0002D570(int slot)
{
    unsigned long done;
    char root[] = "X:\\";
    unsigned char header[0x10];
    int kind;
    unsigned long high;
    unsigned char digest[0x14];
    Record_0002D570 records[7];
    char path[0x130];
    Offset_00146248 offset;
    root[0] = 'U';
    func_0002D480(slot);
    if (func_00146FA7(root, data_00230D9C, 3, 0, path, 0x104))
        return 0;
    strcpy(path + strlen(path), data_001EE530);
    void *handle = func_001455A3(path, 0x80000000, 1, 0, 3, 0x80, 0);
    if (handle == (void *)-1)
        return 0;
    unsigned long size = func_001463C6(handle, &high);
    if (high > 0)
    {
        func_00145585(handle);
        return 0;
    }
    else if (size < 0x10)
    {
        func_00145585(handle);
        return 0;
    }
    memset(header, ' ', sizeof(header));
    if (!func_00145F8B(handle, header, 0x10, &done, 0))
        return 0;
    kind = header[0];
    if (size != data_001EE538[kind].first + data_001EE538[kind].second + data_001EE538[kind].pixels +
                    data_001EE538[kind].third + 0x37c)
    {
        func_00145585(handle);
        return 0;
    }
    else if (kind != this->kind)
    {
        func_00145585(handle);
        return 0;
    }
    memset(records, 0, sizeof(records));
    for (unsigned int i = 0; i < 7; i++)
    {
        if (!func_00145F8B(handle, &records[i], 0x14, &done, 0))
        {
            func_00145585(handle);
            return 0;
        }
    }
    offset.quad = data_001EE538[kind].first;
    if (!func_00146248(handle, offset, 0, 1))
        return 0;
    offset.quad = data_001EE538[kind].third;
    if (!func_00146248(handle, offset, 0, 1))
        return 0;
    offset.quad = data_001EE538[kind].second;
    if (!func_00146248(handle, offset, 0, 1))
        return 0;
    data_00230DC4 = (unsigned int *)operator new(data_001EE588[kind] * 4);
    if (!func_00145F8B(handle, data_00230DC4, data_001EE538[kind].pixels, &done, 0))
    {
        operator delete(data_00230DC4);
        return 0;
    }
    void *context = func_00146C44(0);
    if (context == (void *)-1)
        return 0;
    if (func_00146BCD(context, header, 0x10))
    {
        func_00146BE7(context, 0);
        func_00145585(handle);
        return 0;
    }
    func_00146BE7(context, digest);
    if (memcmp(records[0].digest, digest, 0x14))
    {
        func_00145585(handle);
        return 0;
    }
    context = func_00146C44(0);
    if (context == (void *)-1)
        return 0;
    if (func_00146BCD(context, data_00230DC4, data_001EE538[kind].pixels))
    {
        func_00146BE7(context, 0);
        func_00145585(handle);
        operator delete(data_00230DC4);
        return 0;
    }
    func_00146BE7(context, digest);
    if (memcmp(records[4].digest, digest, 0x14))
    {
        func_00145585(handle);
        operator delete(data_00230DC4);
        return 0;
    }
    func_00145585(handle);
    if (header[4] != 'J' || header[5] != 'S' || header[6] != 'R' || header[7] != 'F')
    {
        operator delete(data_00230DC4);
        return 0;
    }
    unsigned int j = 0;
    if (data_001EE588[kind] > 0)
    {
        unsigned int *pixels = (unsigned int *)data_00230DC0;
        do
            pixels[j] = data_00230DC4[j];
        while (++j < data_001EE588[kind]);
    }
    operator delete(data_00230DC4);
    return 1;
}
