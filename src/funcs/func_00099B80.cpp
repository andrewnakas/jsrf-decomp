/* const: 0x10000 */
struct Vector3 {
    float x;
    float y;
    float z;
};

// The player (object 0x2c); only the fields used here.
struct Object_000A1C50 {
    char unknown_0000[0xa84];
    int value_a84;
    char unknown_0a88[0x110];
    int value_b98;
    char unknown_0b9c[0x584];
    int value_1120;

    int func_0007F880();
    int func_000836A0();
    void func_00089E00();
    void func_0008D280();
    void func_0008E5A0();
    int func_0008EAA0(int *result, Vector3 *target);
    int func_00091380(int *first, int *second);
    void func_00098100(int mode);
    void func_00098C20();
    void func_00099560();
    void func_000996A0();
    void func_00099B80();
    void func_0009B190(int index);
    void func_000A0610(int value);
};

// Runs func_0008E5A0, func_0008D280, func_00089E00 and func_00091380, then acts on func_0008EAA0's answer: 0 goes
// to func_000996A0 when func_000836A0 holds with 0xa84 above 0x2aaa and 0x1120 above 0x238e, else to state 5
// (func_0009B190); 1 does the same with state 0 under flag 0x10000 of func_0007F880, otherwise func_00099560
// (clearing 0xb98) when func_000836A0 holds, else func_000A0610(1); 2 runs func_00098C20 under flag 0x10, else
// func_00098100(0).
void Object_000A1C50::func_00099B80()
{
    func_0008E5A0();
    func_0008D280();
    func_00089E00();
    int first;
    int second;
    func_00091380(&first, &second);
    int result = 0;
    switch (func_0008EAA0(&result, 0)) {
    case 2:
        if (func_0007F880() & 0x10) {
            func_00098C20();
        } else {
            func_00098100(0);
        }
        break;
    case 1:
        if (func_0007F880() & 0x10000) {
            if (func_000836A0() && value_a84 > 0x2aaa && value_1120 > 0x238e) {
                func_000996A0();
                return;
            }
            func_0009B190(0);
        } else if (func_000836A0()) {
            func_00099560();
            value_b98 = 0;
        } else {
            func_000A0610(1);
        }
        break;
    case 0:
        if (func_000836A0() && value_a84 > 0x2aaa && value_1120 > 0x238e) {
            func_000996A0();
            return;
        }
        func_0009B190(5);
        break;
    }
}
