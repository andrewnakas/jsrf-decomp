/* fuzzy: 51.6 */
struct Matrix_001BA950 {
    float m[3][4];
    float translation[3];
    float w;
};

extern Matrix_001BA950 **data_00264C04;

// Sets the translation of the matrix on top of the stack, or clears it when there is none.
void __fastcall func_001BB430(float *translation)
{
    Matrix_001BA950 *top = *data_00264C04;
    if (translation) {
        top->translation[0] = translation[0];
        top->translation[1] = translation[1];
        top->translation[2] = translation[2];
    } else {
        top->translation[0] = 0.0f;
        top->translation[1] = 0.0f;
        top->translation[2] = 0.0f;
    }
}
