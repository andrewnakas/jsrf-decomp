int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);
int func_00145CCB(char *buffer, const char *format, ...);

struct Object_00043700 {
    int func_00043700();
};

extern Object_00043700 data_001FC724;
extern const char *data_001EFC5C[];

struct Bank_000397E0;

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x17ec];
    int step;
    void *data;

    int func_00025400();
    int func_00025DD0(const char *path, void **data);
    void func_000397E0(Bank_000397E0 *bank);
    int func_00039850();
};

// Loads "A:\Media\Title\<name>" for the current language (names at 0x1EFC5C) into +0x17f0, applies it
// (func_000397E0) and frees it. Steps at +0x17ec; returns 1 once done.
int Object_000265A0::func_00039850()
{
    char path[0x104];
    switch (step) {
    case 2:
        return 1;
    case 0:
        func_00145CCB(path, "A:\\Media\\Title\\%s", data_001EFC5C[data_001FC724.func_00043700()]);
        if (!func_00025DD0(path, &data))
            break;
        step = 1;
    case 1:
        if (func_00025400()) {
            func_000397E0((Bank_000397E0 *)data);
            func_00145A5D(data, 0, 0x8000);
            data = 0;
            step = 2;
            return 1;
        }
        break;
    }
    return 0;
}
