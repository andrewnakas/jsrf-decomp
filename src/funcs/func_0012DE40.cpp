// Object 0x1de2 (the graffiti screen node).
struct Object_00120420 {
    char unknown_000[0x1b4];
    char drive;
    char unknown_1b5[0x283];
    unsigned __int64 available;
    unsigned __int64 total;
    unsigned __int64 free;

    int func_0012DE40(int mode);
};

int __stdcall func_0014646E(const char *path, unsigned __int64 *available, unsigned __int64 *total,
                            unsigned __int64 *free);

// For modes 0-8 reads the free space of a drive into +0x438/+0x440/+0x448 (mode 8 drive U, the others the drive
// letter at +0x1b4); returns whether that worked (0 for other modes).
int Object_00120420::func_0012DE40(int mode)
{
    char path[4] = "X:\\";
    if (mode < 0 || mode > 8) {
        return 0;
    }
    if (mode < 8) {
        path[0] = drive;
        return func_0014646E(path, &available, &total, &free) != 0;
    }
    path[0] = 'U';
    return func_0014646E(path, &available, &total, &free) != 0;
}
