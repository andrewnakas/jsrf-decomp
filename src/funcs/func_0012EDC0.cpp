struct Texture_0012EDC0 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4(void **bits, int first, int second);
    virtual long __stdcall slot5();
};

struct Layout_0012EDC0 {
    unsigned int columns;
    unsigned int rows;
    int stride;
};

struct Corner_00120F40 {
    float x;
    float y;
};

struct Object_00120420 {
    char unknown_000[0x1dc];
    int layout;
    char unknown_1e0[0x980];
    Texture_0012EDC0 *texture;

    void func_0012CB40(int kind, int value);
    int func_0012D6C0(char drive, int kind, int value);
    int func_0012EDC0(int kind, int value);
};

extern void *data_0025B114;
extern Layout_0012EDC0 data_0022855C[];
extern Corner_00120F40 data_00225B74[];

// Runs func_0012CB40 and func_0012D6C0 (drive 'U') with `kind` and `value`; when the latter succeeds, copies the
// pixels of data_0025B114 into the texture at +0xb60 (locked through its slot 4, unlocked with slot 5) by the
// layout +0x1dc picks: rows and columns from data_0022855C, placed at the offset in data_00225B74 on a 1024-wide
// surface. Returns 1, or 0 when func_0012D6C0 fails.
int Object_00120420::func_0012EDC0(int kind, int value)
{
    func_0012CB40(kind, value);
    if (!func_0012D6C0('U', kind, value)) {
        return 0;
    }
    void *bits;
    texture->slot4(&bits, 0, 0);
    unsigned int *pixels = (unsigned int *)bits;
    for (unsigned int row = 0; row < data_0022855C[layout].rows; row++) {
        for (unsigned int column = 0; column < data_0022855C[layout].columns; column++) {
            float base = ((float)row + data_00225B74[layout].y) * 1024.0f;
            float x = (float)column + data_00225B74[layout].x;
            pixels[(int)(base + x)] = ((unsigned int *)data_0025B114)[data_0022855C[layout].stride * row + column];
        }
    }
    texture->slot5();
    return 1;
}
