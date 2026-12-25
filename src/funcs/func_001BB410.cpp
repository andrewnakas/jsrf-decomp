// The second and third float of a vector, moved as one.
struct Pair_001BB410 {
    float y;
    float z;
};

struct Vector3 {
    float x;
    Pair_001BB410 yz;
};

struct Matrix_001BA950 {
    float m[3][4];
    Vector3 translation;
    float w;
};

extern Matrix_001BA950 **data_00264C04;

// Reads the translation of the matrix on top of the stack. Retail moves x through the FPU (0x1BB417, 0x1BB420) and the
// other two as a pair of words.
void __fastcall func_001BB410(Vector3 *translation)
{
    Matrix_001BA950 *top = *data_00264C04;
    float x = top->translation.x;
    Pair_001BB410 yz = top->translation.yz;
    translation->yz = yz;
    translation->x = x;
}
