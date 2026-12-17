int func_00145CCB(char *buffer, const char *format, ...);
void func_0006F580(int value);

struct Game {
    void func_000127C0(int index, unsigned int value);
};

extern Game *data_0022FCE0;

struct Object_00039BE0 {
    void func_0003A7F0(int row, int column, int value, int page);
    int func_0003A820(int row, int column, int page);
    void func_0003A840(int row, int column, int value, int page);
    int func_0003A870(int row, int column, int page);
};

extern Object_00039BE0 data_001EFFB0;

extern const char *data_001EE1C0[];
extern const char *data_001EE1EC[];
extern const char *data_001EE218[];
extern int data_001EE470[4][5];
extern void *data_00230DBC;
extern void *data_00230DC0;

// Object 7: async loader / graffiti texture cache builder.
struct Object_000265A0 {
    char unknown_0000[0x1888];
    void *data;
    int done;
    int page;
    unsigned int row;
    unsigned int column;
    unsigned int state;
    int unknown_18a0;
    int modified;
    int set;

    int func_00025400();
    void func_000255C0();
    int func_00025DD0(const char *path, void **data);
    int func_0002D570(int slot);
    int func_0002D8D0();
    int func_0002D950();
    int func_0002D9D0(int index);
    void func_0002DA70(int index, int part);
    int func_0002DBE0();
};

// Steps the 11-state async graffiti/mark texture cache builder: loads base pages (states 0..3),
// loads or validates 4x4 + 4x1 individual mark slots into the 1 MB buffers (states 4..9), writes
// cache files via func_0002D8D0/func_0002D950, and cleans up buffers in state 10. Returns 1 when done.
int Object_000265A0::func_0002DBE0()
{
    char path[0x100];
    switch (state) {
    case 0:
        func_00145CCB(path, data_001EE1C0[set]);
        if (!func_00025DD0(path, &data)) {
            goto fail_modified;
        }
        state = 1;
    case 1:
        if (func_00025400()) {
            func_0002D9D0(page * 2);
            state = 2;
        }
        break;
    case 2:
        func_00145CCB(path, data_001EE1EC[set]);
        if (!func_00025DD0(path, &data)) {
            goto fail_modified;
        }
        state = 3;
    case 3:
        if (func_00025400()) {
            func_0002D9D0(page * 2 + 1);
            state = 10;
        }
        break;
    case 4: {
        int slot = data_001EFFB0.func_0003A820(row, column, page);
        if (!data_001EFFB0.func_0003A870(row, column, page)) {
            func_00145CCB(path, data_001EE218[slot]);
            if (!func_00025DD0(path, &data)) {
                goto fail_modified;
            }
        } else {
            if (func_0002D570(slot) != 1) {
                modified = 1;
                slot = data_001EE470[row][column];
                data_001EFFB0.func_0003A7F0(row, column, slot, page);
                data_001EFFB0.func_0003A840(row, column, 0, page);
                func_00145CCB(path, data_001EE218[slot]);
                if (!func_00025DD0(path, &data)) {
                    func_000255C0();
                    done = 1;
                    return 1;
                }
            }
        }
        state = 5;
    }
    case 5:
        if (!data_001EFFB0.func_0003A870(row, column, page)) {
            if (func_00025400()) {
                func_0002DA70(column, row);
                state = 4;
                column++;
                if (column >= 4) {
                    column = 0;
                    row++;
                    if (row >= 4) {
                        row = 0;
                        column = 4;
                        state = 6;
                    }
                }
            }
        } else {
            func_0002DA70(column, row);
            state = 4;
            column++;
            if (column >= 4) {
                column = 0;
                row++;
                if (row >= 4) {
                    row = 0;
                    column = 4;
                    state = 6;
                }
            }
        }
        break;
    case 6:
        func_0002D8D0();
        state = 7;
        break;
    case 7: {
        int slot = data_001EFFB0.func_0003A820(row, column, page);
        if (!data_001EFFB0.func_0003A870(row, column, page)) {
            func_00145CCB(path, data_001EE218[slot]);
            if (!func_00025DD0(path, &data)) {
                goto fail_modified;
            }
        } else {
            if (func_0002D570(slot) != 1) {
                modified = 1;
                slot = data_001EE470[row][column];
                data_001EFFB0.func_0003A7F0(row, column, slot, page);
                data_001EFFB0.func_0003A840(row, column, 0, page);
                func_00145CCB(path, data_001EE218[slot]);
                if (!func_00025DD0(path, &data)) {
                    func_000255C0();
                    done = 1;
                    return 1;
                }
            }
        }
        state = 8;
    }
    case 8:
        if (!data_001EFFB0.func_0003A870(row, column, page)) {
            if (func_00025400()) {
                func_0002DA70(column, row);
                state = 7;
                row++;
                if (row >= 4) {
                    state = 9;
                }
            }
        } else {
            func_0002DA70(column, row);
            state = 7;
            row++;
            if (row >= 4) {
                state = 9;
            }
        }
        break;
    case 9:
        func_0002D950();
        state = 10;
    case 10:
        data_0022FCE0->func_000127C0(0x1c5, 0);
        if (data_00230DBC) {
            operator delete(data_00230DBC);
            data_00230DBC = 0;
        }
        if (data_00230DC0) {
            operator delete(data_00230DC0);
            data_00230DC0 = 0;
        }
        if (modified) {
            func_0006F580(-1);
        }
        done = 1;
        return 1;
    }
    return 0;
fail_modified:
    func_000255C0();
    done = 1;
    modified = 1;
    return 1;
}
