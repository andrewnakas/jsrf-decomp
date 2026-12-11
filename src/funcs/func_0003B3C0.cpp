// The starting values of the 4 x 5 table (copied for both sides).
extern int data_001EFE68[4][5];

struct Object_00039BE0 {
    char unknown_0000[0x6f58];
    int values[2][4][5];
    int counts[2][4][5];

    void func_0003B3C0();
};

// Resets both sides' 4 x 5 tables: +0x6f58 from the table at 0x1EFE68, +0x6ff8 to 0.
void Object_00039BE0::func_0003B3C0()
{
    for (unsigned int side = 0; side < 2; side++) {
        for (unsigned int row = 0; row < 4; row++) {
            for (unsigned int column = 0; column < 5; column++) {
                values[side][row][column] = data_001EFE68[row][column];
                counts[side][row][column] = 0;
            }
        }
    }
}
