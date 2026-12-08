int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);

struct Matrix_001BA950 {
    float m[4][4];
};

extern Matrix_001BA950 *data_00264C0C;
extern Matrix_001BA950 *data_00264C08;
extern Matrix_001BA950 **data_00264C04;

// Frees the matrix stack (when there is one) and forgets it.
void func_001BB720()
{
    if (data_00264C0C) {
        func_00145A5D(data_00264C0C, 0, 0x8000);
        data_00264C0C = 0;
    }
    data_00264C08 = 0;
    data_00264C04 = 0;
}
