/* fuzzy: 66.7 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Matrix_001BA950 {
    float m[3][4];
    Vector3 translation;
    float w;
};

extern Matrix_001BA950 **data_00264C04;

// Reads the translation of the matrix on top of the stack.
void __fastcall func_001BB410(Vector3 *translation)
{
    Matrix_001BA950 *top = *data_00264C04;
    translation->x = top->translation.x;
    translation->y = top->translation.y;
    translation->z = top->translation.z;
}
