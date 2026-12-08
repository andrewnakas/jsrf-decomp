struct Object_00070850 {
    void func_00070960(int index);
};

struct Cell_00122A50 {
    int id;
    char unknown_04[0x2c];
};

struct Object_00120420 {
    char unknown_0000[0xda4];
    int current;
    Cell_00122A50 cells[15];

    void func_00122240(int index);
    void func_00122300();
    void func_00122A50();
};

extern unsigned int data_00251EE8;

// With bit 0 or 2 of data_00251EE8: func_00070960(0); then func_00122300 when no cell is current, else
// func_00122240 on the current cell and func_00122300 when no cell has an id left.
void Object_00120420::func_00122A50()
{
    if (data_00251EE8 & 5) {
        ((Object_00070850 *)this)->func_00070960(0);
        if (current < 0) {
            func_00122300();
            return;
        }
        func_00122240(current);
        int i;
        for (i = 0; i < 15; i++) {
            if (cells[i].id >= 0) {
                break;
            }
        }
        if (i == 15) {
            func_00122300();
        }
    }
}
