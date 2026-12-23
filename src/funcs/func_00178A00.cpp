int __stdcall func_00148223(const char *);
char *__stdcall func_00148126(char *, const char *);
struct Object_001E4020 {
    virtual void slot0();
    char unknown_04[8];
    void *first, *second;
    char unknown_14[0x2c];
    unsigned long descriptionSize, flags;
    char name[0x104];
    long __stdcall func_00178830();
    virtual long __stdcall func_00178A00(void *, void *, void *, void *, void *);
};
// Selects a file source and combines a relative name with its directory.
long __stdcall Object_001E4020::func_00178A00(void *argument1, void *argument2, void *argument3, void *argument4, void *argument5)
{
    if (second || first) return 0x800401f1;
    unsigned long selected = (unsigned long)argument5;
    const char *path = (const char *)argument3;
    if (!(selected & 7)) {
        if (argument1 && argument2) {
            if (path) selected = 1;
        } else if (path) {
            if (argument4) selected = 2;
            else if (*path) selected = 4;
        }
    }
    long result = 0;
    if (selected & 1) return 0x80070057;
    if (selected & 2) {
        descriptionSize = 0x10c;
        flags = 2;
        *(const char **)&name[0] = path;
        *(void **)&name[4] = argument4;
    } else if (selected & 4) {
        flags = selected;
        descriptionSize = 0x10c;
        const char *directory = (const char *)argument2;
        int length;
        if (directory && (length = func_00148223(directory)) != 0) {
            int pathLength = func_00148223(path);
            if (!(pathLength > 1 && path[0] == '\\' || pathLength > 2 && path[1] == ':')) {
                func_00148126(name, directory);
                if (name[length - 1] != '\\')
                    name[length++] = '\\';
                func_00148126(name + length, path);
            }
        } else
            func_00148126(name, path);
    } else
        result = 0x80070057;
    if (result >= 0)
        result = func_00178830();
    return result;
}
