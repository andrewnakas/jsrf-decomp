struct Matrix_001BA950 {
    float m[4][4];
};

struct Source {
    unsigned char unknown_00;
    unsigned char kind;
    unsigned short version;
    Matrix_001BA950 **current;
    Matrix_001BA950 *base;
};

extern Matrix_001BA950 **data_00264C04;
extern Matrix_001BA950 *data_00264C08;

// Restores the matrix stack's state saved by func_001BB750.
long __stdcall func_001BB780(Source *source)
{
    if (source->version == 0) {
        if (source->kind == 2) {
            data_00264C04 = source->current;
            data_00264C08 = source->base;
            return 0;
        }
        return 0x80004005;
    }
    return 0x8000ffff;
}
