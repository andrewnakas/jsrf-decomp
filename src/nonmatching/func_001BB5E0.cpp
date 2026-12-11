/* fuzzy: 59.3 */
struct Matrix_001BA950 {
    float m[4][4];
};

extern Matrix_001BA950 **data_00264C04;

// Transposes the matrix on top of the stack.
void func_001BB5E0()
{
    Matrix_001BA950 *top = *data_00264C04;
    int m01 = *(int *)&top->m[0][1];
    *(int *)&top->m[0][1] = *(int *)&top->m[1][0];
    *(int *)&top->m[1][0] = m01;
    int m02 = *(int *)&top->m[0][2];
    *(int *)&top->m[0][2] = *(int *)&top->m[2][0];
    *(int *)&top->m[2][0] = m02;
    int m03 = *(int *)&top->m[0][3];
    *(int *)&top->m[0][3] = *(int *)&top->m[3][0];
    *(int *)&top->m[3][0] = m03;
    int m12 = *(int *)&top->m[1][2];
    *(int *)&top->m[1][2] = *(int *)&top->m[2][1];
    *(int *)&top->m[2][1] = m12;
    int m13 = *(int *)&top->m[1][3];
    *(int *)&top->m[1][3] = *(int *)&top->m[3][1];
    *(int *)&top->m[3][1] = m13;
    int m23 = *(int *)&top->m[2][3];
    *(int *)&top->m[2][3] = *(int *)&top->m[3][2];
    *(int *)&top->m[3][2] = m23;
}
