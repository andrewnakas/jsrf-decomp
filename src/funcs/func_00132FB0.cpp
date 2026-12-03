struct Object_00070850 {
    void func_00070960(int index);
};

struct Object_00120420 {
    char unknown_0000[0x1e4];
    int page;
    int visited[0x256];
    int unknown_b40;
    int kind;
    int row;
    int column;
    char unknown_0b50[0x58];
    unsigned int held[4];
    char unknown_0bb8[0x26aa];
    unsigned char flag_3262;

    int func_00132FB0();
};

// Buttons held and newly pressed this frame.
extern unsigned int data_00251EE4;
extern unsigned int data_00251EE8;

// The grid menu of the page at +0x1e4 (marked visited): rows from 0 to 6 (kind 5: from -1, and to 7 on page 8), with
// 0x4000 / 0x8000 (pressed, or held more than 25 frames, which drops the count back to 20) moving the row at +0xb48
// and 0x1000 / 0x2000 the column at +0xb4c within 0..3 (left only on rows 0..7), each with sound 3. A page not yet
// visited resets the cursor instead. Row 7, or a negative row other than the first one, sets +0x3262. 1 or 4 on a
// row from 0 (or on row -1 of page 8) confirms with sound 0 (1), 2 or 8 cancels with sound 2 (-1); 0 else.
int Object_00120420::func_00132FB0()
{
    int lowest = 0;
    visited[page] = 1;
    int highest = 6;
    int first = 100;
    int last = 0;
    if (kind == 5) {
        if (page == 8) {
            lowest = -1;
            highest = 7;
            first = -2;
            last = -1;
        } else {
            lowest = -1;
            highest = 6;
            first = -1;
        }
    }
    if (data_00251EE4 & 0x1000) {
        held[0]++;
    } else {
        held[0] = 0;
    }
    if (data_00251EE4 & 0x2000) {
        held[1]++;
    } else {
        held[1] = 0;
    }
    if (data_00251EE4 & 0x4000) {
        held[2]++;
    } else {
        held[2] = 0;
    }
    if (data_00251EE4 & 0x8000) {
        held[3]++;
    } else {
        held[3] = 0;
    }
    if (visited[page] != 1) {
        if (kind == 5) {
            row = (page == 8) - 1;
        } else {
            row = 0;
        }
        column = 0;
        unknown_b40 = 0;
    } else {
        if ((data_00251EE8 & 0x4000) || held[2] > 25) {
            ((Object_00070850 *)this)->func_00070960(3);
            if (held[2] > 25) {
                held[2] = 20;
            }
            if (--row < lowest) {
                row = lowest;
            }
        }
        if ((data_00251EE8 & 0x8000) || held[3] > 25) {
            ((Object_00070850 *)this)->func_00070960(3);
            if (held[3] > 25) {
                held[3] = 20;
            }
            if (++row > highest) {
                row = highest;
            }
        }
    }
    if ((data_00251EE8 & 0x1000) || held[0] > 25) {
        ((Object_00070850 *)this)->func_00070960(3);
        if (held[0] > 25) {
            held[0] = 20;
        }
        if (row >= 0 && row <= 7) {
            if (--column < 0) {
                column = 0;
            }
        }
    }
    if ((data_00251EE8 & 0x2000) || held[1] > 25) {
        ((Object_00070850 *)this)->func_00070960(3);
        if (held[1] > 25) {
            held[1] = 20;
        }
        if (row >= 0) {
            if (++column > 3) {
                column = 3;
            }
        }
    }
    if (row != first && row < 0) {
        flag_3262 = 1;
    }
    if (row == 7) {
        flag_3262 = 1;
    }
    if (data_00251EE8 & 5) {
        if (row >= 0 || row == -1 && last == -1) {
            ((Object_00070850 *)this)->func_00070960(0);
            return 1;
        }
    }
    if (!(data_00251EE8 & 0xa)) {
        return 0;
    }
    ((Object_00070850 *)this)->func_00070960(2);
    return -1;
}
