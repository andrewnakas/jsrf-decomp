struct Game {
    int func_000127E0(int index);
};

// The five controller ports (64 bytes each): the buttons held, as a word.
struct Entry_00251DE8 {
    unsigned int buttons;
    char unknown_04[0x3c];
};

struct Object_00070850 {
    void func_00070960(int index);
};

struct Object_00039BE0 {
    int func_0003A2B0(int column, int value);
};

// Member slot of the 0x1DE828 class (0x38 bytes).
struct Slot_001358B0 {
    int state;
    int choice;
    int value_08;
    int value_0c;
    int id;
    unsigned int column;
    int value_18;
    int values[4];
    char unknown_2c[8];
    int value_34;
};

// A row of the grid at +0x62C: five ids and five values (0x30 bytes).
struct Row_001358B0 {
    int ids[6];
    int values[6];
};

// The repeat counts of a port's buttons 0x1000, 0x2000, 0x4000 and 0x8000.
struct Counts_001358B0 {
    unsigned int counts[4];
};

struct Object_00136270 {
    int func_00136350(int port, int id, int value);
};

struct Object_00134880 {
    char unknown_000[0x234];
    unsigned char columns[0x318];
    Slot_001358B0 slots[4];
    Row_001358B0 rows[4];
    Counts_001358B0 repeats[4];

    int func_00135710(int id, int value, int row);
    int func_00135800(int id, int page, int value, int back, int port);
    void func_001358B0(int port);
};

extern Game *data_0022FCE0;
extern Entry_00251DE8 data_00251DE8[];
extern int data_0022C6E4[];
extern Object_00039BE0 data_001EFFB0;

void Object_00134880::func_001358B0(int port)
{
    int direction = 0;
    int id = slots[port].value_34;
    int current = slots[port].value_0c;
    unsigned int buttons = data_00251DE8[data_0022C6E4[port]].buttons;
    if ((buttons & 0x2000) || repeats[port].counts[1] > 25) {
        if (repeats[port].counts[1] > 25) {
            repeats[port].counts[1] = 20;
        }
        direction = 1;
    } else if ((buttons & 0x1000) || repeats[port].counts[0] > 25) {
        if (repeats[port].counts[0] > 25) {
            repeats[port].counts[0] = 20;
        }
        direction = 2;
    }
    if (direction != 0) {
        // FAKEMATCH: both directions make the same call. Retail holds `this` in esi and `port` in edi and sets ecx
        // before it pushes the 3 (0x13595C `mov ecx, esi`, 0x13595E `push 3`); one plain call swaps the registers
        // and the push. The second `this` of the merged arm is what gives `this` esi.
        if (direction == 1) {
            ((Object_00070850 *)this)->func_00070960(3);
        } else {
            ((Object_00070850 *)this)->func_00070960(3);
        }
        unsigned int column = slots[port].column;
        if (column >= 5) {
            int page;
            if (data_0022FCE0->func_000127E0(0x1b6) != 3) {
                page = 0;
            } else {
                page = slots[port].column - 5;
            }
            int value;
            if (direction == 1) {
                value = func_00135800(id, page, current, 1, port);
            } else {
                value = func_00135800(id, page, current, 0, port);
            }
            if (value < 0) {
                return;
            }
            column = columns[value];
            slots[port].value_18 = column;
            slots[port].values[column] = value;
            slots[port].value_0c = value;
            ((Object_00136270 *)this)->func_00136350(port, id, value);
            rows[port].values[column] = value;
            rows[port].ids[column] = id;
            return;
        }
        int value = rows[port].values[column];
        for (int i = 0; i < 0x1c; i++) {
            if (direction == 1) {
                value--;
                if (value < 0) {
                    value = 0x1b;
                }
            } else {
                value++;
                if (value > 0x1b) {
                    value = 0;
                }
            }
            if (data_001EFFB0.func_0003A2B0(column, value) == 1 && func_00135710(-1, value, port) == 1) {
                slots[port].values[column] = value;
                slots[port].value_0c = value;
                rows[port].values[column] = value;
                rows[port].ids[column] = -1;
                return;
            }
        }
        return;
    }
    if (!(buttons & 0x8000) && repeats[port].counts[3] <= 25) {
        if ((buttons & 0x4000) || repeats[port].counts[2] > 25) {
            if (repeats[port].counts[2] > 25) {
                repeats[port].counts[2] = 20;
            }
            ((Object_00070850 *)this)->func_00070960(3);
            slots[port].state = 2;
        }
    } else {
        if (repeats[port].counts[3] > 25) {
            repeats[port].counts[3] = 20;
        }
        slots[port].state = 1;
        ((Object_00070850 *)this)->func_00070960(3);
    }
}
