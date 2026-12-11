/* fuzzy: 86.4 */
// A button of the menu (0x14 bytes): its state at +0x10 (0 normal, 1 chosen, 2 marked, 3 hidden, 4 shown, 5 / 6
// greyed).
struct Button_00138290 {
    char unknown_00[0x10];
    int state;
};

// The class whose table is at 0x1DEA60 (see func_0013A240): a menu of 28 buttons at +0x68 by page (+0x44).
struct Object_001379E0 {
    char unknown_000[0x44];
    unsigned int mode;
    char unknown_048[4];
    int column;
    int row;
    unsigned int choice;
    unsigned int option;
    int extra;
    unsigned int mask;
    char unknown_064[4];
    Button_00138290 buttons[28];
    int present[4];
    char unknown_2a8[0x110];
    int marked[4];

    void func_00138290();
};

// The masks of the rows (+0x50), bit c for button 7 + c; bit 6 also sets bits 6-8.
extern unsigned int data_0022D78C[];

// Sets the button states for the menu's mode: all hidden past the first seven, then by mode 1 and up the row's
// buttons from its mask, mode 2 and up the four player buttons (+0x298), mode 3 and up the two option buttons
// (+0x58 / +0x4c / +0x50 / +0x54), then marks the buttons of the earlier pages and chooses the current one.
void Object_001379E0::func_00138290()
{
    unsigned int i;

    for (i = 0; i < 7; i++) {
        buttons[i].state = 0;
    }
    for (i = 7; i < 28; i++) {
        buttons[i].state = 3;
    }
    if (mode >= 1) {
        mask = data_0022D78C[row];
        if (mask & 0x40) {
            mask |= 0x1c0;
        }
        for (i = 0; i < 9; i++) {
            if (mask & (1 << i)) {
                buttons[7 + i].state = 0;
            } else {
                buttons[7 + i].state = 4;
            }
        }
    }
    if (mode >= 2 && (column != 1 || row == 1)) {
        for (i = 0; i < 4; i++) {
            if (present[i] != 0) {
                buttons[16 + i].state = 4;
                buttons[20 + i].state = 0;
            } else {
                buttons[16 + i].state = 5;
                buttons[20 + i].state = 6;
            }
        }
    }
    if (mode >= 3) {
        if (column == 1) {
            if (row == 1) {
                if (option == 2) {
                    buttons[24].state = 4;
                    buttons[25].state = 0;
                } else if (option == 1) {
                    buttons[24].state = 0;
                    buttons[25].state = 4;
                } else {
                    for (i = 0; i < 2; i++) {
                        buttons[24 + i].state = 4;
                    }
                }
            }
        } else if (choice >= 6) {
            buttons[24].state = option > 1 ? 0 : 4;
        } else if (option > 2) {
            if (row != 0) {
                unsigned int count = column == 0 ? 4 : 2;
                for (i = 0; i < count; i++) {
                    buttons[24 + i].state = 0;
                }
            } else {
                unsigned int count = column == 0 ? 4 : 2;
                for (i = 0; i < count; i++) {
                    buttons[24 + i].state = 4;
                }
            }
        } else {
            unsigned int count = column == 0 ? 4 : 2;
            for (i = 0; i < count; i++) {
                buttons[24 + i].state = 4;
            }
        }
    }
    switch (mode) {
    case 3:
    case 4:
        buttons[choice + 7].state = 2;
        for (i = 0; i < 4; i++) {
            if (marked[i] != 0) {
                buttons[16 + i].state = 2;
            }
        }
    case 2:
        buttons[row + 2].state = 2;
    case 1:
        buttons[column].state = 2;
    }
    switch (mode) {
    case 0:
        buttons[column].state = 1;
        break;
    case 1:
        buttons[row + 2].state = 1;
        break;
    case 2:
        buttons[choice + 7].state = 1;
        break;
    case 4:
        buttons[extra + 0x18].state = 1;
        break;
    }
}
