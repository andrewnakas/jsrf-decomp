struct Matrix_001BA950 {
    float m[4][4];
};

extern Matrix_001BA950 **data_00264C04;

float func_0014C7F0(float value);
int func_0014C7D0(float x, float z);
float func_0014CCA0(float value, float low, float high);
int func_0014C770(float value);

// The rotation of the matrix on top of the stack as three angles (x, y, z); when the first row has no x/y part
// (gimbal lock) the y angle is a quarter turn and z is 0.
void func_001BB9C0(int *angles, int unused)
{
    Matrix_001BA950 *top = *data_00264C04;
    float rowY = func_0014C7F0(top->m[0][1]);
    if (func_0014C7F0(top->m[0][0]) + rowY >= 0.000766970392f) {
        angles[0] = func_0014C7D0(top->m[1][2], top->m[2][2]);
        angles[1] = func_0014C770(-func_0014CCA0(top->m[0][2], -1.0f, 1.0f));
        angles[2] = func_0014C7D0(top->m[0][1], top->m[0][0]);
    } else if (top->m[0][2] < 0.0f) {
        angles[0] = func_0014C7D0(top->m[1][0], top->m[1][1]);
        angles[1] = 0x4000;
        angles[2] = 0;
    } else {
        angles[0] = func_0014C7D0(-top->m[1][0], top->m[1][1]);
        angles[1] = -0x4000;
        angles[2] = 0;
    }
}
