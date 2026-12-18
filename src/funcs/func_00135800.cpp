// A row of the grid at +0x62C: five ids and five values (0x30 bytes).
struct Row_00135710 {
    int ids[5];
    int unknown_14;
    int values[5];
    int unknown_2c;
};

struct Slot_00135710 {
    int column;
    char unknown_04[0x34];
};

// The class whose table is at 0x1DE828.
struct Object_00134880 {
    char unknown_000[0x11c];
    unsigned char first[0x118];
    unsigned char second[0x118];
    char unknown_34c[0x560 - 0x34c];
    Slot_00135710 slots[3];
    char unknown_608[0x24];
    Row_00135710 rows[4];

    int func_00135710(int id, int value, int row);
    int func_00135800(int id, int page, int value, int back, int port);
};

// Steps from the entry `value` through the 0x118 entries (down when `back` is set, else up, wrapping) and returns
// the first one that is present (+0x11C), free for `id` outside the row `port` (func_00135710) and, unless `page`
// is -1, has `page` in +0x234; -1 when a full turn finds none.
// The first step is taken before the loop and every later one after the test (retail 0x135806-0x135827 and
// 0x135869-0x135886). Retail keeps `this` in ecx across the call to func_00135710: the compiler sees that the callee,
// defined below in the same source file, leaves ecx alone.
int Object_00134880::func_00135800(int id, int page, int value, int back, int port)
{
    if (back == 0) {
        value++;
        if (value >= 0x118) {
            value = 0;
        }
    } else {
        value = value - 1 < 0 ? 0x117 : value - 1;
    }
    for (int i = 0; i < 0x118; i++) {
        if (first[value] != 0 && func_00135710(id, value, port) == 1 && (page == -1 || second[value] == page)) {
            return value;
        }
        if (back == 0) {
            value++;
            if (value >= 0x118) {
                value = 0;
            }
        } else {
            value--;
            if (value < 0) {
                value = 0x117;
            }
        }
    }
    return -1;
}

// Rider: the body of func_00135710 (src/funcs/func_00135710.cpp), same source file.
int Object_00134880::func_00135710(int id, int value, int row)
{
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 5; j++) {
            if (rows[i].ids[j] == id && (id >= 0 || j == slots[row].column) && rows[i].values[j] == value
                && i != row) {
                return 0;
            }
        }
    }
    return 1;
}
