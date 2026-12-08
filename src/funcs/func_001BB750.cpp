struct Matrix_001BA950 {
    float m[4][4];
};

// The matrix stack's saved state.
struct State_001BB750 {
    int size;
    Matrix_001BA950 **current;
    Matrix_001BA950 *base;
};

extern State_001BB750 data_00264BF8;
extern Matrix_001BA950 **data_00264C04;
extern Matrix_001BA950 *data_00264C08;

// Saves the matrix stack's state and returns it.
void *func_001BB750()
{
    data_00264BF8.current = data_00264C04;
    data_00264BF8.size = 0x200;
    data_00264BF8.base = data_00264C08;
    return &data_00264BF8;
}
