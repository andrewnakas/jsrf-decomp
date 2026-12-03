extern "C" char *strcpy(char *destination, const char *source);
extern "C" char *strcat(char *destination, const char *source);
extern "C" void *memset(void *destination, int value, unsigned int size);

struct Found_00025770 {
    char bytes[0x140];
};

void *__stdcall func_001455A3(const char *path, unsigned long access, unsigned long share, void *security,
                              unsigned long creation, unsigned long flags, void *templateFile);
int __stdcall func_00145585(void *handle);
int __stdcall func_00145D84(const char *path);
void *__stdcall func_00145E7E(const char *path, Found_00025770 *found);
int __stdcall func_00145560(void *counter);
void *__stdcall func_00145A2F(void *address, unsigned long size, unsigned long type, unsigned long protect);
int __stdcall func_00145F8B(void *file, void *buffer, unsigned long size, unsigned long *done, void *overlapped);
unsigned long __stdcall func_001463C6(void *file, unsigned long *high);
unsigned long __stdcall func_00146401();
unsigned long __stdcall func_001468AE(const char *root);
void func_000243B0(void *address);

// What the overlapped reads and writes of the cache file use (0x14 bytes).
struct Overlapped_000265A0 {
    int status;
    int unknown_04[4];
};

// Object 7: the cache file it reads and writes.
struct Object_000265A0 {
    char unknown_00[0x50];
    int open;
    int written;
    int pending;
    void **data;
    void *file;
    Overlapped_000265A0 overlapped;
    char path[0x104];
    unsigned long size;
    int failures;
    char unknown_184[4];
    __int64 start;

    int func_00025DD0(const char *name, void **buffer);
};

// Starts reading file `name` into a new block whose address goes to *`buffer` (kept at +0x5c); 0 while a file is
// open. A "D:" name is remembered at +0x78 and first looked for on drive Z: when its "~" twin does not exist the Z
// copy is read whole (+0x58 cleared); otherwise both Z files are deleted, +0x58 stays set and the name itself ("A:"
// read as "D:") is read, rounded up to the sector size of D:\ (its size kept at +0x17c). Once the read has started
// sets +0x50, clears +0x180, notes the time at +0x188 and returns 1; on failure frees the block, closes the file,
// counts the failure at +0x180 and returns 0.
int Object_000265A0::func_00025DD0(const char *name, void **buffer)
{
    data = buffer;
    if (!open) {
        unsigned long length;
        char copy[0x104];
        if (name[0] == 'D') {
            strcpy(path, name);
            char cache[0x104];
            strcpy(cache, name);
            cache[0] = 'Z';
            strcpy(copy, cache);
            strcat(copy, "~");
            pending = 1;
            Found_00025770 found;
            void *handle = func_00145E7E(copy, &found);
            if (handle == (void *)-1) {
                file = func_001455A3(cache, 0x80000000, 0, 0, 3, 0x60000000, 0);
                if (file != (void *)-1) {
                    length = func_001463C6(file, 0);
                    pending = 0;
                    goto read;
                }
            } else {
                func_00145585(handle);
                func_00145D84(cache);
                func_00145D84(copy);
            }
        } else {
            pending = 0;
        }
        strcpy(copy, name);
        if (copy[0] == 'A') {
            copy[0] = 'D';
        }
        file = func_001455A3(copy, 0x80000000, 0, 0, 3, 0x60000000, 0);
        if (file != (void *)-1) {
            size = func_001463C6(file, 0);
            unsigned long mask = func_001468AE("D:\\") - 1;
            length = (size + mask) & ~mask;
        }
read:
        if (file != (void *)-1) {
            *data = func_00145A2F(0, length, 0x3000, 4);
            if (*data) {
                memset(&overlapped, 0, sizeof(overlapped));
                int result = func_00145F8B(file, *data, length, 0, &overlapped);
                unsigned long error = func_00146401();
                if (result || error == 0x3e5) {
                    open = 1;
                    failures = 0;
                    func_00145560(&start);
                    return 1;
                }
                func_000243B0(*data);
                *data = (void *)result;
            }
            func_00145585(file);
        }
        failures++;
    }
    return 0;
}
