struct Matrix_001BA950 {
    float m[4][4];
};

extern Matrix_001BA950 **data_00264C04;

// One matrix element, copied whole: retail moves the elements as 4-byte integers (mov, not fld/fstp), as the
// transpose at 0x154250 does.
struct Element {
    float value;
};

inline void swapElements(Element &first, Element &second)
{
    Element a = first;
    Element b = second;
    second = a;
    first = b;
}

// Transposes the matrix on top of the stack.
void func_001BB5E0()
{
    Matrix_001BA950 *top = *data_00264C04;
    swapElements((Element &)top->m[0][1], (Element &)top->m[1][0]);
    swapElements((Element &)top->m[0][2], (Element &)top->m[2][0]);
    swapElements((Element &)top->m[0][3], (Element &)top->m[3][0]);
    swapElements((Element &)top->m[1][2], (Element &)top->m[2][1]);
    swapElements((Element &)top->m[1][3], (Element &)top->m[3][1]);
    swapElements((Element &)top->m[2][3], (Element &)top->m[3][2]);
}
