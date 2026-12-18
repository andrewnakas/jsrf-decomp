/* fuzzy: 99.9 */
// A matrix element, copied whole.
struct Element {
    float value;
};

struct Matrix {
    Element m[4][4];

    void func_00154250();
};

inline void swapElements(Element &first, Element &second)
{
    Element a = first;
    Element b = second;
    second = a;
    first = b;
}

// Transposes the matrix in place. The code is retail's; the row ends in the assembler's alignment filler
// (`lea esp, [esp]`), which the compiler does not emit, so this unit stays in the non-matching tier.
void Matrix::func_00154250()
{
    swapElements(m[0][1], m[1][0]);
    swapElements(m[0][2], m[2][0]);
    swapElements(m[0][3], m[3][0]);
    swapElements(m[1][2], m[2][1]);
    swapElements(m[1][3], m[3][1]);
    swapElements(m[2][3], m[3][2]);
}
