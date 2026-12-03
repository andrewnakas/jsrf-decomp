extern int data_002150E0[][2];
extern int data_00215110[];

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0x58];
    int (*columns)[2];
    char unknown_05c[0xab4];
    int column;
    unsigned int step;
    char unknown_b18[0x354];
    int index;
    int alternate;

    int func_000A0400();
};

// Toggles the alternate flag at 0xe70. Clearing it advances the step at 0xb14 through 0 to 5; setting it clears the
// move at 0xe6c and, for the moves 0x48 and 0x4c, takes the step from the second row of the list at 0x58 and returns
// that row of data_002150E0 at the column. Otherwise the result is the step's entry of data_00215110.
int Object_000A1C50::func_000A0400()
{
    if (alternate) {
        alternate = 0;
        if (++step >= 6) {
            step = 0;
        }
        return data_00215110[step];
    }
    alternate = 1;
    if (index == 0x48 || index == 0x4c) {
        index = 0;
        step = columns[1][column];
        return data_002150E0[step][column];
    }
    index = 0;
    return data_00215110[step];
}
