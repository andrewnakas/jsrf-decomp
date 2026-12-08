struct Cell_00123BE0 {
    int id;
    char flag;
    char unknown_05[0x2b];
};

struct Object_00120420 {
    char unknown_0000[0xda8];
    Cell_00123BE0 cells[15];
    char unknown_1078[0x90];
    int row;

    void func_00123BE0(int value);
};

// Whether a cell with id `id` takes the flag for `value`.
static inline int func_settable(int id, int value)
{
    return (value == 1 && ((id >= 0x29 && id <= 0x2d) || (id >= 0x2e && id <= 0x32) || (id >= 0x33 && id <= 0x37))) ||
           (id >= 0x3d && id <= 0x41);
}

// Member of object 0x1de2's class: sets the flag byte of the cell at the current row to `value` when that cell has
// an id that qualifies (0x3d to 0x41, or for value 1 also 0x29 to 0x37); otherwise, unless the row is 0, does the same
// for the cell of the row before it.
void Object_00120420::func_00123BE0(int value)
{
    if (cells[row].id >= 0 && func_settable(cells[row].id, value)) {
        cells[row].flag = (char)value;
        return;
    }
    if (row != 0 && func_settable(cells[row - 1].id, value)) {
        cells[row - 1].flag = (char)value;
    }
}
