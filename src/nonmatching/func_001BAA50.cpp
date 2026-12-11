/* fuzzy: 50.0 */
struct Matrix_001BA950 {
    float m[4][4];
};

extern Matrix_001BA950 **data_00264C04;

// Pops the matrix stack: the top moves down one matrix.
void __fastcall func_001BAA50()
{
    (*data_00264C04)--;
}
