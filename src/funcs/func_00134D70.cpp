struct Slot_00134AB0 {
    int value_00;
    char unknown_04[0xc];
    int id;
    char unknown_14[0x24];
};

struct Grid_00134D70 {
    int marks[6];
    int choices[6];
};

struct Object_00134880 {
    char unknown_000[0x54c];
    Slot_00134AB0 slots[4];
    Grid_00134D70 grids[4];

    // Whether a slot other than j with a negative mark k has chosen `value` there.
    int func_taken(int j, int k, int value)
    {
        for (int m = 0; m < 4; m++) {
            if (m != j && grids[m].marks[k] < 0 && value == grids[m].choices[k]) {
                return 1;
            }
        }
        return 0;
    }

    void func_00134D70();
};

// Member of the 0x1DE828 class: for each slot without an id, gives each of its five choices the first value
// below 28 that no other slot with a negative mark there has chosen (left as it is when all are taken).
void Object_00134880::func_00134D70()
{
    for (int j = 0; j < 4; j++) {
        if (slots[j].id > 0) {
            continue;
        }
        for (int k = 0; k < 5; k++) {
            for (int value = 0; value < 28; value++) {
                if (!func_taken(j, k, value)) {
                    grids[j].choices[k] = value;
                    break;
                }
            }
        }
    }
}
