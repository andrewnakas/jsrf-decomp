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
    float x = top->translation.x;
    int y = *(int *)&top->translation.y;
    int z = *(int *)&top->translation.z;
    // FAKEMATCH: the one-pass loop keeps the first float's store away from its load. Retail loads all three words
    // before it stores any and carries the first through the x87 stack (`fld` at 0x001BB417, `fstp` at 0x001BB420).
    for (int pass = 0; pass < 1; pass++)
        translation->x = x;
    *(int *)&translation->y = y;
    *(int *)&translation->z = z;
}
