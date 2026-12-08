extern "C" void *memset(void *destination, int value, unsigned int size);

void *__stdcall func_00145A2F(void *address, unsigned long size, unsigned long type, unsigned long protect);

struct Matrix_001BA950 {
    float m[4][4];
};

extern Matrix_001BA950 **data_00264C04;
extern Matrix_001BA950 *data_00264C08;
extern Matrix_001BA950 *data_00264C0C;
extern Matrix_001BA950 *data_00264C10;

// Sets up the matrix stack: room for count matrices (rounded up to even) after two spare ones, each an identity.
long __stdcall func_001BB690(int count)
{
    unsigned int size = (count + 1) & ~1;
    Matrix_001BA950 *base = (Matrix_001BA950 *)func_00145A2F(0, (size + 2) * sizeof(Matrix_001BA950), 0x3000, 4);
    if (base) {
        Matrix_001BA950 *matrix = base + 2;
        for (unsigned int i = 0; i < size; i++) {
            memset(matrix, 0, sizeof(Matrix_001BA950));
            matrix->m[3][3] = 1.0f;
            matrix->m[2][2] = 1.0f;
            matrix->m[1][1] = 1.0f;
            matrix->m[0][0] = 1.0f;
            matrix++;
        }
        data_00264C0C = base;
        data_00264C10 = base + 2;
        data_00264C08 = base;
        data_00264C04 = &data_00264C10;
        return 0;
    }
    return 0x8007000e;
}
