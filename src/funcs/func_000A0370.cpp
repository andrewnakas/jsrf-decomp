// A move half of the pairs at data_002104A0: flags at 0x2c.
struct Entry_002104A0 {
    char unknown_00[0x2c];
    unsigned int flags;
};

struct Pair_002104A0 {
    Entry_002104A0 first;
    Entry_002104A0 second;
};

extern Pair_002104A0 data_002104A0[];
extern int data_002150C8[];

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0x58];
    int (*columns)[2];
    char unknown_05c[0xab4];
    int column;
    int step;
    char unknown_b18[0x354];
    int index;
    int alternate;

    Entry_002104A0 *func_000A0120(int index)
    {
        if (alternate) {
            return &data_002104A0[index].second;
        }
        return &data_002104A0[index].first;
    }
    int func_000A0370();
};

// Flips the column at 0xb10. When the current move's entry has flag 8 (or is the alternate half without flag 0x20),
// the step at 0xb14 is that column of the third row of the list at 0x58 and the result is its entry of
// data_002150C8; otherwise the step is cleared and the result is the move 0x48 or, for column 1, 0x4c.
int Object_000A1C50::func_000A0370()
{
    column = (column - 1) & 1;
    if ((alternate && !(func_000A0120(index)->flags & 0x20)) || (func_000A0120(index)->flags & 8)) {
        step = columns[2][column];
        return data_002150C8[step];
    }
    step = 0;
    return column != 0 ? 0x4c : 0x48;
}
