extern "C" char *strcpy(char *destination, const char *source);
extern "C" char *strcat(char *destination, const char *source);

void *__stdcall func_001455A3(const char *path, unsigned long access, unsigned long share, void *security,
                              unsigned long creation, unsigned long flags, void *templateFile);
int __stdcall func_00145585(void *handle);
int __stdcall func_00145D84(const char *path);
int __stdcall func_00145560(void *counter);
unsigned long __stdcall func_00146401();
int __stdcall func_00146078(void *file, const void *buffer, unsigned long size, unsigned long *done, void *overlapped);
unsigned long __stdcall func_001468AE(const char *root);
void func_0006F730();

struct Object_0006E910 {
    void func_0006E910(__int64 *out, __int64 start, __int64 end);
};

extern Object_0006E910 data_0020CC48;

// Object 7: the cache file it writes.
struct Object_000265A0 {
    char unknown_00[0x50];
    int open;
    int written;
    int pending;
    void **data;
    void *file;
    int status;
    char unknown_68[0x10];
    char path[0x104];
    unsigned int size;
    char unknown_180[8];
    __int64 start;

    int func_00025400();
};

// Polls the cache file: 1 when nothing is open. While the write is pending (status 0x103) checks the time since +0x188
// (func_0006F730 after 15000000) and returns 0. Otherwise closes the file and, when a write is wanted (+0x58) and
// none was made, creates the file on drive Z with "~" appended (just to create it), then the file itself (no
// buffering, overlapped) and starts writing the data at *+0x5c rounded up to the sector size of D:\; once started it
// sets +0x54 and returns 0. When a write had been made, deletes the "~" file instead; then clears +0x50 and returns 1.
int Object_000265A0::func_00025400()
{
    if (open) {
        if (status != 0x103) {
            func_00145585(file);
            if (!written && pending) {
                path[0] = 'Z';
                char name[0x104];
                strcpy(name, path);
                strcat(name, "~");
                file = func_001455A3(name, 0x40000000, 0, 0, 2, 0x80, 0);
                if (file != (void *)-1) {
                    func_00145585(file);
                    file = func_001455A3(path, 0x40000000, 0, 0, 2, 0x60000000, 0);
                    if (file != (void *)-1) {
                        unsigned long mask = func_001468AE("D:\\") - 1;
                        unsigned long length = (size + mask) & ~mask;
                        int result = func_00146078(file, *data, length, 0, &status);
                        unsigned long error = func_00146401();
                        if (result || error == 0x3e5) {
                            written = 1;
                            return 0;
                        }
                    }
                }
            }
            if (written) {
                char name[0x104];
                strcpy(name, path);
                strcat(name, "~");
                func_00145D84(name);
                written = 0;
            }
            open = 0;
        } else {
            __int64 time;
            func_00145560(&time);
            data_0020CC48.func_0006E910(&time, start, time);
            if (time >= 15000000) {
                func_0006F730();
            }
            return 0;
        }
    }
    return 1;
}
